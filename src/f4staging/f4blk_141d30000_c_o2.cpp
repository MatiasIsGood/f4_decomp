// src/f4staging/f4blk_141d30000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <wincodec.h>
#include <dxgiformat.h>

// @f4 0x141d3c140
namespace f4m_141d3c140 {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _DecodeTGAHeader
// in DirectXTexTGA.cpp: checks a TGA header and fills in the texture metadata.

typedef long HRESULT;

struct TexMetadata
{
    size_t   width;
    size_t   height;
    size_t   depth;
    size_t   arraySize;
    size_t   mipLevels;
    uint32_t miscFlags;
    int32_t  format;
    int32_t  dimension;
};

// TGA_HEADER is an 18-byte packed record; its 16-bit fields are read through ReadWord.
struct TGA_HEADER
{
    uint8_t bIDLength;       // 0
    uint8_t bColorMapType;   // 1
    uint8_t bImageType;      // 2
    uint8_t wColorMapFirst[2];  // 3
    uint8_t wColorMapLength[2]; // 5
    uint8_t bColorMapSize;   // 7
    uint8_t wXOrigin[2];     // 8
    uint8_t wYOrigin[2];     // 10
    uint8_t wWidth[2];       // 12
    uint8_t wHeight[2];      // 14
    uint8_t bBitsPerPixel;   // 16
    uint8_t bDescriptor;     // 17
};

static inline uint16_t ReadWord(const uint8_t* field)
{
    return *reinterpret_cast<const uint16_t*>(field);
}

enum TGAImageType
{
    TGA_NO_IMAGE            = 0,
    TGA_COLOR_MAPPED        = 1,
    TGA_TRUECOLOR           = 2,
    TGA_BLACK_AND_WHITE     = 3,
    TGA_COLOR_MAPPED_RLE    = 9,
    TGA_TRUECOLOR_RLE       = 10,
    TGA_BLACK_AND_WHITE_RLE = 11,
};

enum TGADescriptorFlags
{
    TGA_FLAGS_INVERTX           = 0x10,
    TGA_FLAGS_INVERTY           = 0x20,
    TGA_FLAGS_INTERLEAVED_2WAY  = 0x40,
    TGA_FLAGS_INTERLEAVED_4WAY  = 0x80,
};

enum CONVERSION_FLAGS
{
    CONV_FLAGS_EXPAND  = 0x1,
    CONV_FLAGS_INVERTX = 0x2,
    CONV_FLAGS_INVERTY = 0x4,
    CONV_FLAGS_RLE     = 0x8,
};

HRESULT FUN_141d3c140(const void* pSource, size_t size, TexMetadata& metadata, size_t& offset, uint32_t* convFlags)
{
    if (!pSource)
        return 0x80070057; // E_INVALIDARG

    memset(&metadata, 0, sizeof(TexMetadata));

    if (size < sizeof(TGA_HEADER))
    {
        return 0x8007000d; // HRESULT_FROM_WIN32(ERROR_INVALID_DATA)
    }

    const TGA_HEADER* pHeader = reinterpret_cast<const TGA_HEADER*>(pSource);

    if (pHeader->bColorMapType != 0
        || ReadWord(pHeader->wColorMapLength) != 0)
    {
        return 0x80070032; // HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED)
    }

    if (pHeader->bDescriptor & (TGA_FLAGS_INTERLEAVED_2WAY | TGA_FLAGS_INTERLEAVED_4WAY))
    {
        return 0x80070032;
    }

    if (!ReadWord(pHeader->wWidth) || !ReadWord(pHeader->wHeight))
    {
        return 0x8007000d;
    }

    switch (pHeader->bImageType)
    {
    case TGA_TRUECOLOR:
    case TGA_TRUECOLOR_RLE:
        switch (pHeader->bBitsPerPixel)
        {
        case 16:
            metadata.format = 86; // DXGI_FORMAT_B5G5R5A1_UNORM
            break;

        case 24:
            metadata.format = 28; // DXGI_FORMAT_R8G8B8A8_UNORM
            if (convFlags)
                *convFlags |= CONV_FLAGS_EXPAND;
            break;

        case 32:
            metadata.format = 28; // DXGI_FORMAT_R8G8B8A8_UNORM
            break;
        }

        if (convFlags && (pHeader->bImageType == TGA_TRUECOLOR_RLE))
        {
            *convFlags |= CONV_FLAGS_RLE;
        }
        break;

    case TGA_BLACK_AND_WHITE:
    case TGA_BLACK_AND_WHITE_RLE:
        switch (pHeader->bBitsPerPixel)
        {
        case 8:
            metadata.format = 61; // DXGI_FORMAT_R8_UNORM
            break;

        default:
            return 0x80070032;
        }

        if (convFlags && (pHeader->bImageType == TGA_BLACK_AND_WHITE_RLE))
        {
            *convFlags |= CONV_FLAGS_RLE;
        }
        break;

    case TGA_NO_IMAGE:
    case TGA_COLOR_MAPPED:
    case TGA_COLOR_MAPPED_RLE:
        return 0x80070032;

    default:
        return 0x8007000d;
    }

    metadata.width = ReadWord(pHeader->wWidth);
    metadata.height = ReadWord(pHeader->wHeight);
    metadata.depth = metadata.arraySize = metadata.mipLevels = 1;
    metadata.dimension = 3; // TEX_DIMENSION_TEXTURE2D

    if (convFlags)
    {
        if (pHeader->bDescriptor & TGA_FLAGS_INVERTX)
            *convFlags |= CONV_FLAGS_INVERTX;

        if (pHeader->bDescriptor & TGA_FLAGS_INVERTY)
            *convFlags |= CONV_FLAGS_INVERTY;
    }

    offset = sizeof(TGA_HEADER);

    if (pHeader->bIDLength != 0)
    {
        offset += pHeader->bIDLength;
    }

    return 0;
}
}   // namespace f4m_141d3c140

