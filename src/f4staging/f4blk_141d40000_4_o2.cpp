// src/f4staging/f4blk_141d40000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <algorithm>

// @f4 0x141d44370
namespace f4m_141d44370 {
extern "C" int FUN_141d3f060(void* self, uint32_t a, void* b, void* c, uint64_t d, uint64_t e);
extern "C" void* FUN_141d3fa60(void* self, uint32_t a, uint32_t b, uint32_t c);
extern "C" void FUN_141d3f990(void* self);
extern "C" bool FUN_141d40d30(void* a, void* b, void* c, void* d, uint32_t e);

struct Cls_141d44370 {
    void* unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint8_t unk20[8];
    void* unk28;
};

struct Src_141d44370 {
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint8_t unk20[8];
    void* unk28;
};

extern "C" int FUN_141d44370(Cls_141d44370* self, void* arg)
{
    if (self->unk28 == nullptr) {
        return static_cast<int>(0x80004003);
    }
    int r = FUN_141d3f060(arg, 2, self->unk00, reinterpret_cast<void*>(self->unk08), 1, 1);
    if (r < 0) {
        return r;
    }
    Src_141d44370* src = static_cast<Src_141d44370*>(FUN_141d3fa60(arg, 0, 0, 0));
    if (src == nullptr) {
        FUN_141d3f990(arg);
        return static_cast<int>(0x80004003);
    }
    void* rsi = src->unk28;
    if (rsi == nullptr) {
        FUN_141d3f990(arg);
        return static_cast<int>(0x80004003);
    }
    uint8_t* rbp = static_cast<uint8_t*>(self->unk28);
    uint64_t i = 0;
    if (self->unk08 > i) {
        do {
            if (!FUN_141d40d30(rsi, self->unk00, rbp, reinterpret_cast<void*>(self->unk18), self->unk10)) {
                FUN_141d3f990(arg);
                return static_cast<int>(0x80004005);
            }
            rbp += self->unk18;
            rsi = static_cast<uint8_t*>(rsi) + src->unk18;
            ++i;
        } while (i < self->unk08);
    }
    return 0;
}
}   // namespace f4m_141d44370

// @f4 0x141d444b0
namespace f4m_141d444b0 {
// src: PC_PDB_2019 0x141d444b0
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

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

bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const __m128* pSource, size_t count);

long _ConvertFromR32G32B32A32(const Image& srcImage, const Image& destImage)
{
    if (!srcImage.pixels || !destImage.pixels)
        return static_cast<long>(0x80004003);

    if (srcImage.width != destImage.width || srcImage.height != destImage.height)
        return static_cast<long>(0x80004005);

    const uint8_t* pSrc = srcImage.pixels;
    uint8_t* pDest = destImage.pixels;

    for (size_t h = 0; h < srcImage.height; ++h)
    {
        if (!_StoreScanline(pDest, destImage.rowPitch, destImage.format, reinterpret_cast<const __m128*>(pSrc), srcImage.width))
            return static_cast<long>(0x80004005);

        pSrc += srcImage.rowPitch;
        pDest += destImage.rowPitch;
    }

    return 0;
}

}
}   // namespace f4m_141d444b0

// @f4 0x141d44570
namespace f4m_141d44570 {
// src: PC_PDB_2019 0x141d44570
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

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

class ScratchImage
{
public:
    long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
    void Release();
    const Image* GetImage(size_t mip, size_t item, size_t slice) const;
};

long _ConvertFromR32G32B32A32(const Image& srcImage, const Image& destImage);

long _ConvertFromR32G32B32A32(const Image& srcImage, DXGI_FORMAT format, ScratchImage& image)
{
    if (!srcImage.pixels)
        return static_cast<long>(0x80004003);

    long hr = image.Initialize2D(format, srcImage.width, srcImage.height, 1, 1);
    if (hr < 0)
        return hr;

    const Image* img = image.GetImage(0, 0, 0);
    if (!img)
    {
        image.Release();
        return static_cast<long>(0x80004003);
    }

    hr = _ConvertFromR32G32B32A32(srcImage, *img);
    if (hr < 0)
    {
        image.Release();
        return hr;
    }

    return 0;
}

}
}   // namespace f4m_141d44570

