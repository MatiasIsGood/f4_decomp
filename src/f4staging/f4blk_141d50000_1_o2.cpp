// src/f4staging/f4blk_141d50000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141d510d0
namespace f4m_141d510d0 {
extern "C" __declspec(dllimport) void __stdcall DebugBreak();

enum D3D11_FILTER {
    D3D11_FILTER_MIN_MAG_MIP_POINT = 0,
    D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT = 0x14,
    D3D11_FILTER_MIN_MAG_MIP_LINEAR = 0x15,
    D3D11_FILTER_ANISOTROPIC = 0x55,
    D3D11_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT = 0x94
};
enum D3D11_TEXTURE_ADDRESS_MODE {
    D3D11_TEXTURE_ADDRESS_WRAP = 1, D3D11_TEXTURE_ADDRESS_MIRROR, D3D11_TEXTURE_ADDRESS_CLAMP
};
enum D3D11_COMPARISON_FUNC {
    D3D11_COMPARISON_NEVER = 1, D3D11_COMPARISON_LESS
};
struct D3D11_SAMPLER_DESC {
    D3D11_FILTER Filter;
    D3D11_TEXTURE_ADDRESS_MODE AddressU, AddressV, AddressW;
    float MipLODBias;
    unsigned MaxAnisotropy;
    D3D11_COMPARISON_FUNC ComparisonFunc;
    float BorderColor[4];
    float MinLOD, MaxLOD;
};
struct D3D11_BLEND_DESC;
struct D3D11_DEPTH_STENCIL_DESC;
struct D3D11_RASTERIZER_DESC;
struct ID3D11RasterizerState;
struct ID3D11SamplerState;
struct D3D11_BUFFER_DESC;
struct D3D11_DEPTH_STENCIL_VIEW_DESC;
struct D3D11_INPUT_ELEMENT_DESC;
struct D3D11_RENDER_TARGET_VIEW_DESC;
struct D3D11_SHADER_RESOURCE_VIEW_DESC;
struct D3D11_SO_DECLARATION_ENTRY;
struct D3D11_SUBRESOURCE_DATA;
struct D3D11_TEXTURE1D_DESC;
struct D3D11_TEXTURE2D_DESC;
struct D3D11_TEXTURE3D_DESC;
struct D3D11_UNORDERED_ACCESS_VIEW_DESC;
struct ID3D11BlendState;
struct ID3D11Buffer;
struct ID3D11ClassLinkage;
struct ID3D11ComputeShader;
struct ID3D11DepthStencilState;
struct ID3D11DepthStencilView;
struct ID3D11DomainShader;
struct ID3D11GeometryShader;
struct ID3D11HullShader;
struct ID3D11InputLayout;
struct ID3D11PixelShader;
struct ID3D11RenderTargetView;
struct ID3D11Resource;
struct ID3D11ShaderResourceView;
struct ID3D11Texture1D;
struct ID3D11Texture2D;
struct ID3D11Texture3D;
struct ID3D11UnorderedAccessView;
struct ID3D11VertexShader;
struct _GUID;

struct ID3D11Device {
    virtual long QueryInterface(const _GUID&, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long CreateBuffer(const D3D11_BUFFER_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Buffer**) = 0;
    virtual long CreateTexture1D(const D3D11_TEXTURE1D_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Texture1D**) = 0;
    virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Texture2D**) = 0;
    virtual long CreateTexture3D(const D3D11_TEXTURE3D_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Texture3D**) = 0;
    virtual long CreateShaderResourceView(ID3D11Resource*, const D3D11_SHADER_RESOURCE_VIEW_DESC*, ID3D11ShaderResourceView**) = 0;
    virtual long CreateUnorderedAccessView(ID3D11Resource*, const D3D11_UNORDERED_ACCESS_VIEW_DESC*, ID3D11UnorderedAccessView**) = 0;
    virtual long CreateRenderTargetView(ID3D11Resource*, const D3D11_RENDER_TARGET_VIEW_DESC*, ID3D11RenderTargetView**) = 0;
    virtual long CreateDepthStencilView(ID3D11Resource*, const D3D11_DEPTH_STENCIL_VIEW_DESC*, ID3D11DepthStencilView**) = 0;
    virtual long CreateInputLayout(const D3D11_INPUT_ELEMENT_DESC*, unsigned, const void*, unsigned __int64, ID3D11InputLayout**) = 0;
    virtual long CreateVertexShader(const void*, unsigned __int64, ID3D11ClassLinkage*, ID3D11VertexShader**) = 0;
    virtual long CreateGeometryShader(const void*, unsigned __int64, ID3D11ClassLinkage*, ID3D11GeometryShader**) = 0;
    virtual long CreateGeometryShaderWithStreamOutput(const void*, unsigned __int64, const D3D11_SO_DECLARATION_ENTRY*, unsigned,
                                                     const unsigned*, unsigned, unsigned, ID3D11ClassLinkage*, ID3D11GeometryShader**) = 0;
    virtual long CreatePixelShader(const void*, unsigned __int64, ID3D11ClassLinkage*, ID3D11PixelShader**) = 0;
    virtual long CreateHullShader(const void*, unsigned __int64, ID3D11ClassLinkage*, ID3D11HullShader**) = 0;
    virtual long CreateDomainShader(const void*, unsigned __int64, ID3D11ClassLinkage*, ID3D11DomainShader**) = 0;
    virtual long CreateComputeShader(const void*, unsigned __int64, ID3D11ClassLinkage*, ID3D11ComputeShader**) = 0;
    virtual long CreateClassLinkage(ID3D11ClassLinkage**) = 0;
    virtual long CreateBlendState(const D3D11_BLEND_DESC*, ID3D11BlendState**) = 0;
    virtual long CreateDepthStencilState(const D3D11_DEPTH_STENCIL_DESC*, ID3D11DepthStencilState**) = 0;
    virtual long CreateRasterizerState(const D3D11_RASTERIZER_DESC*, ID3D11RasterizerState**) = 0;
    virtual long CreateSamplerState(const D3D11_SAMPLER_DESC*, ID3D11SamplerState**) = 0;
};

extern unsigned char* DAT_14609bf80;
extern unsigned int DAT_143851c48;
extern ID3D11SamplerState* DAT_14609d1d0[4][5][16];

namespace BSGraphics
{
    void CreateSamplerStateObjects();
}

// src: PC_PDB_2019 0x141d510d0
void BSGraphics::CreateSamplerStateObjects()
{
    unsigned int maxAnisotropy = DAT_143851c48;
    if (maxAnisotropy > 16)
        maxAnisotropy = 16;
    else if (maxAnisotropy < 1)
        maxAnisotropy = 1;

    D3D11_SAMPLER_DESC desc;
    desc.MipLODBias = 0.0f;
    desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    desc.BorderColor[0] = 0.0f;
    desc.BorderColor[2] = 0.0f;
    desc.BorderColor[3] = 0.0f;
    desc.BorderColor[1] = 0.0f;
    for (unsigned int lod = 0; lod < 16; ++lod) {
        desc.MinLOD = (float)lod;
        for (unsigned int address = 0; address < 4; ++address) {
            switch (address) {
            case 0:
                desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
                desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
                desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
                break;
            case 1:
                desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
                desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
                desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
                break;
            case 2:
                desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
                desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
                desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
                break;
            case 3:
                desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
                desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
                desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
                break;
            default:
                DebugBreak();
                break;
            }
            for (unsigned int filter = 0; filter < 5; ++filter) {
                desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
                switch (filter) {
                case 0:
                    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
                    desc.MaxLOD = (float)lod;
                    desc.MaxAnisotropy = 1;
                    break;
                case 1:
                    desc.Filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
                    desc.MaxLOD = (float)lod;
                    desc.MaxAnisotropy = 1;
                    break;
                case 2:
                    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
                    desc.MaxLOD = 3.402823466e+38f;
                    desc.MaxAnisotropy = 1;
                    break;
                case 3:
                    desc.Filter = D3D11_FILTER_ANISOTROPIC;
                    desc.MaxAnisotropy = maxAnisotropy;
                    desc.MaxLOD = 3.402823466e+38f;
                    break;
                case 4:
                    desc.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT;
                    desc.MaxAnisotropy = maxAnisotropy;
                    desc.MaxLOD = 3.402823466e+38f;
                    desc.ComparisonFunc = D3D11_COMPARISON_LESS;
                    break;
                default:
                    DebugBreak();
                    break;
                }
                ID3D11Device* device = *reinterpret_cast<ID3D11Device**>(DAT_14609bf80 + 0x48);
                device->CreateSamplerState(&desc, &DAT_14609d1d0[address][filter][lod]);
            }
        }
    }
}
}   // namespace f4m_141d510d0

