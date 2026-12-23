// src/f4staging/f4blk_141d40000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <memory>
#include <emmintrin.h>

// @f4 0x141d450e0
namespace f4m_141d450e0 {
// src: PC_PDB_2019 0x141d450e0 DirectX::_ConvertFromWIC (BSGraphics/Win32/DirectXTex/DirectXTexConvert.cpp)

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

long FUN_141d450e0(const DirectX::Image& srcImage, const GUID& pfGUID, unsigned long filter, float threshold,
                   const DirectX::Image& destImage)
{
  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  ScopedObject<IWICFormatConverter> FC;
  long hr = pWIC->CreateFormatConverter(&FC);
  if (hr < 0) return hr;

  int canConvert = 0;
  hr = FC->CanConvert(pfGUID, DAT_142e39138, &canConvert);
  if (hr < 0 || !canConvert) return (long)0x8000FFFF;

  DirectX::ScratchImage temp;
  hr = temp.Initialize2D(DXGI_FORMAT_R32G32B32A32_FLOAT, srcImage.width, srcImage.height, 1, 1);
  if (hr < 0) return hr;

  const DirectX::Image* timg = temp.GetImage(0, 0, 0);
  if (!timg) return (long)0x80004003;

  ScopedObject<IWICBitmap> source;
  hr = pWIC->CreateBitmapFromMemory((unsigned int)srcImage.width, (unsigned int)srcImage.height, pfGUID,
                                    (unsigned int)srcImage.rowPitch, (unsigned int)srcImage.slicePitch,
                                    srcImage.pixels, &source);
  if (hr < 0) return hr;

  hr = FC->Initialize(source.Get(), DAT_142e39138, GetWICDither(filter), 0, threshold, 0);
  if (hr < 0) return hr;

  hr = FC->CopyPixels(0, (unsigned int)timg->rowPitch, (unsigned int)timg->slicePitch, timg->pixels);
  if (hr < 0) return hr;

  uint8_t* pSrc = timg->pixels;
  uint8_t* pDest = destImage.pixels;
  if (!pSrc || !pDest) return (long)0x80004003;

  for (size_t h = 0; h < srcImage.height; ++h) {
    DirectX::_ConvertScanline((DirectX::XMVECTOR*)pSrc, srcImage.width, destImage.format,
                              DXGI_FORMAT_R32G32B32A32_FLOAT, filter);
    if (!DirectX::_StoreScanline(pDest, destImage.rowPitch, destImage.format, (const DirectX::XMVECTOR*)pSrc,
                                 srcImage.width))
      return (long)0x80004005;
    pSrc += timg->rowPitch;
    pDest += destImage.rowPitch;
  }
  return 0;
}
}   // namespace f4m_141d450e0

// @f4 0x141d453b0
namespace f4m_141d453b0 {
// src: PC_PDB_2019 0x141d453b0 DirectX::_ConvertToWIC (BSGraphics/Win32/DirectXTex/DirectXTexConvert.cpp)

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
bool _LoadScanline(XMVECTOR* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format);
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

long FUN_141d453b0(const DirectX::Image& srcImage, const GUID& targetGUID, unsigned long filter, float threshold,
                   const DirectX::Image& destImage)
{
  IWICImagingFactory* pWIC = DirectX::_GetWIC();
  if (!pWIC) return (long)0x80004002;

  ScopedObject<IWICFormatConverter> FC;
  long hr = pWIC->CreateFormatConverter(&FC);
  if (hr < 0) return hr;

  int canConvert = 0;
  hr = FC->CanConvert(DAT_142e39138, targetGUID, &canConvert);
  if (hr < 0 || !canConvert) return (long)0x8000FFFF;

  DirectX::ScratchImage temp;
  hr = temp.Initialize2D(DXGI_FORMAT_R32G32B32A32_FLOAT, srcImage.width, srcImage.height, 1, 1);
  if (hr < 0) return hr;

  const DirectX::Image* timg = temp.GetImage(0, 0, 0);
  if (!timg) return (long)0x80004003;

  const uint8_t* pSrc = srcImage.pixels;
  if (!pSrc) return (long)0x80004003;

  uint8_t* pDest = timg->pixels;
  if (!pDest) return (long)0x80004003;

  for (size_t h = 0; h < srcImage.height; ++h) {
    if (!DirectX::_LoadScanline((DirectX::XMVECTOR*)pDest, srcImage.width, pSrc, srcImage.rowPitch, srcImage.format))
      return (long)0x80004005;
    DirectX::_ConvertScanline((DirectX::XMVECTOR*)pDest, srcImage.width, DXGI_FORMAT_R32G32B32A32_FLOAT,
                              srcImage.format, filter);
    pSrc += srcImage.rowPitch;
    pDest += timg->rowPitch;
  }

  ScopedObject<IWICBitmap> source;
  hr = pWIC->CreateBitmapFromMemory((unsigned int)timg->width, (unsigned int)timg->height, DAT_142e39138,
                                    (unsigned int)timg->rowPitch, (unsigned int)timg->slicePitch,
                                    timg->pixels, &source);
  if (hr < 0) return hr;

  hr = FC->Initialize(source.Get(), targetGUID, GetWICDither(filter), 0, threshold, 0);
  if (hr < 0) return hr;

  hr = FC->CopyPixels(0, (unsigned int)destImage.rowPitch, (unsigned int)destImage.slicePitch, destImage.pixels);
  if (hr < 0) return hr;

  return 0;
}
}   // namespace f4m_141d453b0