// @f4 0x141d3c2d0
namespace f4m_141d3c2d0 {
// Clears each element of a typed array in place, using the element-type
// descriptor to choose the fill pattern.  src: reasoned name (in-place reset).
struct TypedArrayStorage {
    void* unk00;
    uint64_t count;
    uint32_t elementType;
    uint32_t unk14;
    uint64_t elementSize;
    void* unk20;
    void* elements;
};

extern "C" void FUN_141d404c0(void* dest, uint64_t byteCount, void* src,
                              uint64_t srcByteCount, uint32_t elementType,
                              uint32_t fill);

extern "C" int32_t ResetTypedArrayElements(TypedArrayStorage* array)
{
    void* element = array->elements;
    if (!element)
        return (int32_t)0x80004003;

    for (uint64_t i = 0; i < array->count; ++i) {
        FUN_141d404c0(element, array->elementSize, element,
                      array->elementSize, array->elementType, 1);
        element = (uint8_t*)element + array->elementSize;
    }
    return 0;
}
}   // namespace f4m_141d3c2d0

// @f4 0x141d3c360
namespace f4m_141d3c360 {
// src: PC_PDB_2019 0x141d3c360 DirectX::_UncompressPixels (BSGraphics/Win32/DirectXTex/DirectXTexTGA.cpp), body from open-source DirectXTex (2012-13)

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

namespace DirectX {
struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

void ComputePitch(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, unsigned long flags);
}

long FUN_141d3c2d0(const DirectX::Image* image);  // src: reasoned (_SetAlphaChannelToOpaque, ICF-folded)

long FUN_141d3c360(const void* pSource, size_t size, const DirectX::Image* image, unsigned long convFlags)
{
  if (!image || !image->pixels)
    return (long)0x80004003;

  size_t rowPitch;
  if (convFlags & 1) {
    rowPitch = image->width * 3;
  } else {
    size_t slicePitch;
    DirectX::ComputePitch(image->format, image->width, image->height, rowPitch, slicePitch, 0);
  }

  const uint8_t* sPtr = (const uint8_t*)pSource;
  const uint8_t* endPtr = sPtr + size;

  switch (image->format) {
  case 61:  // DXGI_FORMAT_R8_UNORM
    for (size_t y = 0; y < image->height; ++y) {
      size_t offset = ((convFlags & 2) ? (image->width - 1) : 0);
      uint8_t* dPtr = image->pixels + (image->rowPitch * ((convFlags & 4) ? y : (image->height - y - 1))) + offset;
      for (size_t x = 0; x < image->width;) {
        if (sPtr >= endPtr)
          return (long)0x80004005;
        if (*sPtr & 0x80) {
          size_t j = (*sPtr & 0x7F) + 1;
          if (++sPtr >= endPtr)
            return (long)0x80004005;
          for (; j > 0; --j, ++x) {
            if (x >= image->width)
              return (long)0x80004005;
            *dPtr = *sPtr;
            if (convFlags & 2)
              --dPtr;
            else
              ++dPtr;
          }
          ++sPtr;
        } else {
          size_t j = (*sPtr & 0x7F) + 1;
          ++sPtr;
          if (sPtr + j > endPtr)
            return (long)0x80004005;
          for (; j > 0; --j, ++x) {
            if (x >= image->width)
              return (long)0x80004005;
            *dPtr = *(sPtr++);
            if (convFlags & 2)
              --dPtr;
            else
              ++dPtr;
          }
        }
      }
    }
    break;

  case 86: {  // DXGI_FORMAT_B5G5R5A1_UNORM
    bool nonzeroa = false;
    for (size_t y = 0; y < image->height; ++y) {
      size_t offset = ((convFlags & 2) ? (image->width - 1) : 0);
      uint16_t* dPtr = (uint16_t*)(image->pixels + (image->rowPitch * ((convFlags & 4) ? y : (image->height - y - 1)))) + offset;
      for (size_t x = 0; x < image->width;) {
        if (sPtr >= endPtr)
          return (long)0x80004005;
        if (*sPtr & 0x80) {
          size_t j = (*sPtr & 0x7F) + 1;
          ++sPtr;
          if (sPtr + 1 >= endPtr)
            return (long)0x80004005;
          uint16_t t = *sPtr | (*(sPtr + 1) << 8);
          if (t & 0x8000)
            nonzeroa = true;
          sPtr += 2;
          for (; j > 0; --j, ++x) {
            if (x >= image->width)
              return (long)0x80004005;
            *dPtr = t;
            if (convFlags & 2)
              --dPtr;
            else
              ++dPtr;
          }
        } else {
          size_t j = (*sPtr & 0x7F) + 1;
          ++sPtr;
          if (sPtr + (j * 2) > endPtr)
            return (long)0x80004005;
          for (; j > 0; --j, ++x) {
            if (x >= image->width)
              return (long)0x80004005;
            uint16_t t = *sPtr | (*(sPtr + 1) << 8);
            if (t & 0x8000)
              nonzeroa = true;
            sPtr += 2;
            *dPtr = t;
            if (convFlags & 2)
              --dPtr;
            else
              ++dPtr;
          }
        }
      }
    }
    if (!nonzeroa) {
      long hr = FUN_141d3c2d0(image);
      if (hr < 0)
        return hr;
    }
  } break;

  case 28: {  // DXGI_FORMAT_R8G8B8A8_UNORM
    bool nonzeroa = false;
    for (size_t y = 0; y < image->height; ++y) {
      size_t offset = ((convFlags & 2) ? (image->width - 1) : 0);
      uint32_t* dPtr = (uint32_t*)(image->pixels + (image->rowPitch * ((convFlags & 4) ? y : (image->height - y - 1)))) + offset;
      for (size_t x = 0; x < image->width;) {
        if (sPtr >= endPtr)
          return (long)0x80004005;
        if (*sPtr & 0x80) {
          size_t j = (*sPtr & 0x7F) + 1;
          ++sPtr;
          unsigned long t;
          if (convFlags & 1) {
            if (sPtr + 2 >= endPtr)
              return (long)0x80004005;
            t = (*sPtr << 16) | (*(sPtr + 1) << 8) | (*(sPtr + 2)) | 0xFF000000;
            sPtr += 3;
            nonzeroa = true;
          } else {
            if (sPtr + 3 >= endPtr)
              return (long)0x80004005;
            t = (*sPtr << 16) | (*(sPtr + 1) << 8) | (*(sPtr + 2)) | (*(sPtr + 3) << 24);
            if (*(sPtr + 3) > 0)
              nonzeroa = true;
            sPtr += 4;
          }
          for (; j > 0; --j, ++x) {
            if (x >= image->width)
              return (long)0x80004005;
            *dPtr = t;
            if (convFlags & 2)
              --dPtr;
            else
              ++dPtr;
          }
        } else {
          size_t j = (*sPtr & 0x7F) + 1;
          ++sPtr;
          if (convFlags & 1) {
            if (sPtr + (j * 3) > endPtr)
              return (long)0x80004005;
          } else {
            if (sPtr + (j * 4) > endPtr)
              return (long)0x80004005;
          }
          for (; j > 0; --j, ++x) {
            if (x >= image->width)
              return (long)0x80004005;
            if (convFlags & 1) {
              if (sPtr + 2 >= endPtr)
                return (long)0x80004005;
              *dPtr = (*sPtr << 16) | (*(sPtr + 1) << 8) | (*(sPtr + 2)) | 0xFF000000;
              sPtr += 3;
              nonzeroa = true;
            } else {
              if (sPtr + 3 >= endPtr)
                return (long)0x80004005;
              *dPtr = (*sPtr << 16) | (*(sPtr + 1) << 8) | (*(sPtr + 2)) | (*(sPtr + 3) << 24);
              if (*(sPtr + 3) > 0)
                nonzeroa = true;
              sPtr += 4;
            }
            if (convFlags & 2)
              --dPtr;
            else
              ++dPtr;
          }
        }
      }
    }
    if (!nonzeroa) {
      long hr = FUN_141d3c2d0(image);
      if (hr < 0)
        return hr;
    }
  } break;

  default:
    return (long)0x80004005;
  }

  return 0;
}
}   // namespace f4m_141d3c360