// @f4 0x141d512b0
namespace f4m_141d512b0 {
struct Cls_141d512b0 {
    void** vtbl;
};

extern "C" Cls_141d512b0* DAT_14609cc20;
extern "C" Cls_141d512b0* DAT_14609bfb0;
extern "C" Cls_141d512b0* DAT_14609c848;
extern "C" Cls_141d512b0* DAT_14609c8c0;
extern "C" Cls_141d512b0* DAT_14609d1d0;

extern "C" void FUN_141d512b0()
{
    Cls_141d512b0** p;
    uint32_t i, j, k;

    p = &DAT_14609cc20;
    for (i = 0; i < 7; ++i) {
        for (j = 0; j < 2; ++j) {
            for (k = 0; k < 0xd; ++k) {
                Cls_141d512b0* obj = *p;
                void** vtbl = obj->vtbl;
                reinterpret_cast<void(*)(Cls_141d512b0*)>(vtbl[2])(obj);
                ++p;
            }
        }
    }

    p = &DAT_14609bfb0;
    for (i = 0; i < 7; ++i) {
        for (k = 0; k < 0x27; ++k) {
            Cls_141d512b0* obj = *p;
            void** vtbl = obj->vtbl;
            reinterpret_cast<void(*)(Cls_141d512b0*)>(vtbl[2])(obj);
            ++p;
        }
    }

    p = &DAT_14609c848;
    for (k = 0; k < 0xe; ++k) {
        Cls_141d512b0* obj = *p;
        void** vtbl = obj->vtbl;
        reinterpret_cast<void(*)(Cls_141d512b0*)>(vtbl[2])(obj);
        ++p;
    }

    p = &DAT_14609c8c0;
    for (i = 0; i < 2; ++i) {
        for (j = 0; j < 3; ++j) {
            for (k = 0; k < 9; ++k) {
                for (uint32_t m = 0; m < 2; ++m) {
                    Cls_141d512b0* obj = *p;
                    void** vtbl = obj->vtbl;
                    reinterpret_cast<void(*)(Cls_141d512b0*)>(vtbl[2])(obj);
                    ++p;
                }
            }
        }
    }

    p = &DAT_14609d1d0;
    for (i = 0; i < 4; ++i) {
        for (j = 0; j < 5; ++j) {
            for (k = 0; k < 0x10; ++k) {
                Cls_141d512b0* obj = *p;
                void** vtbl = obj->vtbl;
                reinterpret_cast<void(*)(Cls_141d512b0*)>(vtbl[2])(obj);
                ++p;
            }
        }
    }
}
}   // namespace f4m_141d512b0