// @f4 0x141d44620
namespace f4m_141d44620 {
// src: PC_PDB_2019 0x141d44620
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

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
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    DXGI_FORMAT format;
    uint32_t dimension;
};

class ScratchImage
{
public:
    long Initialize(const TexMetadata& mdata);
    void Release();
    size_t GetImageCount() const { return m_nimages; }
    const Image* GetImages() const { return m_image; }

private:
    size_t m_nimages;
    size_t m_size;
    TexMetadata m_metadata;
    Image* m_image;
    uint8_t* m_memory;
};

bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const __m128* pSource, size_t count);

long _ConvertFromR32G32B32A32(const Image* srcImages, size_t nimages, const TexMetadata& metadata, DXGI_FORMAT format, ScratchImage& result)
{
    if (!srcImages)
        return static_cast<long>(0x80004003);

    result.Release();

    TexMetadata mdata2 = metadata;
    mdata2.format = format;
    long hr = result.Initialize(mdata2);
    if (hr < 0)
        return hr;

    if (nimages != result.GetImageCount())
    {
        result.Release();
        return static_cast<long>(0x80004005);
    }

    const Image* dest = result.GetImages();
    if (!dest)
    {
        result.Release();
        return static_cast<long>(0x80004003);
    }

    for (size_t index = 0; index < nimages; ++index)
    {
        const Image& src = srcImages[index];
        const Image& dst = dest[index];

        if (src.width != dst.width || src.height != dst.height)
        {
            result.Release();
            return static_cast<long>(0x80004005);
        }

        const uint8_t* pSrc = src.pixels;
        uint8_t* pDest = dst.pixels;
        if (!pSrc || !pDest)
        {
            result.Release();
            return static_cast<long>(0x80004003);
        }

        for (size_t h = 0; h < src.height; ++h)
        {
            if (!_StoreScanline(pDest, dst.rowPitch, format, reinterpret_cast<const __m128*>(pSrc), src.width))
            {
                result.Release();
                return static_cast<long>(0x80004005);
            }

            pSrc += src.rowPitch;
            pDest += dst.rowPitch;
        }
    }

    return 0;
}

}
}   // namespace f4m_141d44620

// @f4 0x141d44d50
namespace f4m_141d44d50 {
// Scale applied to the squared component before the table lookup.
extern float DAT_142e3acc4;
// Lookup table of 256 values, linearly interpolated.
extern float DAT_142e39e70[];

// Maps each of the four components through the lookup table, indexed by the scaled square of
// the component and linearly interpolated between neighbouring entries.
__m128 FUN_141d44d50(const float* color)
{
    float result[4];
    _mm_storeu_ps(result, _mm_loadu_ps(color));
    for (int i = 0; i < 4; ++i) {
        float x = result[i] * result[i] * DAT_142e3acc4;
        uint32_t index = static_cast<uint32_t>(x);
        index = std::min(index, 254u);
        float frac = x - static_cast<float>(index);
        result[i] = (DAT_142e39e70[index + 1] - DAT_142e39e70[index]) * frac + DAT_142e39e70[index];
    }
    return _mm_loadu_ps(result);
}
}   // namespace f4m_141d44d50

// @f4 0x141d44ef0
namespace f4m_141d44ef0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141d44ef0;
struct Object2_141d44ef0;

struct Object_141d44ef0
{
    int m0; // +0x0
};

struct Object2_141d44ef0
{
    int m0; // +0x0
};


int FUN_141d44ef0(void* apArg1, Object_141d44ef0* apArg2, Object2_141d44ef0* apArg3)
{
    if (apArg2->m0 == apArg3->m0)
    {
        return 0;
    }
    return (apArg2->m0 < apArg3->m0 ? -1 : 1);
}
}   // namespace f4m_141d44ef0

// @f4 0x141d44f20
namespace f4m_141d44f20 {
// src: PC_PDB_2019 0x141d44f20 DirectX::_ConvertUsingWIC (BSGraphics/Win32/DirectXTex/DirectXTexConvert.cpp)

struct _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R32G32B32A32_FLOAT = 2 };