// @f4 0x141d45680
namespace f4m_141d45680 {
typedef long HRESULT;
typedef unsigned long DWORD;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

struct aligned_deleter
{
    void operator()(void* p) throw() { MemoryManager::Instance().Deallocate(p, true); }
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

typedef std::unique_ptr<XMVECTOR, aligned_deleter> ScopedAlignedArrayXMVECTOR;

bool _LoadScanline(XMVECTOR* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format) throw();
bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count) throw();
void _ConvertScanline(XMVECTOR* pBuffer, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, DWORD flags) throw();

// src: PC_PDB_2019 0x141d45680
HRESULT _Convert(const Image& srcImage, DWORD filter, const Image& destImage) throw()
{
    const size_t scanlineSize = sizeof(XMVECTOR) * srcImage.width;
    ScopedAlignedArrayXMVECTOR scanline(reinterpret_cast<XMVECTOR*>(MemoryManager::Instance().Allocate(scanlineSize, 16, true)));
    if (!scanline)
        return static_cast<HRESULT>(0x8007000eL);

    const uint8_t* pSrc = srcImage.pixels;
    uint8_t* pDest = destImage.pixels;
    if (!pSrc || !pDest)
        return static_cast<HRESULT>(0x80004003L);

    for (size_t h = 0; h < srcImage.height; ++h)
    {
        if (!_LoadScanline(scanline.get(), srcImage.width, pSrc, srcImage.rowPitch, srcImage.format))
            return static_cast<HRESULT>(0x80004005L);

        _ConvertScanline(scanline.get(), srcImage.width, destImage.format, srcImage.format, filter);

        if (!_StoreScanline(pDest, destImage.rowPitch, destImage.format, scanline.get(), srcImage.width))
            return static_cast<HRESULT>(0x80004005L);

        pSrc += srcImage.rowPitch;
        pDest += destImage.rowPitch;
    }

    return 0;
}
}
}   // namespace f4m_141d45680

// @f4 0x141d458d0
namespace f4m_141d458d0 {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(uint8_t* heap, uint32_t* state);
void FUN_141b0f2e0(uint8_t* heap, void* block, bool flag);

void FUN_141d458d0(void** blockHolder) {
    void* block = *blockHolder;
    if (block == nullptr) {
        return;
    }
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141d458d0

// @f4 0x141d45930
namespace f4m_141d45930 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f2e0(void*, void*, bool);
void FUN_141b0f450(void*, void*);

void FUN_141d45930(void*, void* object)
{
    if (object != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, true);
    }
}
}   // namespace f4m_141d45930