// @f4 0x141d51410
namespace f4m_141d51410 {
// src: PC_PDB_2019 0x141d51410
// src: DirectXTex apr2013 DirectXTexMipmaps.cpp, GenerateMipMaps (MIT licence, Copyright (c) Microsoft Corporation)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC2_TYPELESS = 73,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC2_UNORM_SRGB = 75,
    DXGI_FORMAT_BC3_TYPELESS = 76,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC3_UNORM_SRGB = 78,
    DXGI_FORMAT_BC4_TYPELESS = 79,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_TYPELESS = 82,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC6H_UF16 = 95,
    DXGI_FORMAT_BC6H_SF16 = 96,
    DXGI_FORMAT_BC7_TYPELESS = 97,
    DXGI_FORMAT_BC7_UNORM = 98,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

extern const GUID DAT_142e39138;

namespace DirectX
{

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};

struct TexMetadata
{
    size_t width, height, depth, arraySize, mipLevels;
    uint32_t miscFlags, miscFlags2;
    DXGI_FORMAT format;
    int dimension;
};

class ScratchImage
{
public:
    ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
    ~ScratchImage() { Release(); }

    long Initialize1D(DXGI_FORMAT fmt, size_t length, size_t arraySize, size_t mipLevels);
    long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
    void Release();
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;

