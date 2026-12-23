// src/f4staging/f4blk_141d50000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <dxgiformat.h>
#include <wincodec.h>
#include <algorithm>
#include <xmmintrin.h>
#include <memory>

// @f4 0x141d52020
namespace f4m_141d52020 {
// src: Windows SDK (GUID)
struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// src: Windows SDK (IUnknown, reduced)
struct IUnknown
{
    virtual long __stdcall QueryInterface(const _GUID& riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// src: Windows SDK (IWICBitmapSource)
struct IWICBitmapSource : public IUnknown
{
    virtual long __stdcall GetSize(unsigned int* puiWidth, unsigned int* puiHeight) = 0;
    virtual long __stdcall GetPixelFormat(_GUID* pPixelFormat) = 0;
};

// src: Windows SDK (IWICBitmap, reduced)
struct IWICBitmap : public IWICBitmapSource
{
};

// src: Windows SDK (IWICFormatConverter)
struct IWICFormatConverter : public IWICBitmapSource
{
    virtual long __stdcall GetResolution(double* pDpiX, double* pDpiY) = 0;
    virtual long __stdcall CopyPalette(void* pIPalette) = 0;
    virtual long __stdcall CopyPixels(const void* prc, unsigned int cbStride, unsigned int cbBufferSize, unsigned char* pbBuffer) = 0;
    virtual long __stdcall Initialize(IWICBitmapSource* pISource, const _GUID& dstFormat, int dither, void* pIPalette,
                                      double alphaThresholdPercent, int paletteTranslate) = 0;
};

// src: Windows SDK (IWICImagingFactory, up to CreateBitmapFromSource)
struct IWICImagingFactory : public IUnknown
{
    virtual long __stdcall CreateDecoderFromFilename() = 0;
    virtual long __stdcall CreateDecoderFromStream() = 0;
    virtual long __stdcall CreateDecoderFromFileHandle() = 0;
    virtual long __stdcall CreateComponentInfo() = 0;
    virtual long __stdcall CreateDecoder() = 0;
    virtual long __stdcall CreateEncoder() = 0;
    virtual long __stdcall CreatePalette() = 0;
    virtual long __stdcall CreateFormatConverter(IWICFormatConverter** ppIFormatConverter) = 0;
    virtual long __stdcall CreateBitmapScaler() = 0;
    virtual long __stdcall CreateBitmapClipper() = 0;
    virtual long __stdcall CreateBitmapFlipRotator() = 0;
    virtual long __stdcall CreateStream() = 0;
    virtual long __stdcall CreateColorContext() = 0;
    virtual long __stdcall CreateColorTransformer() = 0;
    virtual long __stdcall CreateBitmap() = 0;
    virtual long __stdcall CreateBitmapFromSource(IWICBitmapSource* pIBitmapSource, int option, IWICBitmap** ppIBitmap) = 0;
};

enum WICBitmapDitherType
{
    WICBitmapDitherTypeNone = 0,
    WICBitmapDitherTypeOrdered4x4 = 1,
    WICBitmapDitherTypeErrorDiffusion = 8
};

enum
{
    WICBitmapCacheOnDemand = 1,
    WICBitmapPaletteTypeCustom = 0
};

namespace DirectX
{
    enum TEX_FILTER_FLAGS
    {
        TEX_FILTER_DITHER = 0x10000,
        TEX_FILTER_DITHER_DIFFUSION = 0x20000,
        TEX_FILTER_DITHER_MASK = 0xF0000
    };

    // src: DirectXTex (ScopedObject, COM smart pointer)
    template<class T> class ScopedObject
    {
    public:
        explicit ScopedObject(T* p = 0) : _pointer(p) {}
        ~ScopedObject()
        {
            if (_pointer)
            {
                _pointer->Release();
                _pointer = 0;
            }
        }
        T* operator->() const { return _pointer; }
        T** operator&() { return &_pointer; }
        T* Get() const { return _pointer; }
    private:
        T* _pointer;
    };

    // src: DirectXTex
    inline WICBitmapDitherType _GetWICDither(unsigned long flags)
    {
        switch (flags & TEX_FILTER_DITHER_MASK)
        {
        case TEX_FILTER_DITHER:
            return WICBitmapDitherTypeOrdered4x4;
        case TEX_FILTER_DITHER_DIFFUSION:
            return WICBitmapDitherTypeErrorDiffusion;
        default:
            return WICBitmapDitherTypeNone;
        }
    }

    // src: PC_PDB_2019 0x141d52020
    long _EnsureWicBitmapPixelFormat(IWICImagingFactory* pWIC, IWICBitmap* src, unsigned long filter,
                                     const _GUID& desiredPixelFormat, IWICBitmap** dest)
    {
        if (!pWIC || !src || !dest)
            return (long)0x80004003L;

        *dest = 0;

        _GUID actualPixelFormat;
        long hr = src->GetPixelFormat(&actualPixelFormat);

        if (hr >= 0)
        {
            if (memcmp(&actualPixelFormat, &desiredPixelFormat, sizeof(_GUID)) == 0)
            {
                src->AddRef();
                *dest = src;
            }
            else
            {
                ScopedObject<IWICFormatConverter> converter;
                hr = pWIC->CreateFormatConverter(&converter);
                if (hr >= 0)
                {
                    hr = converter->Initialize(src, desiredPixelFormat, _GetWICDither(filter), 0, 0, WICBitmapPaletteTypeCustom);
                }

                if (hr >= 0)
                {
                    hr = pWIC->CreateBitmapFromSource(converter.Get(), WICBitmapCacheOnDemand, dest);
                }
            }
        }

        return hr;
    }
}
}   // namespace f4m_141d52020

// @f4 0x141d52180
namespace f4m_141d52180 {
// src: PC_PDB_2019 0x141d52180
// src: DirectXTex apr2014 DirectXTexMipmaps.cpp, _ResizeSeparateColorAndAlpha; DirectXTexP.h _GetWICInterp (MIT licence, Copyright (c) Microsoft Corporation)

struct __declspec(align(8)) _GUID { uint32_t Data1; uint16_t Data2; uint16_t Data3; uint8_t Data4[8]; };
typedef _GUID GUID;

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

struct IWICBitmapSource
{
    virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
    virtual long GetPixelFormat(GUID* fmt) = 0;
    virtual long GetResolution(double* x, double* y) = 0;
    virtual long CopyPalette(void* palette) = 0;
    virtual long CopyPixels(const void* rect, unsigned int stride, unsigned int bufferSize, uint8_t* buffer) = 0;
};

struct IWICBitmapLock
{
    virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetSize(unsigned int* w, unsigned int* h) = 0;
    virtual long GetStride(unsigned int* stride) = 0;
    virtual long GetDataPointer(unsigned int* size, uint8_t** data) = 0;
};

struct IWICBitmap : public IWICBitmapSource
{
    virtual long Lock(const void* rect, unsigned long flags, IWICBitmapLock** lock) = 0;
};

struct IWICBitmapScaler : public IWICBitmapSource
{
    virtual long Initialize(IWICBitmapSource* source, unsigned int width, unsigned int height, int mode) = 0;
};

struct IWICComponentInfo
{
    virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct IWICPixelFormatInfo
{
    virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long GetComponentType() = 0;
    virtual long GetCLSID() = 0;
    virtual long GetSigningStatus() = 0;
    virtual long GetAuthor() = 0;
    virtual long GetVendorGUID() = 0;
    virtual long GetVersion() = 0;
    virtual long GetSpecVersion() = 0;
    virtual long GetFriendlyName() = 0;
    virtual long GetFormatGUID() = 0;
    virtual long GetColorContext() = 0;
    virtual long GetBitsPerPixel(unsigned int* puiBitsPerPixel) = 0;
};

struct IWICImagingFactory
{
    virtual long QueryInterface(const GUID& riid, void** ppv) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual long CreateDecoderFromFilename() = 0;
    virtual long CreateDecoderFromStream() = 0;
    virtual long CreateDecoderFromFileHandle() = 0;
    virtual long CreateComponentInfo(const GUID& clsid, IWICComponentInfo** ppIInfo) = 0;
    virtual long CreateDecoder() = 0;
    virtual long CreateEncoder() = 0;
    virtual long CreatePalette() = 0;
    virtual long CreateFormatConverter() = 0;
    virtual long CreateBitmapScaler(IWICBitmapScaler** scaler) = 0;
    virtual long CreateBitmapClipper() = 0;
    virtual long CreateBitmapFlipRotator() = 0;
    virtual long CreateStream() = 0;
    virtual long CreateColorContext() = 0;
    virtual long CreateColorTransformer() = 0;
    virtual long CreateBitmap() = 0;
    virtual long CreateBitmapFromSource(IWICBitmapSource* source, int option, IWICBitmap** bitmap) = 0;
};

extern const GUID DAT_142e38f28;   // GUID_WICPixelFormatUndefined
extern const GUID DAT_142e39008;   // GUID_WICPixelFormat24bppBGR
extern const GUID DAT_142e39038;   // GUID_WICPixelFormat32bppBGRA
extern const GUID DAT_142e39158;   // GUID_WICPixelFormat128bppRGBFloat
extern const GUID DAT_142e39138;   // GUID_WICPixelFormat128bppRGBAFloat
extern const GUID DAT_142e39408;   // IID_IWICPixelFormatInfo

template <class T>
class ComPtr
{
public:
    ComPtr() : ptr_(0) {}
    ~ComPtr()
    {
        if (ptr_)
        {
            ptr_->Release();
            ptr_ = 0;
        }
    }
    T* Get() const { return ptr_; }
    T** GetAddressOf() { return &ptr_; }
    T* operator->() const { return ptr_; }

