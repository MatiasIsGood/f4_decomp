// src/f4staging/f4blk_141d40000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x141d47120
namespace f4m_141d47120 {
// src: PC_PDB_2019 0x141d47120 DirectX::ComputeMSE (BSGraphics/Win32/DirectXTex/DirectXTexMisc.cpp)

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R32G32B32A32_FLOAT = 2 };

namespace DirectX {
enum TEX_DIMENSION { TEX_DIMENSION_TEXTURE2D = 3 };
struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  DXGI_FORMAT format;
  TEX_DIMENSION dimension;
};
struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

class ScratchImage {
public:
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  void Release();
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

inline bool IsCompressed(DXGI_FORMAT fmt)
{
  switch (fmt) {
  case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77: case 78:
  case 79: case 80: case 81: case 82: case 83: case 84:
  case 94: case 95: case 96: case 97: case 98: case 99:
    return true;
  default:
    return false;
  }
}

long Decompress(const Image& cImage, DXGI_FORMAT format, ScratchImage& image);
long ComputeMSE(const Image& image1, const Image& image2, float& mse, float* mseV);
}

// static _ComputeMSE
long FUN_141d473a0(const DirectX::Image& image1, const DirectX::Image& image2, float& mse, float* mseV);

namespace DirectX {
long ComputeMSE(const Image& image1, const Image& image2, float& mse, float* mseV)
{
  if (!image1.pixels || !image2.pixels)
    return (long)0x80004003;

  if (image1.width != image2.width || image1.height != image2.height)
    return (long)0x80070057;

  if (IsCompressed(image1.format)) {
    if (IsCompressed(image2.format)) {
      ScratchImage temp1;
      long hr = Decompress(image1, DXGI_FORMAT_R32G32B32A32_FLOAT, temp1);
      if (hr < 0)
        return hr;

      ScratchImage temp2;
      hr = Decompress(image2, DXGI_FORMAT_R32G32B32A32_FLOAT, temp2);
      if (hr < 0)
        return hr;

      const Image* img1 = temp1.GetImage(0, 0, 0);
      const Image* img2 = temp2.GetImage(0, 0, 0);
      if (!img1 || !img2)
        return (long)0x80004003;

      return FUN_141d473a0(*img1, *img2, mse, mseV);
    } else {
      ScratchImage temp;
      long hr = Decompress(image1, DXGI_FORMAT_R32G32B32A32_FLOAT, temp);
      if (hr < 0)
        return hr;

      const Image* img = temp.GetImage(0, 0, 0);
      if (!img)
        return (long)0x80004003;

      return FUN_141d473a0(*img, image2, mse, mseV);
    }
  } else {
    if (IsCompressed(image2.format)) {
      ScratchImage temp;
      long hr = Decompress(image2, DXGI_FORMAT_R32G32B32A32_FLOAT, temp);
      if (hr < 0)
        return hr;

      const Image* img = temp.GetImage(0, 0, 0);
      if (!img)
        return (long)0x80004003;

      return FUN_141d473a0(image1, *img, mse, mseV);
    } else {
      return FUN_141d473a0(image1, image2, mse, mseV);
    }
  }
}
}
}   // namespace f4m_141d47120

// @f4 0x141d473a0
namespace f4m_141d473a0 {
// src: PC_PDB_2019 0x141d473a0
// src: DirectXTex jan2013 DirectXTexMisc.cpp, _ComputeMSE (MIT licence, Copyright (c) Microsoft Corporation)

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (DAT_1438cce00 != 2) UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return *(MemoryManager*)&DAT_1438cc980;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};

namespace DirectX
{

typedef __m128 XMVECTOR;

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};

bool _LoadScanline(XMVECTOR* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format);

class ScopedAlignedArrayXMVECTOR
{
public:
    explicit ScopedAlignedArrayXMVECTOR(XMVECTOR* p) : _pointer(p) {}
    ~ScopedAlignedArrayXMVECTOR()
    {
        if (_pointer)
            MemoryManager::GetSingleton().Deallocate(_pointer, true);
    }

    bool operator!() const { return (_pointer == 0); }
    XMVECTOR* get() const { return _pointer; }

private:
    XMVECTOR* _pointer;
};