// @f4 0x141d3c910
namespace f4m_141d3c910 {
// src: PC_PDB_2019 0x141d3c910 DirectX::_CopyPixels (BSGraphics/Win32/DirectXTex/DirectXTexTGA.cpp), body from open-source DirectXTex (2012-13)

enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0 };

namespace DirectX {
struct Image {
  size_t width;
  size_t height;
  DXGI_FORMAT format;
  size_t rowPitch;
  size_t slicePitch;
  uint8_t* pixels;
};

void ComputePitch(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, unsigned long flags);
}

long FUN_141d3c2d0(const DirectX::Image* image);  // src: reasoned (_SetAlphaChannelToOpaque, ICF-folded)

long FUN_141d3c910(const void* pSource, size_t size, const DirectX::Image* image, unsigned long convFlags)
{
  if (!image || !image->pixels)
    return (long)0x80004003;

  size_t rowPitch;
  if (convFlags & 1) {
    rowPitch = image->width * 3;
  } else {
    size_t slicePitch;
    DirectX::ComputePitch(image->format, image->width, image->height, rowPitch, slicePitch, 0);
  }

  const uint8_t* sPtr = (const uint8_t*)pSource;
  const uint8_t* endPtr = sPtr + size;

  switch (image->format) {
  case 61:  // DXGI_FORMAT_R8_UNORM
    for (size_t y = 0; y < image->height; ++y) {
      size_t offset = ((convFlags & 2) ? (image->width - 1) : 0);
      uint8_t* dPtr = image->pixels + (image->rowPitch * ((convFlags & 4) ? y : (image->height - y - 1))) + offset;
      for (size_t x = 0; x < image->width; ++x) {
        if (sPtr >= endPtr)
          return (long)0x80004005;
        *dPtr = *(sPtr++);
        if (convFlags & 2)
          --dPtr;
        else
          ++dPtr;
      }
    }
    break;

  case 86: {  // DXGI_FORMAT_B5G5R5A1_UNORM
    bool nonzeroa = false;
    for (size_t y = 0; y < image->height; ++y) {
      size_t offset = ((convFlags & 2) ? (image->width - 1) : 0);
      uint16_t* dPtr = (uint16_t*)(image->pixels + (image->rowPitch * ((convFlags & 4) ? y : (image->height - y - 1)))) + offset;
      for (size_t x = 0; x < image->width; ++x) {
        if (sPtr + 1 >= endPtr)
          return (long)0x80004005;
        uint16_t t = *sPtr | (*(sPtr + 1) << 8);
        sPtr += 2;
        *dPtr = t;
        if (t & 0x8000)
          nonzeroa = true;
        if (convFlags & 2)
          --dPtr;
        else
          ++dPtr;
      }
    }
    if (!nonzeroa) {
      long hr = FUN_141d3c2d0(image);
      if (hr < 0)
        return hr;
    }
  } break;

  case 28: {  // DXGI_FORMAT_R8G8B8A8_UNORM
    bool nonzeroa = false;
    for (size_t y = 0; y < image->height; ++y) {
      size_t offset = ((convFlags & 2) ? (image->width - 1) : 0);
      uint32_t* dPtr = (uint32_t*)(image->pixels + (image->rowPitch * ((convFlags & 4) ? y : (image->height - y - 1)))) + offset;
      for (size_t x = 0; x < image->width; ++x) {
        if (convFlags & 1) {
          if (sPtr + 2 >= endPtr)
            return (long)0x80004005;
          *dPtr = (*sPtr << 16) | (*(sPtr + 1) << 8) | (*(sPtr + 2)) | 0xFF000000;
          sPtr += 3;
          nonzeroa = true;
        } else {
          if (sPtr + 3 >= endPtr)
            return (long)0x80004005;
          *dPtr = (*sPtr << 16) | (*(sPtr + 1) << 8) | (*(sPtr + 2)) | (*(sPtr + 3) << 24);
          if (*(sPtr + 3) > 0)
            nonzeroa = true;
          sPtr += 4;
        }
        if (convFlags & 2)
          --dPtr;
        else
          ++dPtr;
      }
    }
    if (!nonzeroa) {
      long hr = FUN_141d3c2d0(image);
      if (hr < 0)
        return hr;
    }
  } break;

  default:
    return (long)0x80004005;
  }

  return 0;
}
}   // namespace f4m_141d3c910