    template <class U>
    long As(U** p) const
    {
        return ptr_->QueryInterface(DAT_142e39408, reinterpret_cast<void**>(p));
    }

private:
    T* ptr_;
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

}

enum
{
    TEX_FILTER_POINT = 0x100000,
    TEX_FILTER_LINEAR = 0x200000,
    TEX_FILTER_CUBIC = 0x300000,
    TEX_FILTER_MASK = 0xF00000
};

inline int GetWICInterp(unsigned long flags)
{
    switch (flags & TEX_FILTER_MASK)
    {
    case TEX_FILTER_POINT:
        return 0;

    case TEX_FILTER_LINEAR:
        return 1;

    case TEX_FILTER_CUBIC:
        return 2;

    default:
        return 3;
    }
}

long FUN_141d52020(IWICImagingFactory* pWIC, IWICBitmap* src, unsigned long filter, const GUID& desiredPixelFormat, IWICBitmap** dest);   // _EnsureWicBitmapPixelFormat

namespace DirectX
{

long _ResizeSeparateColorAndAlpha(IWICImagingFactory* pWIC, IWICBitmap* original, size_t newWidth, size_t newHeight, unsigned long filter, const Image* img)
{
    if (!pWIC || !original || !img)
        return static_cast<long>(0x80004003);

    const int interpolationMode = GetWICInterp(filter);

    GUID desiredPixelFormat = DAT_142e38f28;
    long hr = original->GetPixelFormat(&desiredPixelFormat);

    size_t colorBytesInPixel = 0;
    size_t colorBytesPerPixel = 0;
    size_t colorWithAlphaBytesPerPixel = 0;
    GUID colorPixelFormat = DAT_142e38f28;
    GUID colorWithAlphaPixelFormat = DAT_142e38f28;

    if (hr >= 0)
    {
        ComPtr<IWICComponentInfo> componentInfo;
        hr = pWIC->CreateComponentInfo(desiredPixelFormat, componentInfo.GetAddressOf());

        ComPtr<IWICPixelFormatInfo> pixelFormatInfo;
        if (hr >= 0)
        {
            hr = componentInfo.As(pixelFormatInfo.GetAddressOf());
        }

        unsigned int bitsPerPixel = 0;
        if (hr >= 0)
        {
            hr = pixelFormatInfo->GetBitsPerPixel(&bitsPerPixel);
        }

        if (hr >= 0)
        {
            if (bitsPerPixel <= 32)
            {
                colorBytesInPixel = colorBytesPerPixel = 3;
                colorPixelFormat = DAT_142e39008;

                colorWithAlphaBytesPerPixel = 4;
                colorWithAlphaPixelFormat = DAT_142e39038;
            }
            else
            {
                {
                    colorBytesInPixel = 12;
                    colorBytesPerPixel = 16;
                    colorPixelFormat = DAT_142e39158;
                }

                colorWithAlphaBytesPerPixel = 16;
                colorWithAlphaPixelFormat = DAT_142e39138;
            }
        }
    }

    ComPtr<IWICBitmap> resizedColor;
    if (hr >= 0)
    {
        ComPtr<IWICBitmapScaler> colorScaler;
        hr = pWIC->CreateBitmapScaler(colorScaler.GetAddressOf());
        if (hr >= 0)
        {
            ComPtr<IWICBitmap> converted;
            hr = FUN_141d52020(pWIC, original, filter, colorPixelFormat, converted.GetAddressOf());
            if (hr >= 0)
            {
                hr = colorScaler->Initialize(converted.Get(), static_cast<unsigned int>(newWidth), static_cast<unsigned int>(newHeight), interpolationMode);
            }
        }

        if (hr >= 0)
        {
            ComPtr<IWICBitmap> resized;
            hr = pWIC->CreateBitmapFromSource(colorScaler.Get(), 1, resized.GetAddressOf());
            if (hr >= 0)
            {
                hr = FUN_141d52020(pWIC, resized.Get(), filter, colorPixelFormat, resizedColor.GetAddressOf());
            }
        }
    }

    ComPtr<IWICBitmap> resizedColorWithAlpha;
    if (hr >= 0)
    {
        ComPtr<IWICBitmapScaler> colorWithAlphaScaler;
        hr = pWIC->CreateBitmapScaler(colorWithAlphaScaler.GetAddressOf());
        if (hr >= 0)
        {
            ComPtr<IWICBitmap> converted;
            hr = FUN_141d52020(pWIC, original, filter, colorWithAlphaPixelFormat, converted.GetAddressOf());
            if (hr >= 0)
            {
                hr = colorWithAlphaScaler->Initialize(converted.Get(), static_cast<unsigned int>(newWidth), static_cast<unsigned int>(newHeight), interpolationMode);
            }
        }

        if (hr >= 0)
        {
            ComPtr<IWICBitmap> resized;
            hr = pWIC->CreateBitmapFromSource(colorWithAlphaScaler.Get(), 1, resized.GetAddressOf());
            if (hr >= 0)
            {
                hr = FUN_141d52020(pWIC, resized.Get(), filter, colorWithAlphaPixelFormat, resizedColorWithAlpha.GetAddressOf());
            }
        }
    }

    if (hr >= 0)
    {
        ComPtr<IWICBitmapLock> colorLock;
        ComPtr<IWICBitmapLock> colorWithAlphaLock;
        hr = resizedColor->Lock(0, 1, colorLock.GetAddressOf());
        if (hr >= 0)
        {
            hr = resizedColorWithAlpha->Lock(0, 2, colorWithAlphaLock.GetAddressOf());
        }

        if (hr >= 0)
        {
            uint8_t* colorWithAlphaData = 0;
            unsigned int colorWithAlphaSizeInBytes = 0;
            unsigned int colorWithAlphaStride = 0;

            hr = colorWithAlphaLock->GetDataPointer(&colorWithAlphaSizeInBytes, &colorWithAlphaData);
            if (hr >= 0)
            {
                if (!colorWithAlphaData)
                {
                    hr = static_cast<long>(0x80004003);
                }
                else
                {
                    hr = colorWithAlphaLock->GetStride(&colorWithAlphaStride);
                }
            }

            uint8_t* colorData = 0;
            unsigned int colorSizeInBytes = 0;
            unsigned int colorStride = 0;
            if (hr >= 0)
            {
                hr = colorLock->GetDataPointer(&colorSizeInBytes, &colorData);
                if (hr >= 0)
                {
                    if (!colorData)
                    {
                        hr = static_cast<long>(0x80004003);
                    }
                    else
                    {
                        hr = colorLock->GetStride(&colorStride);
                    }
                }
            }

            for (size_t j = 0; hr >= 0 && j < newHeight; j++)
            {
                for (size_t i = 0; hr >= 0 && i < newWidth; i++)
                {
                    size_t colorWithAlphaIndex = (j * colorWithAlphaStride) + (i * colorWithAlphaBytesPerPixel);
                    size_t colorIndex = (j * colorStride) + (i * colorBytesPerPixel);

                    if (((colorWithAlphaIndex + colorBytesInPixel) > colorWithAlphaSizeInBytes)
                        || ((colorIndex + colorBytesPerPixel) > colorSizeInBytes))
                    {
                        hr = static_cast<long>(0x80070057);
                    }
                    else
                    {
                        memcpy_s(colorWithAlphaData + colorWithAlphaIndex, colorWithAlphaBytesPerPixel, colorData + colorIndex, colorBytesInPixel);
                    }
                }
            }
        }
    }

    if (hr >= 0)
    {
        ComPtr<IWICBitmap> wicBitmap;
        hr = FUN_141d52020(pWIC, resizedColorWithAlpha.Get(), filter, desiredPixelFormat, wicBitmap.GetAddressOf());
        if (hr >= 0)
        {
            hr = wicBitmap->CopyPixels(0, static_cast<unsigned int>(img->rowPitch), static_cast<unsigned int>(img->slicePitch), img->pixels);
        }
    }

    return hr;
}

}
}   // namespace f4m_141d52180

// @f4 0x141d527b0
namespace f4m_141d527b0 {
// src: PC_PDB_2019 0x141d527b0
// src: DirectXTex (MIT, Microsoft) DirectXTexMipmaps.cpp, 2012 release: _GenerateMipMapsUsingWIC

namespace DirectX {

struct TexMetadata {
  size_t width;
  size_t height;
  size_t depth;
  size_t arraySize;
  size_t mipLevels;
  uint32_t miscFlags;
  DXGI_FORMAT format;
  int dimension;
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
  HRESULT Initialize2D(DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels);
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;
  uint8_t* GetPixels() const { return _memory; }

private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

template <class T>
class ScopedObject {
public:
  explicit ScopedObject(T* p = 0) : _pointer(p) {}
  ~ScopedObject() {
    if (_pointer) {
      _pointer->Release();
      _pointer = nullptr;
    }
  }
  T* operator->() { return _pointer; }
  T** operator&() { return &_pointer; }
  T* Get() const { return _pointer; }

private:
  ScopedObject(const ScopedObject&);
  ScopedObject& operator=(const ScopedObject&);
  T* _pointer;
};

enum TEX_FILTER_FLAGS { TEX_FILTER_SEPARATE_ALPHA = 0x100 };

extern const GUID DAT_142e3b340;
IWICImagingFactory* _GetWIC();
bool _DXGIToWIC(DXGI_FORMAT format, GUID& guid);
inline WICBitmapDitherType _GetWICDither(DWORD flags) {
  switch (flags & 0xF0000) {
  case 0x10000:
    return WICBitmapDitherTypeOrdered4x4;
  case 0x20000:
    return WICBitmapDitherTypeErrorDiffusion;
  default:
    return WICBitmapDitherTypeNone;
  }
}

inline WICBitmapInterpolationMode _GetWICInterp(DWORD flags) {
  switch (flags & 0xF00000) {
  case 0x100000:
    return WICBitmapInterpolationModeNearestNeighbor;
  case 0x200000:
    return WICBitmapInterpolationModeLinear;
  case 0x300000:
    return WICBitmapInterpolationModeCubic;
  case 0x400000:
  default:
    return WICBitmapInterpolationModeFant;
  }
}
HRESULT _ResizeSeparateColorAndAlpha(IWICImagingFactory* pWIC, IWICBitmap* original, size_t newWidth, size_t newHeight, DWORD filter, const Image* img);

HRESULT _GenerateMipMapsUsingWIC( const Image& baseImage, DWORD filter, size_t levels,
                                         const WICPixelFormatGUID& pfGUID, const ScratchImage& mipChain, size_t item )
{

    if ( !baseImage.pixels || !mipChain.GetPixels() )
        return E_POINTER;

    IWICImagingFactory* pWIC = _GetWIC();
    if ( !pWIC )
        return E_NOINTERFACE;

    size_t width = baseImage.width;
    size_t height = baseImage.height;

    ScopedObject<IWICBitmap> source;
    HRESULT hr = pWIC->CreateBitmapFromMemory( static_cast<UINT>( width ), static_cast<UINT>( height ), pfGUID,
                                               static_cast<UINT>( baseImage.rowPitch ), static_cast<UINT>( baseImage.slicePitch ),
                                               baseImage.pixels, &source );
    if ( FAILED(hr) )
        return hr;

    // Copy base image to top miplevel
    const Image *img0 = mipChain.GetImage( 0, item, 0 );
    if ( !img0 )
        return E_POINTER;

    uint8_t* pDest = img0->pixels;
    if ( !pDest )
        return E_POINTER;

    const uint8_t *pSrc = baseImage.pixels;
    for( size_t h=0; h < height; ++h )
    {
        size_t msize = std::min<size_t>( img0->rowPitch, baseImage.rowPitch );
        memcpy_s( pDest, img0->rowPitch, pSrc, msize );  
        pSrc += baseImage.rowPitch;
        pDest += img0->rowPitch;
    }

    ScopedObject<IWICComponentInfo> componentInfo;
    hr = pWIC->CreateComponentInfo( pfGUID, &componentInfo );
    if ( FAILED(hr) )
        return hr;

    ScopedObject<IWICPixelFormatInfo2> pixelFormatInfo;
    hr = componentInfo->QueryInterface( DAT_142e3b340, (void**)&pixelFormatInfo );
    if ( FAILED(hr) )
        return hr;

    BOOL supportsTransparency = FALSE;
    hr = pixelFormatInfo->SupportsTransparency( &supportsTransparency );
    if ( FAILED(hr) )
        return hr;

    // Resize base image to each target mip level
    for( size_t level = 1; level < levels; ++level )
    {
        const Image *img = mipChain.GetImage( level, item, 0 );
        if ( !img )
            return E_POINTER;

        if ( height > 1 )
            height >>= 1;

        if ( width > 1 )
            width >>= 1;

        if ( (filter & TEX_FILTER_SEPARATE_ALPHA) && supportsTransparency )
        {
            hr = _ResizeSeparateColorAndAlpha( pWIC, source.Get(), width, height, filter, img );
            if ( FAILED(hr) )
                return hr;
        }
        else
        {
            ScopedObject<IWICBitmapScaler> scaler;
            hr = pWIC->CreateBitmapScaler( &scaler );
            if ( FAILED(hr) )
                return hr;

            hr = scaler->Initialize( source.Get(), static_cast<UINT>( width ), static_cast<UINT>( height ), _GetWICInterp( filter ) );
            if ( FAILED(hr) )
                return hr;

            WICPixelFormatGUID pfScaler;
            hr = scaler->GetPixelFormat( &pfScaler );
            if ( FAILED(hr) )
                return hr;

            if ( memcmp( &pfScaler, &pfGUID, sizeof(WICPixelFormatGUID) ) == 0 )
            {
                hr = scaler->CopyPixels( 0, static_cast<UINT>( img->rowPitch ), static_cast<UINT>( img->slicePitch ), img->pixels );
                if ( FAILED(hr) )
                    return hr;
            }
            else
            {
                // The WIC bitmap scaler is free to return a different pixel format than the source image, so here we
                // convert it back
                ScopedObject<IWICFormatConverter> FC;
                hr = pWIC->CreateFormatConverter( &FC );
                if ( FAILED(hr) )
                    return hr;

                hr = FC->Initialize( scaler.Get(), pfGUID, _GetWICDither( filter ), 0, 0, WICBitmapPaletteTypeCustom );
                if ( FAILED(hr) )
                    return hr;

                hr = FC->CopyPixels( 0, static_cast<UINT>( img->rowPitch ), static_cast<UINT>( img->slicePitch ), img->pixels );  
                if ( FAILED(hr) )
                    return hr;
            }
        }
    }

    return S_OK;
}

}
}   // namespace f4m_141d527b0

// @f4 0x141d52d40
namespace f4m_141d52d40 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
namespace DirectX {
struct Image {
  size_t width, height;
  int format;
  size_t rowPitch, slicePitch;
  unsigned char *pixels;
};
struct ScratchImage {
  size_t _nimages, _size, width, height;
  char formatState[40];
  Image *_image;
  const Image *GetImage(size_t, size_t, size_t) const;
};
extern bool FUN_141d40d30(__m128 *, size_t, const void *, size_t, int);
extern bool FUN_141d42770(void *, size_t, int, const __m128 *, size_t);
struct ScanlineDeleter {
  void operator()(__m128 *ptr) const {
    if (ptr) {
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
      FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), ptr,
                    true);
    }
  }
};
// src: PC_PDB_2019 0x141d52d40
long _Generate3DMipsPointFilter(size_t depth, size_t levels,
                                const ScratchImage &mipChain) {
  if (!depth || !mipChain._image)
    return 0x80070057L;
  size_t width = mipChain.width, height = mipChain.height;
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  std::unique_ptr<__m128, ScanlineDeleter> scanline(static_cast<__m128 *>(
      FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                    width * 2 * sizeof(__m128), 16, true)));
  if (!scanline)
    return 0x8007000eL;
  __m128 *target = scanline.get();
  __m128 *source = target + width;
  for (size_t level = 1; level < levels; ++level) {
    if (depth > 1) {
      for (size_t slice = 0; slice < depth; slice += 2) {
        const Image *src = mipChain.GetImage(level - 1, 0, slice);
        const Image *dst = mipChain.GetImage(level, 0, slice / 2);
        if (!src || !dst)
          return 0x80004003L;
        const unsigned char *in = src->pixels;
        unsigned char *out = dst->pixels;
        size_t pitch = src->rowPitch;
        size_t nheight = height >> 1;
        for (size_t y = 0; y < nheight; ++y) {
          if (!FUN_141d40d30(source, width, in, pitch, src->format))
            return 0x80004005L;
          in += pitch * 2;
          size_t nwidth = width >> 1;
          for (size_t x = 0; x < nwidth; ++x)
            target[x] = source[x * 2];
          if (!FUN_141d42770(out, dst->rowPitch, dst->format, target, nwidth))
            return 0x80004005L;
          out += dst->rowPitch;
        }
      }
    } else {
      const Image *src = mipChain.GetImage(level - 1, 0, 0);
      const Image *dst = mipChain.GetImage(level, 0, 0);
      if (!src || !dst)
        return 0x80004003L;
      const unsigned char *in = src->pixels;
      unsigned char *out = dst->pixels;
      size_t pitch = src->rowPitch;
      size_t nheight = height >> 1;
      for (size_t y = 0; y < nheight; ++y) {
        if (!FUN_141d40d30(source, width, in, pitch, src->format))
          return 0x80004005L;
        in += pitch * 2;
        size_t nwidth = width >> 1;
        for (size_t x = 0; x < nwidth; ++x)
          target[x] = source[x * 2];
        if (!FUN_141d42770(out, dst->rowPitch, dst->format, target, nwidth))
          return 0x80004005L;
        out += dst->rowPitch;
      }
    }
    if (height > 1)
      height /= 2;
    if (width > 1)
      width /= 2;
    if (depth > 1)
      depth /= 2;
  }
  return 0;
}
} // namespace DirectX
}   // namespace f4m_141d52d40