long _ComputeMSE(const Image& image1, const Image& image2, float& mse, float* mseV)
{
    if (!image1.pixels || !image2.pixels)
        return 0x80004003;

    const size_t width = image1.width;

    ScopedAlignedArrayXMVECTOR scanline(reinterpret_cast<XMVECTOR*>(MemoryManager::GetSingleton().Allocate((sizeof(XMVECTOR) * width) * 2, 16, true)));
    if (!scanline)
        return 0x8007000e;

    const uint8_t* pSrc1 = image1.pixels;
    const size_t rowPitch1 = image1.rowPitch;

    const uint8_t* pSrc2 = image2.pixels;
    const size_t rowPitch2 = image2.rowPitch;

    XMVECTOR acc = _mm_setzero_ps();

    for (size_t h = 0; h < image1.height; ++h)
    {
        XMVECTOR* ptr1 = scanline.get();
        if (!_LoadScanline(ptr1, width, pSrc1, rowPitch1, image1.format))
            return 0x80004005;

        XMVECTOR* ptr2 = scanline.get() + width;
        if (!_LoadScanline(ptr2, width, pSrc2, rowPitch2, image2.format))
            return 0x80004005;

        for (size_t i = 0; i < width; ++i, ++ptr1, ++ptr2)
        {
            XMVECTOR v = _mm_sub_ps(*ptr1, *ptr2);
            XMVECTOR vv = _mm_mul_ps(v, v);
            acc = _mm_add_ps(vv, acc);
        }

        pSrc1 += rowPitch1;
        pSrc2 += rowPitch2;
    }

    XMVECTOR d = _mm_set_ps1(float(image1.width * image1.height));
    XMVECTOR v = _mm_div_ps(acc, d);
    if (mseV)
    {
        _mm_storeu_ps(mseV, v);
        mse = mseV[0] + mseV[1] + mseV[2] + mseV[3];
    }
    else
    {
        float t[4];
        _mm_storeu_ps(t, v);
        mse = t[0] + t[1] + t[2] + t[3];
    }

    return 0;
}

}
}   // namespace f4m_141d473a0

// @f4 0x141d47600
namespace f4m_141d47600 {
enum DXGI_FORMAT {
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32G32B32A32_TYPELESS = 1,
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

enum D3D_FEATURE_LEVEL {
    D3D_FEATURE_LEVEL_9_1 = 0x9100,
    D3D_FEATURE_LEVEL_9_2 = 0x9200,
    D3D_FEATURE_LEVEL_9_3 = 0x9300,
    D3D_FEATURE_LEVEL_10_0 = 0xa000,
    D3D_FEATURE_LEVEL_10_1 = 0xa100,
    D3D_FEATURE_LEVEL_11_0 = 0xb000
};

enum D3D11_FORMAT_SUPPORT {
    D3D11_FORMAT_SUPPORT_TEXTURE1D = 0x10,
    D3D11_FORMAT_SUPPORT_TEXTURE2D = 0x20,
    D3D11_FORMAT_SUPPORT_TEXTURE3D = 0x40,
    D3D11_FORMAT_SUPPORT_TEXTURECUBE = 0x80
};

struct ID3D11Device {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual long CheckFormatSupport(DXGI_FORMAT Format, uint32_t* pFormatSupport);
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual D3D_FEATURE_LEVEL GetFeatureLevel();
};

namespace DirectX {

enum TEX_DIMENSION {
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

enum TEX_MISC_FLAG {
    TEX_MISC_TEXTURECUBE = 0x4
};

struct TexMetadata {
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;