    const TexMetadata& GetMetadata() const { return _metadata; }
    const Image* GetImages() const { return _image; }
    size_t GetImageCount() const { return _nimages; }

private:
    size_t _nimages;
    size_t _size;
    TexMetadata _metadata;
    Image* _image;
    uint8_t* _memory;
};

bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
long _ConvertToR32G32B32A32(const Image& srcImage, ScratchImage& image);
long _ConvertFromR32G32B32A32(const Image* srcImages, size_t nimages, const TexMetadata& metadata, DXGI_FORMAT outFormat, ScratchImage& result);

long FUN_141d527b0(const Image& baseImage, unsigned long filter, size_t levels, const GUID& pfGUID, ScratchImage& mipChain, size_t item);

inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

inline bool IsCompressed(DXGI_FORMAT fmt)
{
    switch (fmt)
    {
    case DXGI_FORMAT_BC1_TYPELESS:
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB:
    case DXGI_FORMAT_BC2_TYPELESS:
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB:
    case DXGI_FORMAT_BC3_TYPELESS:
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB:
    case DXGI_FORMAT_BC4_TYPELESS:
    case DXGI_FORMAT_BC4_UNORM:
    case DXGI_FORMAT_BC4_SNORM:
    case DXGI_FORMAT_BC5_TYPELESS:
    case DXGI_FORMAT_BC5_UNORM:
    case DXGI_FORMAT_BC5_SNORM:
    case DXGI_FORMAT_BC6H_TYPELESS:
    case DXGI_FORMAT_BC6H_UF16:
    case DXGI_FORMAT_BC6H_SF16:
    case DXGI_FORMAT_BC7_TYPELESS:
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB:
        return true;

    default:
        return false;
    }
}

inline size_t _CountMips(size_t width, size_t height)
{
    size_t mipLevels = 1;

    while (height > 1 || width > 1)
    {
        if (height > 1)
            height >>= 1;

        if (width > 1)
            width >>= 1;

        ++mipLevels;
    }

    return mipLevels;
}

inline bool _CalculateMipLevels(size_t width, size_t height, size_t& mipLevels)
{
    if (mipLevels > 1)
    {
        size_t maxMips = _CountMips(width, height);
        if (mipLevels > maxMips)
            return false;
    }
    else if (mipLevels == 0)
    {
        mipLevels = _CountMips(width, height);
    }
    else
    {
        mipLevels = 1;
    }
    return true;
}

long GenerateMipMaps(const Image& baseImage, unsigned long filter, size_t levels, ScratchImage& mipChain, bool allow1D)
{
    if (!IsValid(baseImage.format))
        return 0x80070057;

    if (!baseImage.pixels)
        return 0x80004003;

    if (!_CalculateMipLevels(baseImage.width, baseImage.height, levels))
        return 0x80070057;

    if (IsCompressed(baseImage.format))
    {
        return 0x80070032;
    }

    switch (filter & 0xF00000)
    {
    case 0:
    case 0x100000:
    case 0x200000:
    case 0x300000:
    case 0x400000:
        {
            GUID pfGUID;
            if (_DXGIToWIC(baseImage.format, pfGUID))
            {
                long hr = (baseImage.height > 1 || !allow1D)
                    ? mipChain.Initialize2D(baseImage.format, baseImage.width, baseImage.height, 1, levels)
                    : mipChain.Initialize1D(baseImage.format, baseImage.width, 1, levels);
                if (hr < 0)
                    return hr;

                return FUN_141d527b0(baseImage, filter, levels, pfGUID, mipChain, 0);
            }
            else
            {
                ScratchImage temp;
                long hr = _ConvertToR32G32B32A32(baseImage, temp);
                if (hr < 0)
                    return hr;

                const Image* timg = temp.GetImage(0, 0, 0);
                if (!timg)
                    return 0x80004003;

                ScratchImage tMipChain;
                hr = FUN_141d527b0(*timg, filter, levels, DAT_142e39138, tMipChain, 0);
                if (hr < 0)
                    return hr;

                temp.Release();

                return _ConvertFromR32G32B32A32(tMipChain.GetImages(), tMipChain.GetImageCount(), tMipChain.GetMetadata(), baseImage.format, mipChain);
            }
        }
        break;

    default:
        return 0x80070032;
    }
}

}
}   // namespace f4m_141d51410