// @f4 0x141d3cc70
namespace f4m_141d3cc70 {
// src: PC_PDB_2019 0x141d3cc70
// src: DirectXTex jan2013 DirectXTexTGA.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    DXGI_FORMAT_R8_UNORM = 61,
    DXGI_FORMAT_A8_UNORM = 65,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_B8G8R8X8_UNORM = 88,
    DXGI_FORMAT_B8G8R8A8_UNORM_SRGB = 91,
    DXGI_FORMAT_B8G8R8X8_UNORM_SRGB = 93
};

struct Image
{
    size_t width;
    size_t height;
    DXGI_FORMAT format;
};

struct TGA_HEADER
{
    uint8_t bIDLength;
    uint8_t bColorMapType;
    uint8_t bImageType;
    uint8_t colorMapAndOrigin[9];
    uint16_t wWidth;
    uint16_t wHeight;
    uint8_t bBitsPerPixel;
    uint8_t bDescriptor;
};

enum
{
    TGA_TRUECOLOR = 2,
    TGA_BLACK_AND_WHITE = 3,
    TGA_FLAGS_INVERTY = 0x20,
    CONV_FLAGS_SWIZZLE = 0x10000,
    CONV_FLAGS_888 = 0x20000
};

namespace DirectX
{

int32_t _EncodeTGAHeader(const Image& image, TGA_HEADER& header, uint32_t& convFlags)
{
    memset(&header, 0, sizeof(TGA_HEADER));

    if ((image.width > 0xFFFF) || (image.height > 0xFFFF))
    {
        return static_cast<int32_t>(0x80070032);
    }

    header.wWidth = static_cast<uint16_t>(image.width);
    header.wHeight = static_cast<uint16_t>(image.height);

    switch (image.format)
    {
    case DXGI_FORMAT_R8G8B8A8_UNORM:
    case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
        header.bImageType = TGA_TRUECOLOR;
        header.bBitsPerPixel = 32;
        header.bDescriptor = TGA_FLAGS_INVERTY | 8;
        convFlags |= CONV_FLAGS_SWIZZLE;
        break;

    case DXGI_FORMAT_B8G8R8A8_UNORM:
    case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
        header.bImageType = TGA_TRUECOLOR;
        header.bBitsPerPixel = 32;
        header.bDescriptor = TGA_FLAGS_INVERTY | 8;
        break;

    case DXGI_FORMAT_B8G8R8X8_UNORM:
    case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
        header.bImageType = TGA_TRUECOLOR;
        header.bBitsPerPixel = 24;
        header.bDescriptor = TGA_FLAGS_INVERTY;
        convFlags |= CONV_FLAGS_888;
        break;

    case DXGI_FORMAT_R8_UNORM:
    case DXGI_FORMAT_A8_UNORM:
        header.bImageType = TGA_BLACK_AND_WHITE;
        header.bBitsPerPixel = 8;
        header.bDescriptor = TGA_FLAGS_INVERTY;
        break;

    case DXGI_FORMAT_B5G5R5A1_UNORM:
        header.bImageType = TGA_TRUECOLOR;
        header.bBitsPerPixel = 16;
        header.bDescriptor = TGA_FLAGS_INVERTY | 1;
        break;

    default:
        return static_cast<int32_t>(0x80070032);
    }

    return 0;
}

}
}   // namespace f4m_141d3cc70