struct IWICBitmapSource {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
  virtual long GetPixelFormat(GUID* fmt) = 0;
  virtual long GetResolution(double* x, double* y) = 0;
  virtual long CopyPalette(void* palette) = 0;
  virtual long CopyPixels(const void* rect, unsigned int stride, unsigned int bufferSize, uint8_t* buffer) = 0;
};
struct IWICBitmap : public IWICBitmapSource {};
struct IWICFormatConverter : public IWICBitmapSource {
  virtual long Initialize(IWICBitmapSource* source, const GUID& dstFormat, int dither, void* palette,
                          double alphaThresholdPercent, int paletteTranslate) = 0;
  virtual long CanConvert(const GUID& srcFormat, const GUID& dstFormat, int* canConvert) = 0;
};
struct IWICImagingFactory {
  virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
  virtual long CreateDecoderFromFilename() = 0;
  virtual long CreateDecoderFromStream() = 0;
  virtual long CreateDecoderFromFileHandle() = 0;
  virtual long CreateComponentInfo() = 0;
  virtual long CreateDecoder() = 0;
  virtual long CreateEncoder() = 0;
  virtual long CreatePalette() = 0;
  virtual long CreateFormatConverter(IWICFormatConverter** converter) = 0;
  virtual long CreateBitmapScaler() = 0;
  virtual long CreateBitmapClipper() = 0;
  virtual long CreateBitmapFlipRotator() = 0;
  virtual long CreateStream() = 0;
  virtual long CreateColorContext() = 0;
  virtual long CreateColorTransformer() = 0;
  virtual long CreateBitmap() = 0;
  virtual long CreateBitmapFromSource() = 0;
  virtual long CreateBitmapFromSourceRect() = 0;
  virtual long CreateBitmapFromMemory(unsigned int w, unsigned int h, const GUID& fmt, unsigned int stride,
                                      unsigned int bufferSize, uint8_t* buffer, IWICBitmap** bitmap) = 0;
};

extern const GUID DAT_142e39138;  // GUID_WICPixelFormat128bppRGBAFloat // src: reasoned

namespace DirectX {
typedef __m128 XMVECTOR;

struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  uint32_t miscFlags, miscFlags2;
  DXGI_FORMAT format;
  int dimension;
};

class ScratchImage {
public:
  ScratchImage() : _nimages(0), _size(0), _image(0), _memory(0) {}
  ~ScratchImage() { Release(); }
  long Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  void Release();
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

IWICImagingFactory* _GetWIC();
void _ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, unsigned long flags);
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count);
}

template<class T> class ScopedObject {  // src: reasoned
public:
  explicit ScopedObject(T* p = 0) : _pointer(p) {}
  ~ScopedObject() { if (_pointer) { _pointer->Release(); _pointer = 0; } }
  T* Get() const { return _pointer; }
  T** operator&() { return &_pointer; }
  T* operator->() const { return _pointer; }
private:
  T* _pointer;
};

inline int GetWICDither(unsigned long flags)  // src: reasoned
{
  switch (flags & 0xF0000) {
    case 0x10000: return 1;
    case 0x20000: return 8;
    default: return 0;
  }
}

long FUN_141d44f20(const DirectX::Image& srcImage, const GUID& pfGUID, const GUID& targetGUID,
                   unsigned long filter, float threshold, const DirectX::Image& destImage)
{
  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  ScopedObject<IWICFormatConverter> FC;
  long hr = pWIC->CreateFormatConverter(&FC);
  if (hr < 0) return hr;

  int canConvert = 0;
  hr = FC->CanConvert(pfGUID, targetGUID, &canConvert);
  if (hr < 0 || !canConvert) return (long)0x8000FFFF;

  ScopedObject<IWICBitmap> source;
  hr = pWIC->CreateBitmapFromMemory((unsigned int)srcImage.width, (unsigned int)srcImage.height, pfGUID,
                                    (unsigned int)srcImage.rowPitch, (unsigned int)srcImage.slicePitch,
                                    srcImage.pixels, &source);
  if (hr < 0) return hr;

  hr = FC->Initialize(source.Get(), targetGUID, GetWICDither(filter), 0, threshold, 0);
  if (hr < 0) return hr;

  hr = FC->CopyPixels(0, (unsigned int)destImage.rowPitch, (unsigned int)destImage.slicePitch, destImage.pixels);
  if (hr < 0) return hr;

  return 0;
}
}   // namespace f4m_141d44f20