// @f4 0x141d516b0
namespace f4m_141d516b0 {
// src: PC_PDB_2019 0x141d516b0 DirectX::GenerateMipMaps (BSGraphics/Win32/DirectXTex/DirectXTexMipmaps.cpp)
// src: DirectXTex dec2012 DirectXTexMipmaps.cpp, GenerateMipMaps(srcImages, nimages, metadata, ...)
//      (MIT licence, Copyright (c) Microsoft Corporation)

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2
};

struct _GUID
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t Data4[8];
};
typedef _GUID GUID;

extern const GUID DAT_142e39138;   // GUID_WICPixelFormat128bppRGBAFloat

namespace DirectX
{

enum TEX_DIMENSION
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};

struct TexMetadata
{
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;

    size_t ComputeIndex(size_t mip, size_t item, size_t slice) const;
};

class ScratchImage
{
public:
    ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
    ~ScratchImage() { Release(); }

    long Initialize(const TexMetadata& mdata);
    void Release();
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;

    const TexMetadata& GetMetadata() const { return _metadata; }
    const Image* GetImages() const { return _image; }
    size_t GetImageCount() const { return _nimages; }

private:
    size_t _nimages;
    size_t _size;
    TexMetadata _metadata;
    Image* _image;
    uint8_t* _memory;
};

bool _CalculateMipLevels(size_t width, size_t height, size_t& mipLevels);
bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
long _ConvertToR32G32B32A32(const Image& srcImage, ScratchImage& image);
long _ConvertFromR32G32B32A32(const Image* srcImages, size_t nimages, const TexMetadata& metadata,
                              DXGI_FORMAT outFormat, ScratchImage& result);
long FUN_141d527b0(const Image& baseImage, unsigned long filter, size_t levels,
                              const GUID& targetGUID, ScratchImage& mipChain, size_t item);

inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

inline bool IsCompressed(DXGI_FORMAT fmt)
{
    switch (fmt)
    {
    case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77: case 78:
    case 79: case 80: case 81: case 82: case 83: case 84:
    case 94: case 95: case 96: case 97: case 98: case 99:
        return true;

    default:
        return false;
    }
}

const unsigned long TEX_FILTER_MASK = 0xF00000;