// @f4 0x141d3cd90
namespace f4m_141d3cd90 {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _Copy24bppScanline
// in DirectXTexTGA.cpp: packs 32-bit BGRX pixels into a 24-bit scanline.

void FUN_141d3cd90(void* pDestination, size_t outSize, const void* pSource, size_t inSize)
{
    const uint32_t* __restrict sPtr = reinterpret_cast<const uint32_t*>(pSource);
    uint8_t* __restrict dPtr = reinterpret_cast<uint8_t*>(pDestination);

    const uint8_t* endPtr = dPtr + outSize;

    for (size_t count = 0; count < inSize; count += 4)
    {
        uint32_t t = *(sPtr++);

        if (dPtr + 2 > endPtr)
            return;

        *(dPtr++) = uint8_t(t & 0xFF);             // Blue
        *(dPtr++) = uint8_t((t & 0xFF00) >> 8);    // Green
        *(dPtr++) = uint8_t((t & 0xFF0000) >> 16); // Red
    }
}
}   // namespace f4m_141d3cd90

// @f4 0x141d3ce00
namespace f4m_141d3ce00 {
void FUN_141d383d0();

void FUN_141d3ce00(void)
{
    FUN_141d383d0();
    return;
}
}   // namespace f4m_141d3ce00

// @f4 0x141d3ce10
namespace f4m_141d3ce10 {
// DirectXTex (DirectXTexWIC.cpp and scoped.h of its 2013-2014 releases): the parts this function uses.
template<class T> class ScopedObject
{
public:
    explicit ScopedObject() : _pointer(nullptr) {}
    explicit ScopedObject(T* p) : _pointer(p) {}
    ~ScopedObject()
    {
        if (_pointer)
        {
            _pointer->Release();
            _pointer = nullptr;
        }
    }

    bool IsNull() const { return (!_pointer); }

    T& operator*() { return *_pointer; }
    T* operator->() { return _pointer; }
    T** operator&() { return &_pointer; }

    void Reset(T* p = 0)
    {
        if (_pointer)
        {
            _pointer->Release();
        }
        _pointer = p;
    }

    T* Get() const { return _pointer; }

private:
    ScopedObject(const ScopedObject&);
    ScopedObject& operator=(const ScopedObject&);

    T* _pointer;
};

namespace DirectX
{
    struct TexMetadata
    {
        size_t width;
        size_t height;
        size_t depth;
        size_t arraySize;
        size_t mipLevels;
        uint32_t miscFlags;
        uint32_t miscFlags2;
        DXGI_FORMAT format;
        int dimension;
    };