    __forceinline bool IsCubemap() const {
        return (miscFlags & TEX_MISC_TEXTURECUBE) != 0;
    }
};

static __forceinline bool IsValid(DXGI_FORMAT fmt) {
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

// src: PC_PDB_2019 0x141d47600
bool IsSupportedTexture(ID3D11Device* pDevice, const TexMetadata& metadata) {
    if (!pDevice) {
        return false;
    }

    D3D_FEATURE_LEVEL fl = pDevice->GetFeatureLevel();

    // Validate format
    DXGI_FORMAT fmt = metadata.format;
    if (!IsValid(fmt)) {
        return false;
    }

    switch (fmt) {
    case DXGI_FORMAT_BC4_TYPELESS:
    case DXGI_FORMAT_BC4_UNORM:
    case DXGI_FORMAT_BC4_SNORM:
    case DXGI_FORMAT_BC5_TYPELESS:
    case DXGI_FORMAT_BC5_UNORM:
    case DXGI_FORMAT_BC5_SNORM:
        if (fl < D3D_FEATURE_LEVEL_10_0) {
            return false;
        }
        break;

    case DXGI_FORMAT_BC6H_TYPELESS:
    case DXGI_FORMAT_BC6H_UF16:
    case DXGI_FORMAT_BC6H_SF16:
    case DXGI_FORMAT_BC7_TYPELESS:
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB:
        if (fl < D3D_FEATURE_LEVEL_11_0) {
            return false;
        }
        break;

    default:
        break;
    }

    // Validate miplevel count
    if (metadata.mipLevels > 15) {
        return false;
    }

    const size_t width = metadata.width;
    const size_t height = metadata.height;
    const size_t depth = metadata.depth;
    const size_t arraySize = metadata.arraySize;

    uint32_t formatSupport = 0;
    pDevice->CheckFormatSupport(fmt, &formatSupport);

    switch (metadata.dimension) {
    case TEX_DIMENSION_TEXTURE1D:
        if (!(formatSupport & D3D11_FORMAT_SUPPORT_TEXTURE1D)) {
            return false;
        }
        if ((arraySize > 2048) || (width > 16384)) {
            return false;
        }
        if (fl < D3D_FEATURE_LEVEL_11_0) {
            if ((arraySize > 512) || (width > 8192)) {
                return false;
            }
            if (fl < D3D_FEATURE_LEVEL_10_0) {
                if ((arraySize > 1) || (width > 4096)) {
                    return false;
                }
                if (fl < D3D_FEATURE_LEVEL_9_3) {
                    if (width > 2048) {
                        return false;
                    }
                }
            }
        }
        break;

    case TEX_DIMENSION_TEXTURE2D:
        if (metadata.miscFlags & TEX_MISC_TEXTURECUBE) {
            if (!(formatSupport & D3D11_FORMAT_SUPPORT_TEXTURECUBE)) {
                return false;
            }
            if ((arraySize > 2048) || (width > 16384) || (height > 16384)) {
                return false;
            }
            if (fl < D3D_FEATURE_LEVEL_11_0) {
                if ((arraySize > 512) || (width > 8192) || (height > 8192)) {
                    return false;
                }
                if (fl < D3D_FEATURE_LEVEL_10_1) {
                    if (arraySize != 6) {
                        return false;
                    }
                }
                if (fl < D3D_FEATURE_LEVEL_10_0) {
                    if ((width > 4096) || (height > 4096)) {
                        return false;
                    }
                    if (fl < D3D_FEATURE_LEVEL_9_3) {
                        if ((width > 512) || (height > 512)) {
                            return false;
                        }
                    }
                }
            }
        } else {
            if (!(formatSupport & D3D11_FORMAT_SUPPORT_TEXTURE2D)) {
                return false;
            }
            if ((arraySize > 2048) || (width > 16384) || (height > 16384)) {
                return false;
            }
            if (fl < D3D_FEATURE_LEVEL_11_0) {
                if ((arraySize > 512) || (width > 8192) || (height > 8192)) {
                    return false;
                }
                if (fl < D3D_FEATURE_LEVEL_10_0) {
                    if ((arraySize > 1) || (width > 4096) || (height > 4096)) {
                        return false;
                    }
                    if (fl < D3D_FEATURE_LEVEL_9_3) {
                        if ((width > 2048) || (height > 2048)) {
                            return false;
                        }
                    }
                }
            }
        }
        break;

    case TEX_DIMENSION_TEXTURE3D:
        if (!(formatSupport & D3D11_FORMAT_SUPPORT_TEXTURE3D)) {
            return false;
        }
        if ((arraySize > 1) || (width > 2048) || (height > 2048) || (depth > 2048)) {
            return false;
        }
        if (fl < D3D_FEATURE_LEVEL_11_0) {
            if (fl < D3D_FEATURE_LEVEL_10_0) {
                if ((width > 256) || (height > 256) || (depth > 256)) {
                    return false;
                }
            }
        }
        break;

    default:
        return false;
    }

    return true;
}

} // namespace DirectX
}   // namespace f4m_141d47600

// @f4 0x141d47930
namespace f4m_141d47930 {
void* operator new[](size_t size);

class MemoryManager {
protected:
    static void UpdateInitState(char* instanceBuf, unsigned int* initState);
public:
    void Deallocate(void* ptr, bool aligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char DAT_1438cc980[1];
extern "C" unsigned int DAT_1438cce00;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

enum DXGI_FORMAT {
    DXGI_FORMAT_UNKNOWN = 0
};

struct D3D11_SUBRESOURCE_DATA {
    const void* pSysMem;
    uint32_t SysMemPitch;
    uint32_t SysMemSlicePitch;
};

struct DXGI_SAMPLE_DESC {
    uint32_t Count;
    uint32_t Quality;
};

struct D3D11_TEXTURE1D_DESC {
    uint32_t Width;
    uint32_t MipLevels;
    uint32_t ArraySize;
    DXGI_FORMAT Format;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};

struct D3D11_TEXTURE2D_DESC {
    uint32_t Width;
    uint32_t Height;
    uint32_t MipLevels;
    uint32_t ArraySize;
    DXGI_FORMAT Format;
    DXGI_SAMPLE_DESC SampleDesc;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};

struct D3D11_TEXTURE3D_DESC {
    uint32_t Width;
    uint32_t Height;
    uint32_t Depth;
    uint32_t MipLevels;
    DXGI_FORMAT Format;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};

struct ID3D11Resource;
struct ID3D11Texture1D;
struct ID3D11Texture2D;
struct ID3D11Texture3D;

struct ID3D11Device {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual long CreateTexture1D(const D3D11_TEXTURE1D_DESC* pDesc, const D3D11_SUBRESOURCE_DATA* pInitialData, ID3D11Texture1D** ppTexture1D);
    virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC* pDesc, const D3D11_SUBRESOURCE_DATA* pInitialData, ID3D11Texture2D** ppTexture2D);
    virtual long CreateTexture3D(const D3D11_TEXTURE3D_DESC* pDesc, const D3D11_SUBRESOURCE_DATA* pInitialData, ID3D11Texture3D** ppTexture3D);
};

namespace DirectX {

enum TEX_DIMENSION {
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

struct Image {
    size_t width;
    size_t height;
    DXGI_FORMAT format;
    size_t rowPitch;
    size_t slicePitch;
    uint8_t* pixels;
};

struct TexMetadata {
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

struct ScopedSubresourceArray {
    D3D11_SUBRESOURCE_DATA* ptr;
    __forceinline ScopedSubresourceArray(D3D11_SUBRESOURCE_DATA* p) : ptr(p) {}
    __forceinline ~ScopedSubresourceArray() {
        MemoryManager::GetSingleton()->Deallocate(ptr, false);
    }
};

// src: PC_PDB_2019 0x141d47930
long CreateTexture(ID3D11Device* pDevice, const Image* srcImages, size_t nimages, const TexMetadata& metadata, ID3D11Resource** ppResource) {
    if (!pDevice || !srcImages || !nimages || !ppResource) {
        return static_cast<long>(0x80070057u);
    }

    if (!metadata.mipLevels || !metadata.arraySize) {
        return static_cast<long>(0x80070057u);
    }

    if ((metadata.width > 0xFFFFFFFFu) || (metadata.height > 0xFFFFFFFFu) ||
        (metadata.mipLevels > 0xFFFFFFFFu) || (metadata.arraySize > 0xFFFFFFFFu)) {
        return static_cast<long>(0x80070057u);
    }

    ScopedSubresourceArray initData(new D3D11_SUBRESOURCE_DATA[metadata.mipLevels * metadata.arraySize]);
    if (!initData.ptr) {
        return static_cast<long>(0x8007000Eu);
    }

    if (metadata.dimension == TEX_DIMENSION_TEXTURE3D) {
        size_t d = metadata.depth;
        if (!d) {
            return static_cast<long>(0x80070057u);
        }
        if (d > 0xFFFFFFFFu) {
            return static_cast<long>(0x80070057u);
        }
        if (metadata.arraySize > 1) {
            return static_cast<long>(0x80070032u);
        }
        size_t idx = 0;
        for (size_t level = 0; level < metadata.mipLevels; ++level) {
            size_t index = metadata.ComputeIndex(level, 0, 0);
            if (index >= nimages) {
                return static_cast<long>(0x80004005u);
            }
            const Image& img = srcImages[index];
            if (img.format != metadata.format) {
                return static_cast<long>(0x80004005u);
            }
            if (!img.pixels) {
                return static_cast<long>(0x80004003u);
            }
            const uint8_t* ptr = img.pixels + img.slicePitch;
            for (size_t slice = 1; slice < d; ++slice) {
                size_t sidx = metadata.ComputeIndex(level, 0, slice);
                if (sidx >= nimages) {
                    return static_cast<long>(0x80004005u);
                }
                const Image& simg = srcImages[sidx];
                if (!simg.pixels) {
                    return static_cast<long>(0x80004003u);
                }
                if (simg.pixels != ptr) {
                    return static_cast<long>(0x80004005u);
                }
                if (simg.format != metadata.format) {
                    return static_cast<long>(0x80004005u);
                }
                if (simg.rowPitch != img.rowPitch || simg.slicePitch != img.slicePitch) {
                    return static_cast<long>(0x80004005u);
                }
                ptr = simg.pixels + img.slicePitch;
            }
            initData.ptr[idx].pSysMem = img.pixels;
            initData.ptr[idx].SysMemPitch = static_cast<uint32_t>(img.rowPitch);
            initData.ptr[idx].SysMemSlicePitch = static_cast<uint32_t>(img.slicePitch);
            ++idx;
            if (d > 1) {
                d >>= 1;
            }
        }
    } else {
        size_t idx = 0;
        for (size_t item = 0; item < metadata.arraySize; ++item) {
            for (size_t level = 0; level < metadata.mipLevels; ++level) {
                size_t index = metadata.ComputeIndex(level, item, 0);
                if (index >= nimages) {
                    return static_cast<long>(0x80004005u);
                }
                const Image& img = srcImages[index];
                if (img.format != metadata.format) {
                    return static_cast<long>(0x80004005u);
                }
                if (!img.pixels) {
                    return static_cast<long>(0x80004003u);
                }
                initData.ptr[idx].pSysMem = img.pixels;
                initData.ptr[idx].SysMemPitch = static_cast<uint32_t>(img.rowPitch);
                initData.ptr[idx].SysMemSlicePitch = static_cast<uint32_t>(img.slicePitch);
                ++idx;
            }
        }
    }

    long hr = static_cast<long>(0x80004005u);
    switch (metadata.dimension) {
        case TEX_DIMENSION_TEXTURE1D: {
            D3D11_TEXTURE1D_DESC desc;
            desc.Width = static_cast<uint32_t>(metadata.width);
            desc.MipLevels = static_cast<uint32_t>(metadata.mipLevels);
            desc.ArraySize = static_cast<uint32_t>(metadata.arraySize);
            desc.Format = metadata.format;
            desc.Usage = 0;
            desc.BindFlags = 8;
            desc.CPUAccessFlags = 0;
            desc.MiscFlags = 0;
            hr = pDevice->CreateTexture1D(&desc, initData.ptr, reinterpret_cast<ID3D11Texture1D**>(ppResource));
            break;
        }
        case TEX_DIMENSION_TEXTURE2D: {
            D3D11_TEXTURE2D_DESC desc;
            desc.Width = static_cast<uint32_t>(metadata.width);
            desc.Height = static_cast<uint32_t>(metadata.height);
            desc.MipLevels = static_cast<uint32_t>(metadata.mipLevels);
            desc.ArraySize = static_cast<uint32_t>(metadata.arraySize);
            desc.Format = metadata.format;
            desc.SampleDesc.Count = 1;
            desc.SampleDesc.Quality = 0;
            desc.Usage = 0;
            desc.BindFlags = 8;
            desc.CPUAccessFlags = 0;
            desc.MiscFlags = metadata.miscFlags & 4;
            hr = pDevice->CreateTexture2D(&desc, initData.ptr, reinterpret_cast<ID3D11Texture2D**>(ppResource));
            break;
        }
        case TEX_DIMENSION_TEXTURE3D: {
            D3D11_TEXTURE3D_DESC desc;
            desc.Width = static_cast<uint32_t>(metadata.width);
            desc.Height = static_cast<uint32_t>(metadata.height);
            desc.Depth = static_cast<uint32_t>(metadata.depth);
            desc.MipLevels = static_cast<uint32_t>(metadata.mipLevels);
            desc.Format = metadata.format;
            desc.Usage = 0;
            desc.BindFlags = 8;
            desc.CPUAccessFlags = 0;
            desc.MiscFlags = 0;
            hr = pDevice->CreateTexture3D(&desc, initData.ptr, reinterpret_cast<ID3D11Texture3D**>(ppResource));
            break;
        }
        default:
            break;
    }

    return hr;
}

} // namespace DirectX
}   // namespace f4m_141d47930

// @f4 0x141d47d60
#pragma push_macro("E_FAIL")
#pragma push_macro("E_INVALIDARG")
#pragma push_macro("FAILED")
#pragma push_macro("S_OK")
namespace f4m_141d47d60 {
typedef long HRESULT;
typedef unsigned int UINT;

#define S_OK ((HRESULT)0)
#define E_INVALIDARG ((HRESULT)0x80070057L)
#define E_FAIL ((HRESULT)0x80004005L)
#define FAILED(hr) (((HRESULT)(hr)) < 0)

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

enum TEX_DIMENSION
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

enum
{
    TEX_MISC_TEXTURECUBE = 0x4
};

enum D3D11_SRV_DIMENSION
{
    D3D11_SRV_DIMENSION_UNKNOWN = 0,
    D3D11_SRV_DIMENSION_BUFFER = 1,
    D3D11_SRV_DIMENSION_TEXTURE1D = 2,
    D3D11_SRV_DIMENSION_TEXTURE1DARRAY = 3,
    D3D11_SRV_DIMENSION_TEXTURE2D = 4,
    D3D11_SRV_DIMENSION_TEXTURE2DARRAY = 5,
    D3D11_SRV_DIMENSION_TEXTURE2DMS = 6,
    D3D11_SRV_DIMENSION_TEXTURE2DMSARRAY = 7,
    D3D11_SRV_DIMENSION_TEXTURE3D = 8,
    D3D11_SRV_DIMENSION_TEXTURECUBE = 9,
    D3D11_SRV_DIMENSION_TEXTURECUBEARRAY = 10
};

struct ID3D11Resource;
struct ID3D11ShaderResourceView;

struct D3D11_SHADER_RESOURCE_VIEW_DESC
{
    DXGI_FORMAT Format;
    D3D11_SRV_DIMENSION ViewDimension;
    union
    {
        struct
        {
            UINT MostDetailedMip;
            UINT MipLevels;
        } Texture1D;
        struct
        {
            UINT MostDetailedMip;
            UINT MipLevels;
            UINT FirstArraySlice;
            UINT ArraySize;
        } Texture1DArray;
        struct
        {
            UINT MostDetailedMip;
            UINT MipLevels;
        } Texture2D;
        struct
        {
            UINT MostDetailedMip;
            UINT MipLevels;
            UINT FirstArraySlice;
            UINT ArraySize;
        } Texture2DArray;
        struct
        {
            UINT MostDetailedMip;
            UINT MipLevels;
            UINT First2DArrayFace;
            UINT NumCubes;
        } TextureCubeArray;
        struct
        {
            UINT MostDetailedMip;
            UINT MipLevels;
        } TextureCube;
        struct
        {
            UINT MostDetailedMip;
            UINT MipLevels;
        } Texture3D;
    };
};

struct ID3D11Resource
{
    virtual HRESULT QueryInterface(void*, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11Device
{
    virtual HRESULT QueryInterface(void*, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual HRESULT CreateBuffer(void*, void*, void*) = 0;
    virtual HRESULT CreateTexture1D(void*, void*, void*) = 0;
    virtual HRESULT CreateTexture2D(void*, void*, void*) = 0;
    virtual HRESULT CreateTexture3D(void*, void*, void*) = 0;
    virtual HRESULT CreateShaderResourceView(ID3D11Resource* pResource, const D3D11_SHADER_RESOURCE_VIEW_DESC* pDesc,
                                             ID3D11ShaderResourceView** ppSRView) = 0;
};

template <class T>
class ScopedObject
{
public:
    ScopedObject() : m_ptr(nullptr) {}
    ~ScopedObject()
    {
        if (m_ptr)
            m_ptr->Release();
    }

    T** GetAddressOf() { return &m_ptr; }
    T* Get() const { return m_ptr; }

private:
    ScopedObject(const ScopedObject&);
    ScopedObject& operator=(const ScopedObject&);

    T* m_ptr;
};

namespace DirectX
{
struct Image;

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
};

HRESULT CreateTexture(ID3D11Device* d3dDevice, const Image* image, uint64_t flags, const TexMetadata& metadata,
                      ID3D11Resource** texture);

// src: PDB 1.10.155
HRESULT CreateShaderResourceView(ID3D11Device* d3dDevice, const Image* image, uint64_t flags,
                                 const TexMetadata& metadata, ID3D11ShaderResourceView** textureView)
{
    if (!textureView)
        return E_INVALIDARG;

    ScopedObject<ID3D11Resource> res;
    HRESULT hr = CreateTexture(d3dDevice, image, flags, metadata, res.GetAddressOf());
    if (FAILED(hr))
        return hr;

    D3D11_SHADER_RESOURCE_VIEW_DESC desc = {};
    desc.Format = metadata.format;

    switch (metadata.dimension)
    {
    case TEX_DIMENSION_TEXTURE1D:
        if (metadata.arraySize > 1)
        {
            desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE1DARRAY;
            desc.Texture1DArray.MipLevels = static_cast<UINT>(metadata.mipLevels);
            desc.Texture1DArray.ArraySize = static_cast<UINT>(metadata.arraySize);
        }
        else
        {
            desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE1D;
            desc.Texture1D.MipLevels = static_cast<UINT>(metadata.mipLevels);
        }
        break;

    case TEX_DIMENSION_TEXTURE2D:
        if (metadata.miscFlags & TEX_MISC_TEXTURECUBE)
        {
            if (metadata.arraySize > 6)
            {
                desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBEARRAY;
                desc.TextureCubeArray.MipLevels = static_cast<UINT>(metadata.mipLevels);
                desc.TextureCubeArray.NumCubes = static_cast<UINT>(metadata.arraySize / 6);
            }
            else
            {
                desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBE;
                desc.TextureCube.MipLevels = static_cast<UINT>(metadata.mipLevels);
            }
        }
        else if (metadata.arraySize > 1)
        {
            desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
            desc.Texture2DArray.MipLevels = static_cast<UINT>(metadata.mipLevels);
            desc.Texture2DArray.ArraySize = static_cast<UINT>(metadata.arraySize);
        }
        else
        {
            desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
            desc.Texture2D.MipLevels = static_cast<UINT>(metadata.mipLevels);
        }
        break;

    case TEX_DIMENSION_TEXTURE3D:
        desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE3D;
        desc.Texture3D.MipLevels = static_cast<UINT>(metadata.mipLevels);
        break;

    default:
        return E_FAIL;
    }

    hr = d3dDevice->CreateShaderResourceView(res.Get(), &desc, textureView);
    if (FAILED(hr))
        return hr;
    return S_OK;
}
} // namespace DirectX
}   // namespace f4m_141d47d60
#pragma pop_macro("E_FAIL")
#pragma pop_macro("E_INVALIDARG")
#pragma pop_macro("FAILED")
#pragma pop_macro("S_OK")

// @f4 0x141d47ed0
namespace f4m_141d47ed0 {
typedef struct _GUID {
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t Data4[8];
} GUID;

extern "C" {
    extern const GUID DAT_142e3ad50;
    extern const GUID DAT_142e352e8;
    extern const GUID DAT_142e3ad60;
}

enum DXGI_FORMAT {
    DXGI_FORMAT_UNKNOWN = 0
};

enum D3D11_RESOURCE_DIMENSION {
    D3D11_RESOURCE_DIMENSION_UNKNOWN = 0,
    D3D11_RESOURCE_DIMENSION_BUFFER = 1,
    D3D11_RESOURCE_DIMENSION_TEXTURE1D = 2,
    D3D11_RESOURCE_DIMENSION_TEXTURE2D = 3,
    D3D11_RESOURCE_DIMENSION_TEXTURE3D = 4
};

enum D3D11_USAGE {
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_IMMUTABLE = 1,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3
};

struct DXGI_SAMPLE_DESC {
    uint32_t Count;
    uint32_t Quality;
};

struct D3D11_TEXTURE1D_DESC {
    uint32_t Width;
    uint32_t MipLevels;
    uint32_t ArraySize;
    DXGI_FORMAT Format;
    D3D11_USAGE Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};

struct D3D11_TEXTURE2D_DESC {
    uint32_t Width;
    uint32_t Height;
    uint32_t MipLevels;
    uint32_t ArraySize;
    DXGI_FORMAT Format;
    DXGI_SAMPLE_DESC SampleDesc;
    D3D11_USAGE Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};

struct D3D11_TEXTURE3D_DESC {
    uint32_t Width;
    uint32_t Height;
    uint32_t Depth;
    uint32_t MipLevels;
    DXGI_FORMAT Format;
    D3D11_USAGE Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};

struct IUnknown {
    virtual long QueryInterface(const GUID& riid, void** ppvObject);
    virtual uint32_t AddRef();
    virtual uint32_t Release();
};

struct ID3D11DeviceChild : public IUnknown {
    virtual void GetDevice(void** ppDevice);
    virtual long GetPrivateData(const GUID& guid, uint32_t* pDataSize, void* pData);
    virtual long SetPrivateData(const GUID& guid, uint32_t DataSize, const void* pData);
    virtual long SetPrivateDataInterface(const GUID& guid, const IUnknown* pData);
};

struct ID3D11Resource : public ID3D11DeviceChild {
    virtual void GetType(D3D11_RESOURCE_DIMENSION* pResourceDimension);
    virtual void SetEvictionPriority(uint32_t EvictionPriority);
    virtual uint32_t GetEvictionPriority();
};

struct __declspec(uuid("f8fb5c27-c6b3-4f75-a4c8-439af2ef564c")) ID3D11Texture1D : public ID3D11Resource {
    virtual void GetDesc(D3D11_TEXTURE1D_DESC* pDesc);
};

struct __declspec(uuid("6f15aaf2-d208-4e89-9ab4-489535d34f9c")) ID3D11Texture2D : public ID3D11Resource {
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* pDesc);
};

struct __declspec(uuid("037e866e-f56d-4357-a8af-9dabbe6e250e")) ID3D11Texture3D : public ID3D11Resource {
    virtual void GetDesc(D3D11_TEXTURE3D_DESC* pDesc);
};

struct ID3D11Device : public IUnknown {
    virtual void v03();
    virtual long CreateTexture1D(const D3D11_TEXTURE1D_DESC* pDesc, const void* pInitialData, ID3D11Texture1D** ppTexture1D);
    virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC* pDesc, const void* pInitialData, ID3D11Texture2D** ppTexture2D);
    virtual long CreateTexture3D(const D3D11_TEXTURE3D_DESC* pDesc, const void* pInitialData, ID3D11Texture3D** ppTexture3D);
};

struct ID3D11DeviceContext : public ID3D11DeviceChild {
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void CopyResource(ID3D11Resource* pDstResource, ID3D11Resource* pSrcResource);
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void ResolveSubresource(ID3D11Resource* pDstResource, uint32_t DstSubresource, ID3D11Resource* pSrcResource, uint32_t SrcSubresource, DXGI_FORMAT Format);
};

template <class T>
class ScopedObject {
public:
    explicit ScopedObject(T* p = 0) : _pointer(p) {}
    ~ScopedObject() {
        if (_pointer) {
            _pointer->Release();
            _pointer = 0;
        }
    }