long GenerateMipMaps(const Image* srcImages, size_t nimages, const TexMetadata& metadata,
                     unsigned long filter, size_t levels, ScratchImage& mipChain)
{
    DXGI_FORMAT format;
    if (!srcImages || !nimages || !IsValid(format = metadata.format))
        return static_cast<long>(0x80070057);

    if (metadata.dimension == TEX_DIMENSION_TEXTURE3D || IsCompressed(format))
        return static_cast<long>(0x80070032);

    if (!_CalculateMipLevels(metadata.width, metadata.height, levels))
        return static_cast<long>(0x80070057);

    long hr;

    switch (filter & TEX_FILTER_MASK)
    {
    case 0:
    case 0x100000:
    case 0x200000:
    case 0x300000:
    case 0x400000:
        {
            GUID pfGUID;
            if (_DXGIToWIC(format, pfGUID))
            {
                const size_t nlevels = levels;
                TexMetadata mdata2 = metadata;
                mdata2.mipLevels = nlevels;
                hr = mipChain.Initialize(mdata2);
                if (hr < 0)
                    return hr;

                for (size_t item = 0; item < metadata.arraySize; ++item)
                {
                    size_t index = metadata.ComputeIndex(0, item, 0);
                    if (index >= nimages)
                    {
                        mipChain.Release();
                        return static_cast<long>(0x80004005);
                    }

                    const Image& baseImage = srcImages[index];

                    hr = FUN_141d527b0(baseImage, filter, nlevels, pfGUID, mipChain, item);
                    if (hr < 0)
                    {
                        mipChain.Release();
                        return hr;
                    }
                }

                return 0;
            }
            else
            {
                TexMetadata mdata2 = metadata;
                mdata2.mipLevels = levels;
                mdata2.format = DXGI_FORMAT_R32G32B32A32_FLOAT;
                ScratchImage tMipChain;
                hr = tMipChain.Initialize(mdata2);
                if (hr < 0)
                    return hr;

                for (size_t item = 0; item < metadata.arraySize; ++item)
                {
                    size_t index = metadata.ComputeIndex(0, item, 0);
                    if (index >= nimages)
                        return static_cast<long>(0x80004005);

                    const Image& baseImage = srcImages[index];

                    ScratchImage temp;
                    hr = _ConvertToR32G32B32A32(baseImage, temp);
                    if (hr < 0)
                        return hr;

                    const Image* timg = temp.GetImage(0, 0, 0);
                    if (!timg)
                        return static_cast<long>(0x80004003);

                    hr = FUN_141d527b0(*timg, filter, levels, DAT_142e39138, tMipChain, item);
                    if (hr < 0)
                        return hr;
                }

                return _ConvertFromR32G32B32A32(tMipChain.GetImages(), tMipChain.GetImageCount(),
                                                tMipChain.GetMetadata(), metadata.format, mipChain);
            }
        }
        break;

    default:
        return static_cast<long>(0x80070032);
    }
}

}
}   // namespace f4m_141d516b0

// @f4 0x141d519e0
#pragma push_macro("E_FAIL")
#pragma push_macro("E_INVALIDARG")
#pragma push_macro("E_NOTIMPL")
#pragma push_macro("E_POINTER")
#pragma push_macro("HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED")
namespace f4m_141d519e0 {
// src: PC_PDB_2019 0x141d519e0, DirectXTex (DirectXTexMipmaps.cpp), DirectX::GenerateMipMaps3D

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC2_TYPELESS = 73,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC2_UNORM_SRGB = 75,
    DXGI_FORMAT_BC3_TYPELESS = 76,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC3_UNORM_SRGB = 78,
    DXGI_FORMAT_BC4_TYPELESS = 79,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_TYPELESS = 82,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC6H_UF16 = 95,
    DXGI_FORMAT_BC6H_SF16 = 96,
    DXGI_FORMAT_BC7_TYPELESS = 97,
    DXGI_FORMAT_BC7_UNORM = 98,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99,
    DXGI_FORMAT_FORCE_UINT = 0xffffffff
};

#define E_FAIL ((long)0x80004005L)
#define E_NOTIMPL ((long)0x80004001L)
#define E_POINTER ((long)0x80004003L)
#define E_INVALIDARG ((long)0x80070057L)
#define HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED ((long)0x80070032L)

namespace DirectX
{
    struct Image
    {
        unsigned __int64 width;
        unsigned __int64 height;
        DXGI_FORMAT format;
        unsigned __int64 rowPitch;
        unsigned __int64 slicePitch;
        unsigned char* pixels;
    };

    class ScratchImage
    {
    public:
        void Release();
    };