// @f4 0x141d45980
namespace f4m_141d45980 {
// src: DirectXTex (MIT License, Microsoft Corporation), IsTypeless in
// DirectXTex.inl: true for the DXGI formats without a fixed number type.

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

bool FUN_141d45980(DXGI_FORMAT fmt)
{
    switch (static_cast<int>(fmt))
    {
    case 1:  // R32G32B32A32_TYPELESS
    case 5:  // R32G32B32_TYPELESS
    case 9:  // R16G16B16A16_TYPELESS
    case 15: // R32G32_TYPELESS
    case 19: // R32G8X24_TYPELESS
    case 21: // R32_FLOAT_X8X24_TYPELESS
    case 22: // X32_TYPELESS_G8X24_UINT
    case 23: // R10G10B10A2_TYPELESS
    case 27: // R8G8B8A8_TYPELESS
    case 33: // R16G16_TYPELESS
    case 39: // R32_TYPELESS
    case 44: // R24G8_TYPELESS
    case 46: // R24_UNORM_X8_TYPELESS
    case 47: // X24_TYPELESS_G8_UINT
    case 48: // R8G8_TYPELESS
    case 53: // R16_TYPELESS
    case 60: // R8_TYPELESS
    case 70: // BC1_TYPELESS
    case 73: // BC2_TYPELESS
    case 76: // BC3_TYPELESS
    case 79: // BC4_TYPELESS
    case 82: // BC5_TYPELESS
    case 90: // B8G8R8A8_TYPELESS
    case 92: // B8G8R8X8_TYPELESS
    case 94: // BC6H_TYPELESS
    case 97: // BC7_TYPELESS
        return true;

    default:
        return false;
    }
}
}   // namespace f4m_141d45980

// @f4 0x141d45a20
namespace f4m_141d45a20 {
extern "C" {
    extern __m128 DAT_142e3acb0;
}

extern "C" __m128 FUN_141d45a20(__m128 a1, __m128 a2)
{
    __m128 mask = DAT_142e3acb0;
    __m128 v0 = _mm_load_ps(reinterpret_cast<float*>(&a2));
    __m128 v1 = _mm_load_ps(reinterpret_cast<float*>(&a1));
    __m128 v2 = _mm_shuffle_ps(v0, v0, 0xC6);
    __m128 v3 = _mm_shuffle_ps(v1, v1, 0xC6);
    __m128 v4 = _mm_and_ps(v2, mask);
    __m128 v5 = _mm_andnot_ps(mask, v3);
    __m128 res = _mm_or_ps(v5, v4);
    return res;
}
}   // namespace f4m_141d45a20

// @f4 0x141d45a50
namespace f4m_141d45a50 {
// src: PC_PDB_2019 0x141d45a50
// src: Windows SDK 8.0 DirectXMathConvert.inl (DirectXMath 3.03); DirectXTex jan2013 DirectXTexConvert.cpp

namespace DirectX
{

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMVECTORF32
{
    union
    {
        float f[4];
        XMVECTOR v;
    };

    inline operator XMVECTOR() const { return v; }
};

extern const XMVECTORF32 DAT_142d398d0;
extern const XMVECTORF32 DAT_142cebcb0;

XMVECTOR XMConvertVectorFloatToInt(FXMVECTOR VFloat, uint32_t MulExponent)
{
    XMVECTOR vResult = _mm_set_ps1((float)(1U << MulExponent));
    vResult = _mm_mul_ps(vResult, VFloat);
    XMVECTOR vOverflow = _mm_cmpgt_ps(vResult, DAT_142d398d0);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vResult = _mm_and_ps(vOverflow, DAT_142cebcb0);
    vOverflow = _mm_andnot_ps(vOverflow, _mm_castsi128_ps(vResulti));
    vOverflow = _mm_or_ps(vOverflow, vResult);
    return vOverflow;
}

}
}   // namespace f4m_141d45a50

// @f4 0x141d45a90
namespace f4m_141d45a90 {
// src: PC_PDB_2019 0x141d45a90
// src: Windows SDK 8.0 DirectXMathConvert.inl (DirectXMath 3.03); DirectXTex jan2013 DirectXTexConvert.cpp

namespace DirectX
{

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMVECTORF32
{
    union
    {
        float f[4];
        XMVECTOR v;
    };

    inline operator XMVECTOR() const { return v; }
};

extern const XMVECTORF32 DAT_142c5af10;
extern const XMVECTORF32 DAT_142d398e0;
extern const XMVECTORF32 DAT_142d39900;
extern const XMVECTORF32 DAT_142cebc90;

XMVECTOR XMConvertVectorFloatToUInt(FXMVECTOR VFloat, uint32_t MulExponent)
{
    XMVECTOR vResult = _mm_set_ps1(static_cast<float>(1U << MulExponent));
    vResult = _mm_mul_ps(vResult, VFloat);
    vResult = _mm_max_ps(vResult, DAT_142c5af10);
    XMVECTOR vOverflow = _mm_cmpgt_ps(vResult, DAT_142d398e0);
    XMVECTOR vValue = DAT_142d39900;
    XMVECTOR vMask = _mm_cmpge_ps(vResult, vValue);
    vValue = _mm_and_ps(vValue, vMask);
    vResult = _mm_sub_ps(vResult, vValue);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vMask = _mm_and_ps(vMask, DAT_142cebc90);
    vResult = _mm_xor_ps(_mm_castsi128_ps(vResulti), vMask);
    vResult = _mm_or_ps(vResult, vOverflow);
    return vResult;
}

}
}   // namespace f4m_141d45a90