    IWICImagingFactory* _GetWIC();

    // _DecodeMetadata, a static helper of DirectXTexWIC.cpp
    HRESULT FUN_141d3da80(DWORD flags, IWICBitmapDecoder* decoder, IWICBitmapFrameDecode* frame,
                          TexMetadata& metadata, DXGI_FORMAT* convertedFormat);

    //-------------------------------------------------------------------------------------
    // Obtain metadata from WIC-supported file in memory
    //-------------------------------------------------------------------------------------
    // src: PC_PDB_2019 0x141d3ce10
    HRESULT GetMetadataFromWICMemory(LPCVOID pSource, size_t size, DWORD flags, TexMetadata& metadata)
    {
        if (!pSource || size == 0)
            return E_INVALIDARG;

#ifdef _M_X64
        if (size > 0xFFFFFFFF)
            return HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE);
#endif

        IWICImagingFactory* pWIC = _GetWIC();
        if (!pWIC)
            return E_NOINTERFACE;

        // Create input stream for memory
        ScopedObject<IWICStream> stream;
        HRESULT hr = pWIC->CreateStream(&stream);
        if (FAILED(hr))
            return hr;

        hr = stream->InitializeFromMemory(reinterpret_cast<BYTE*>(const_cast<void*>(pSource)), static_cast<UINT>(size));
        if (FAILED(hr))
            return hr;

        // Initialize WIC
        ScopedObject<IWICBitmapDecoder> decoder;
        hr = pWIC->CreateDecoderFromStream(stream.Get(), 0, WICDecodeMetadataCacheOnDemand, &decoder);
        if (FAILED(hr))
            return hr;