    enum TEX_FILTER_FLAGS
    {
        TEX_FILTER_POINT = 0x100000,
        TEX_FILTER_LINEAR = 0x200000,
        TEX_FILTER_CUBIC = 0x300000,
        TEX_FILTER_FANT = 0x400000,
        TEX_FILTER_MASK = 0xF00000,
    };

    inline bool IsCompressed(DXGI_FORMAT fmt)
    {
        switch (fmt)
        {
        case DXGI_FORMAT_BC1_TYPELESS:
        case DXGI_FORMAT_BC1_UNORM:
        case DXGI_FORMAT_BC1_UNORM_SRGB:
        case DXGI_FORMAT_BC2_TYPELESS:
        case DXGI_FORMAT_BC2_UNORM:
        case DXGI_FORMAT_BC2_UNORM_SRGB:
        case DXGI_FORMAT_BC3_TYPELESS:
        case DXGI_FORMAT_BC3_UNORM:
        case DXGI_FORMAT_BC3_UNORM_SRGB:
        case DXGI_FORMAT_BC4_TYPELESS:
        case DXGI_FORMAT_BC4_UNORM:
        case DXGI_FORMAT_BC4_SNORM:
        case DXGI_FORMAT_BC5_TYPELESS:
        case DXGI_FORMAT_BC5_UNORM:
        case DXGI_FORMAT_BC5_SNORM:
        case DXGI_FORMAT_BC6H_TYPELESS:
        case DXGI_FORMAT_BC6H_UF16:
        case DXGI_FORMAT_BC6H_SF16:
        case DXGI_FORMAT_BC7_TYPELESS:
        case DXGI_FORMAT_BC7_UNORM:
        case DXGI_FORMAT_BC7_UNORM_SRGB:
            return true;
        default:
            return false;
        }
    }

    inline bool ispow2(unsigned __int64 x)
    {
        return ((x != 0) && !(x & (x - 1)));
    }

    bool _CalculateMipLevels3D(unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth, unsigned __int64& mipLevels);

    long GenerateMipMaps3D(const Image* baseImages, unsigned __int64 depth, unsigned long filter, unsigned __int64 levels, ScratchImage& mipChain);
}

// _Setup3DMips only writes through the mip chain it is given (its body is visible in the original unit).
// src: PC_PDB_2019 (DirectX::_Setup3DMips, _Generate3DMipsPointFilter, _Generate3DMipsBoxFilter; static in their unit)
__declspec(noalias) long FUN_141d52be0(const DirectX::Image* baseImages, unsigned __int64 depth, unsigned __int64 levels, DirectX::ScratchImage& mipChain);
long FUN_141d52d40(unsigned __int64 depth, unsigned __int64 levels, const DirectX::ScratchImage& mipChain);
long FUN_141d53100(unsigned __int64 depth, unsigned __int64 levels, const DirectX::ScratchImage& mipChain);