    T* Get() const { return _pointer; }
    T* operator->() const { return _pointer; }
    T** operator&() { return &_pointer; }

private:
    T* _pointer;
};

namespace DirectX {

enum TEX_DIMENSION {
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

struct TexMetadata {
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;
};

class ScratchImage {
public:
    long Initialize(const TexMetadata& mdata);
    void Release();
};

} // namespace DirectX

extern "C" long FUN_141d48380(ID3D11DeviceContext* pContext, ID3D11Resource* pSource, const DirectX::TexMetadata& metadata, DirectX::ScratchImage& result);

namespace DirectX {

static __forceinline uint32_t D3D11CalcSubresource(uint32_t MipSlice, uint32_t ArraySlice, uint32_t MipLevels) {
    return MipSlice + ArraySlice * MipLevels;
}

// src: PC_PDB_2019 0x141d47ed0
long CaptureTexture(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, ID3D11Resource* pSource, ScratchImage& result) {
    if (!pDevice || !pContext || !pSource) {
        return static_cast<long>(0x80070057u);
    }

    D3D11_RESOURCE_DIMENSION resType = D3D11_RESOURCE_DIMENSION_UNKNOWN;
    pSource->GetType(&resType);

    long hr = static_cast<long>(0x80004005u);

    switch (resType) {
    case D3D11_RESOURCE_DIMENSION_TEXTURE1D: {
        ScopedObject<ID3D11Texture1D> pTexture;
        hr = pSource->QueryInterface(DAT_142e3ad50, reinterpret_cast<void**>(&pTexture));
        if (hr < 0) {
            break;
        }

        D3D11_TEXTURE1D_DESC desc;
        pTexture->GetDesc(&desc);

        desc.BindFlags = 0;
        desc.MiscFlags = 0;
        desc.CPUAccessFlags = 0x20000;
        desc.Usage = D3D11_USAGE_STAGING;

        ScopedObject<ID3D11Texture1D> pStaging;
        hr = pDevice->CreateTexture1D(&desc, 0, &pStaging);
        if (hr < 0) {
            break;
        }

        pContext->CopyResource(pStaging.Get(), pSource);

        TexMetadata mdata;
        mdata.width = desc.Width;
        mdata.depth = 1;
        mdata.height = 1;
        mdata.arraySize = desc.ArraySize;
        mdata.mipLevels = desc.MipLevels;
        mdata.miscFlags = 0;
        mdata.format = desc.Format;
        mdata.dimension = TEX_DIMENSION_TEXTURE1D;

        hr = result.Initialize(mdata);
        if (hr < 0) {
            break;
        }

        hr = FUN_141d48380(pContext, pStaging.Get(), mdata, result);
        break;
    }

    case D3D11_RESOURCE_DIMENSION_TEXTURE2D: {
        ScopedObject<ID3D11Texture2D> pTexture;
        hr = pSource->QueryInterface(DAT_142e352e8, reinterpret_cast<void**>(&pTexture));
        if (hr < 0) {
            break;
        }

        D3D11_TEXTURE2D_DESC desc;
        pTexture->GetDesc(&desc);

        ScopedObject<ID3D11Texture2D> pStaging;
        if (desc.SampleDesc.Count > 1) {
            desc.SampleDesc.Count = 1;
            desc.SampleDesc.Quality = 0;

            ScopedObject<ID3D11Texture2D> pTemp;
            hr = pDevice->CreateTexture2D(&desc, 0, &pTemp);
            if (hr < 0) {
                break;
            }

            for (uint32_t item = 0; item < desc.ArraySize; ++item) {
                for (uint32_t level = 0; level < desc.MipLevels; ++level) {
                    uint32_t index = D3D11CalcSubresource(level, item, desc.MipLevels);
                    pContext->ResolveSubresource(pTemp.Get(), index, pSource, index, desc.Format);
                }
            }

            desc.BindFlags = 0;
            desc.MiscFlags &= 0x4;
            desc.CPUAccessFlags = 0x20000;
            desc.Usage = D3D11_USAGE_STAGING;

            hr = pDevice->CreateTexture2D(&desc, 0, &pStaging);
            if (hr < 0) {
                break;
            }

            pContext->CopyResource(pStaging.Get(), pTemp.Get());
        } else {
            desc.BindFlags = 0;
            desc.MiscFlags &= 0x4;
            desc.CPUAccessFlags = 0x20000;
            desc.Usage = D3D11_USAGE_STAGING;

            hr = pDevice->CreateTexture2D(&desc, 0, &pStaging);
            if (hr < 0) {
                break;
            }

            pContext->CopyResource(pStaging.Get(), pSource);
        }

        TexMetadata mdata;
        mdata.width = desc.Width;
        mdata.height = desc.Height;
        mdata.depth = 1;
        mdata.arraySize = desc.ArraySize;
        mdata.mipLevels = desc.MipLevels;
        mdata.miscFlags = (desc.MiscFlags & 0x4) ? 0x4 : 0;
        mdata.format = desc.Format;
        mdata.dimension = TEX_DIMENSION_TEXTURE2D;

        hr = result.Initialize(mdata);
        if (hr < 0) {
            break;
        }

        hr = FUN_141d48380(pContext, pStaging.Get(), mdata, result);
        break;
    }

    case D3D11_RESOURCE_DIMENSION_TEXTURE3D: {
        ScopedObject<ID3D11Texture3D> pTexture;
        hr = pSource->QueryInterface(DAT_142e3ad60, reinterpret_cast<void**>(&pTexture));
        if (hr < 0) {
            break;
        }

        D3D11_TEXTURE3D_DESC desc;
        pTexture->GetDesc(&desc);

        desc.BindFlags = 0;
        desc.MiscFlags = 0;
        desc.CPUAccessFlags = 0x20000;
        desc.Usage = D3D11_USAGE_STAGING;

        ScopedObject<ID3D11Texture3D> pStaging;
        hr = pDevice->CreateTexture3D(&desc, 0, &pStaging);
        if (hr < 0) {
            break;
        }

        pContext->CopyResource(pStaging.Get(), pSource);

        TexMetadata mdata;
        mdata.width = desc.Width;
        mdata.height = desc.Height;
        mdata.depth = desc.Depth;
        mdata.arraySize = 1;
        mdata.mipLevels = desc.MipLevels;
        mdata.miscFlags = 0;
        mdata.format = desc.Format;
        mdata.dimension = TEX_DIMENSION_TEXTURE3D;

        hr = result.Initialize(mdata);
        if (hr < 0) {
            break;
        }

        hr = FUN_141d48380(pContext, pStaging.Get(), mdata, result);
        break;
    }

    default:
        hr = static_cast<long>(0x80004005u);
        break;
    }

    if (hr < 0) {
        result.Release();
        return hr;
    }

    return 0;
}

} // namespace DirectX
}   // namespace f4m_141d47ed0