// @f4 0x141d45af0
namespace f4m_141d45af0 {
// Reasoned: four fixed-point integers to floats, scaled by 2^-shift (the scale built from its float bits).
__m128 FUN_141d45af0(const __m128i& value, int32_t shift)
{
    __m128 scale = _mm_castsi128_ps(_mm_set1_epi32(0x3F800000 - (shift << 23)));
    return _mm_mul_ps(scale, _mm_cvtepi32_ps(value));
}
}   // namespace f4m_141d45af0

// @f4 0x141d45b10
namespace f4m_141d45b10 {
struct __declspec(align(16)) Vec4_141d45b10 {
    float x, y, z, w;
};

__m128 FUN_141d45b10(const int8_t* p)
{
    Vec4_141d45b10 v;
    v.z = 0.0f;
    v.w = 0.0f;
    v.x = (float)p[0];
    v.y = (float)p[1];
    return _mm_load_ps(&v.x);
}
}   // namespace f4m_141d45b10

// @f4 0x141d45b80
namespace f4m_141d45b80 {
extern "C" float DAT_142c865c8;

extern "C" __m128 FUN_141d45b80(const uint8_t* self)
{
    __declspec(align(16)) float buf[4];
    if (self[0] == 0x80) {
        buf[0] = -1.0f;
    } else {
        buf[0] = static_cast<float>(static_cast<int8_t>(self[0])) * DAT_142c865c8;
    }
    if (self[1] == 0x80) {
        buf[1] = -1.0f;
    } else {
        buf[1] = static_cast<float>(static_cast<int8_t>(self[1])) * DAT_142c865c8;
    }
    buf[2] = 0.0f;
    buf[3] = 0.0f;
    return _mm_load_ps(buf);
}
}   // namespace f4m_141d45b80

// @f4 0x141d45c40
namespace f4m_141d45c40 {
// src: PC_PDB_2019 0x141d45c40
// src: DirectXMath mar2013 DirectXPackedVector.inl

namespace DirectX
{

typedef __m128 XMVECTOR;

__declspec(align(16)) struct XMVECTORF32
{
    union
    {
        float f[4];
        XMVECTOR v;
    };
};

extern const XMVECTORF32 DAT_142c49380;

struct XMFLOAT3PK
{
    uint32_t xm : 6;
    uint32_t xe : 5;
    uint32_t ym : 6;
    uint32_t ye : 5;
    uint32_t zm : 5;
    uint32_t ze : 5;
};

namespace PackedVector
{

XMVECTOR XMLoadFloat3PK(const XMFLOAT3PK* pSource)
{
    __declspec(align(16)) uint32_t Result[4];
    uint32_t Mantissa;
    uint32_t Exponent;

    Mantissa = pSource->xm;

    if (pSource->xe == 0x1f)
    {
        Result[0] = 0x7f800000 | (pSource->xm << 17);
    }
    else
    {
        if (pSource->xe != 0)
        {
            Exponent = pSource->xe;
        }
        else if (Mantissa != 0)
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x40) == 0);

            Mantissa &= 0x3F;
        }
        else
        {
            Exponent = (uint32_t)-112;
        }

        Result[0] = ((Exponent + 112) << 23) | (Mantissa << 17);
    }

    Mantissa = pSource->ym;