long DirectX::GenerateMipMaps3D(const Image* baseImages, unsigned __int64 depth, unsigned long filter, unsigned __int64 levels, ScratchImage& mipChain)
{
    if (!baseImages || !depth)
        return E_INVALIDARG;

    DXGI_FORMAT format = baseImages[0].format;
    unsigned __int64 width = baseImages[0].width;
    unsigned __int64 height = baseImages[0].height;

    if (!ispow2(width) || !ispow2(height) || !ispow2(depth))
        return E_INVALIDARG;

    if (!_CalculateMipLevels3D(width, height, depth, levels))
        return E_INVALIDARG;

    for (unsigned __int64 slice = 0; slice < depth; ++slice)
    {
        if (!baseImages[slice].pixels)
            return E_POINTER;

        if (baseImages[slice].format != format || baseImages[slice].width != width || baseImages[slice].height != height)
        {
            // All base images must be the same format, width, and height
            return E_FAIL;
        }
    }

    if (IsCompressed(format))
    {
        // We don't support generating mipmaps from compressed images, as those should be generated before compression
        return HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED;
    }

    long hr;

    switch (filter & TEX_FILTER_MASK)
    {
    case 0:
    case TEX_FILTER_FANT:
        hr = FUN_141d52be0(baseImages, depth, levels, mipChain);
        if (hr < 0)
            return hr;

        hr = FUN_141d53100(depth, levels, mipChain);
        if (hr < 0)
            mipChain.Release();
        return hr;

    case TEX_FILTER_POINT:
        hr = FUN_141d52be0(baseImages, depth, levels, mipChain);
        if (hr < 0)
            return hr;

        hr = FUN_141d52d40(depth, levels, mipChain);
        if (hr < 0)
            mipChain.Release();
        return hr;

    case TEX_FILTER_LINEAR:
        // Need to implement a 3D bi-linear filter (2x2x2)
        return E_NOTIMPL;

    case TEX_FILTER_CUBIC:
        // Need to implement a 3D bi-cubic filter (3x3x3)
        return E_NOTIMPL;

    default:
        return HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED;
    }
}
}   // namespace f4m_141d519e0
#pragma pop_macro("E_FAIL")
#pragma pop_macro("E_INVALIDARG")
#pragma pop_macro("E_NOTIMPL")
#pragma pop_macro("E_POINTER")
#pragma pop_macro("HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED")

// @f4 0x141d51ed0
namespace f4m_141d51ed0 {
bool FUN_141d51ed0(uint64_t width, uint64_t height, uint64_t* out)
{
    uint64_t n = *out;
    uint64_t count = 1;
    if (n > 1) {
        while (height > 1 || width > 1) {
            if (height > 1)
                height >>= 1;
            if (width > 1)
                width >>= 1;
            ++count;
        }
        if (n > count)
            return false;
    } else {
        if (n == 0) {
            while (height > 1 || width > 1) {
                if (height > 1)
                    height >>= 1;
                if (width > 1)
                    width >>= 1;
                ++count;
            }
        }
        *out = count;
    }
    return true;
}
}   // namespace f4m_141d51ed0

// @f4 0x141d51f40
namespace f4m_141d51f40 {
// src: DirectXTex (MIT License, Microsoft Corporation), _CountMips3D in
// DirectXTexMipmaps.cpp: number of mip levels down to 1x1x1.

size_t FUN_141d51f40(size_t width, size_t height, size_t depth)
{
    size_t mipLevels = 1;

    while (height > 1 || width > 1 || depth > 1)
    {
        if (height > 1)
            height >>= 1;

        if (width > 1)
            width >>= 1;

        if (depth > 1)
            depth >>= 1;

        ++mipLevels;
    }

    return mipLevels;
}
}   // namespace f4m_141d51f40

// @f4 0x141d51f80
namespace f4m_141d51f80 {
namespace DirectX
{
    static unsigned __int64 FUN_141d51f40(unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth)
    {
        if (width <= 1 && height <= 1 && depth <= 1)
            return 1;
        return 1 + FUN_141d51f40(width > 1 ? width >> 1 : width, height > 1 ? height >> 1 : height, depth > 1 ? depth >> 1 : depth);
    }

    static inline bool _IsPowerOf2(unsigned __int64 value)
    {
        return value != 0 && (value & (value - 1)) == 0;
    }

    // src: PC_PDB_2019 0x141d51f80
    bool _CalculateMipLevels3D(unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth, unsigned __int64& mipLevels)
    {
        unsigned __int64 requested = mipLevels;
        if (requested > 1)
        {
            if (!_IsPowerOf2(width) || !_IsPowerOf2(height) || !_IsPowerOf2(depth))
                return false;
            if (requested > FUN_141d51f40(width, height, depth))
                return false;
        }
        else
        {
            if (requested == 0 && _IsPowerOf2(width) && _IsPowerOf2(height) && _IsPowerOf2(depth))
            {
                mipLevels = FUN_141d51f40(width, height, depth);
                return true;
            }
            mipLevels = 1;
        }
        return true;
    }
}
}   // namespace f4m_141d51f80