        ScopedObject<IWICBitmapFrameDecode> frame;
        hr = decoder->GetFrame(0, &frame);
        if (FAILED(hr))
            return hr;

        // Get metadata
        hr = FUN_141d3da80(flags, decoder.Get(), frame.Get(), metadata, 0);
        if (FAILED(hr))
            return hr;

        return S_OK;
    }
}
}   // namespace f4m_141d3ce10

// @f4 0x141d3cfa0
namespace f4m_141d3cfa0 {
// src: PC_PDB_2019 0x141d3cfa0 (DirectX::GetMetadataFromWICFile, DirectXTex/DirectXTexWIC.cpp), the public
// DirectXTex routine: open the file with a WIC decoder, take its first frame and read the image metadata.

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

struct IWICBitmapFrameDecode : public IUnknown
{
};

// src: Windows SDK (IWICBitmapDecoder, up to GetFrame)
struct IWICBitmapDecoder : public IUnknown
{
    virtual long __stdcall QueryCapability() = 0;
    virtual long __stdcall Initialize() = 0;
    virtual long __stdcall GetContainerFormat() = 0;
    virtual long __stdcall GetDecoderInfo() = 0;
    virtual long __stdcall CopyPalette() = 0;
    virtual long __stdcall GetMetadataQueryReader() = 0;
    virtual long __stdcall GetPreview() = 0;
    virtual long __stdcall GetColorContexts() = 0;
    virtual long __stdcall GetThumbnail() = 0;
    virtual long __stdcall GetFrameCount() = 0;
    virtual long __stdcall GetFrame(unsigned int index, IWICBitmapFrameDecode** ppIBitmapFrame) = 0;
};

// src: Windows SDK (IWICImagingFactory, first method)
struct IWICImagingFactory : public IUnknown
{
    virtual long __stdcall CreateDecoderFromFilename(const wchar_t* wzFilename, const _GUID* pguidVendor,
        unsigned long dwDesiredAccess, int metadataOptions, IWICBitmapDecoder** ppIDecoder) = 0;
};

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

namespace DirectX
{
    enum TEX_DIMENSION
    {
        TEX_DIMENSION_TEXTURE1D = 2,
        TEX_DIMENSION_TEXTURE2D = 3,
        TEX_DIMENSION_TEXTURE3D = 4
    };

    struct TexMetadata
    {
        size_t width;
        size_t height;
        size_t depth;
        size_t arraySize;
        size_t mipLevels;
        unsigned int miscFlags;
        DXGI_FORMAT format;
        TEX_DIMENSION dimension;
    };

    // src: DirectXTex (ScopedObject: releases the COM object it holds)
    template <class T>
    class ScopedObject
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

        T* Get() const { return _pointer; }
        T** operator&() { return &_pointer; }
        T* operator->() { return _pointer; }

    private:
        T* _pointer;
    };

    IWICImagingFactory* _GetWIC();

    long GetMetadataFromWICFile(const wchar_t* szFile, unsigned long flags, TexMetadata& metadata);
}

// DirectX::_DecodeMetadata (file-local in DirectXTexWIC.cpp)
long FUN_141d3da80(unsigned long flags, IWICBitmapDecoder* decoder, IWICBitmapFrameDecode* frame,
    DirectX::TexMetadata& metadata, _GUID* pConvert);

namespace DirectX
{
    // src: PC_PDB_2019 0x141d3cfa0
    long GetMetadataFromWICFile(const wchar_t* szFile, unsigned long flags, TexMetadata& metadata)
    {
        if (!szFile)
            return 0x80070057;  // E_INVALIDARG

        IWICImagingFactory* pWIC = _GetWIC();
        if (!pWIC)
            return 0x80004002;  // E_NOINTERFACE

        // Initialize WIC
        ScopedObject<IWICBitmapDecoder> decoder;
        long hr = pWIC->CreateDecoderFromFilename(szFile, 0, 0x80000000 /* GENERIC_READ */, 0 /* WICDecodeMetadataCacheOnDemand */, &decoder);
        if (hr < 0)
            return hr;

        ScopedObject<IWICBitmapFrameDecode> frame;
        hr = decoder->GetFrame(0, &frame);
        if (hr < 0)
            return hr;

        // Get metadata
        hr = FUN_141d3da80(flags, decoder.Get(), frame.Get(), metadata, 0);
        if (hr < 0)
            return hr;

        return 0;
    }
}
}   // namespace f4m_141d3cfa0