    if (pSource->ye == 0x1f)
    {
        Result[1] = 0x7f800000 | (pSource->ym << 17);
    }
    else
    {
        if (pSource->ye != 0)
        {
            Exponent = pSource->ye;
        }
        else if (Mantissa != 0)
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x40) == 0);

            Mantissa &= 0x3F;
        }
        else
        {
            Exponent = (uint32_t)-112;
        }

        Result[1] = ((Exponent + 112) << 23) | (Mantissa << 17);
    }

    Mantissa = pSource->zm;

    if (pSource->ze == 0x1f)
    {
        Result[2] = 0x7f800000 | (pSource->zm << 17);
    }
    else
    {
        if (pSource->ze != 0)
        {
            Exponent = pSource->ze;
        }
        else if (Mantissa != 0)
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x20) == 0);

            Mantissa &= 0x1F;
        }
        else
        {
            Exponent = (uint32_t)-112;
        }

        Result[2] = ((Exponent + 112) << 23) | (Mantissa << 18);
    }

    XMVECTOR V = _mm_load_ps(reinterpret_cast<const float*>(Result));
    return _mm_and_ps(V, DAT_142c49380.v);
}

}

}
}   // namespace f4m_141d45c40

// @f4 0x141d45d70
namespace f4m_141d45d70 {
namespace DirectX
{
typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMFLOAT3A
{
    float x;
    float y;
    float z;
};

inline void XMStoreFloat3A(XMFLOAT3A* pDestination, FXMVECTOR V)
{
    XMVECTOR T = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_storel_epi64(reinterpret_cast<__m128i*>(pDestination), _mm_castps_si128(V));
    _mm_store_ss(&pDestination->z, T);
}

extern const XMVECTOR DAT_142c49380;   // g_XMMask3

inline XMVECTOR XMLoadFloat3A(const XMFLOAT3A* pSource)
{
    __m128 V = _mm_load_ps(&pSource->x);
    return _mm_and_ps(V, DAT_142c49380);
}

template <class T>
inline T XMMax(T a, T b)
{
    return (a > b) ? a : b;
}

namespace PackedVector
{
struct XMFLOAT3SE
{
    union
    {
        struct
        {
            uint32_t xm : 9;
            uint32_t ym : 9;
            uint32_t zm : 9;
            uint32_t e : 5;
        };
        uint32_t v;
    };
};

XMVECTOR XMLoadFloat3SE(const XMFLOAT3SE* pSource);

// src: PC_PDB_2019 0x141d45d70
XMVECTOR XMLoadFloat3SE(const XMFLOAT3SE* pSource)
{
    __declspec(align(16)) uint32_t Result[4];
    uint32_t Mantissa;
    uint32_t Exponent, ExpBits;

    if (pSource->e == 0x1f) // INF or NAN
    {
        Result[0] = 0x7f800000 | (pSource->xm << 14);
        Result[1] = 0x7f800000 | (pSource->ym << 14);
        Result[2] = 0x7f800000 | (pSource->zm << 14);
    }
    else if (pSource->e != 0) // The values are all normalized
    {
        Exponent = pSource->e;

        ExpBits = (Exponent + 112) << 23;

        Mantissa = pSource->xm;
        Result[0] = ExpBits | (Mantissa << 14);

        Mantissa = pSource->ym;
        Result[1] = ExpBits | (Mantissa << 14);

        Mantissa = pSource->zm;
        Result[2] = ExpBits | (Mantissa << 14);
    }
    else
    {
        // X Channel
        Mantissa = pSource->xm;

        if (Mantissa != 0) // The value is denormalized
        {
            // Normalize the value in the resulting float
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x200) == 0);

            Mantissa &= 0x1FF;
        }
        else // The value is zero
        {
            Exponent = (uint32_t)-112;
        }

        Result[0] = ((Exponent + 112) << 23) | (Mantissa << 14);

        // Y Channel
        Mantissa = pSource->ym;

        if (Mantissa != 0) // The value is denormalized
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x200) == 0);

            Mantissa &= 0x1FF;
        }
        else // The value is zero
        {
            Exponent = (uint32_t)-112;
        }

        Result[1] = ((Exponent + 112) << 23) | (Mantissa << 14);

        // Z Channel
        Mantissa = pSource->zm;

        if (Mantissa != 0) // The value is denormalized
        {
            Exponent = 1;

            do
            {
                Exponent--;
                Mantissa <<= 1;
            } while ((Mantissa & 0x200) == 0);

            Mantissa &= 0x1FF;
        }
        else // The value is zero
        {
            Exponent = (uint32_t)-112;
        }

        Result[2] = ((Exponent + 112) << 23) | (Mantissa << 14);
    }

    return XMLoadFloat3A(reinterpret_cast<const XMFLOAT3A*>(&Result));
}
}
}
}   // namespace f4m_141d45d70
