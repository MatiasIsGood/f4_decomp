// src/f4staging/f4blk_141d40000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <windows.h>
#include <dxgiformat.h>
#include <algorithm>

// @f4 0x141d40140
namespace f4m_141d40140 {
typedef unsigned long long size_t_;
struct _GUID {
  unsigned Data1;
  unsigned short Data2, Data3;
  unsigned char Data4[8];
};
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN };

namespace DirectX {
struct TexMetadata {
  size_t_ width;
  size_t_ height;
  size_t_ depth;
  size_t_ arraySize;
  size_t_ mipLevels;
  unsigned miscFlags;
  DXGI_FORMAT format;
  int dimension;
};
struct Image {
  size_t_ width;
  size_t_ height;
  DXGI_FORMAT format;
  size_t_ rowPitch;
  size_t_ slicePitch;
  unsigned char *pixels;
};
class ScratchImage {
public:
  size_t_ m_nimages;
  size_t_ m_size;
  TexMetadata m_metadata;
  Image *m_image;
  unsigned char *m_memory;
};
}  // namespace DirectX

extern bool FUN_141d45980(int fmt);
extern long FUN_141d3ed90(void *self, const DirectX::TexMetadata &mdata);
extern void FUN_141d3f990(void *self);
extern bool FUN_141d38520(int format, _GUID &guid);
extern long FUN_141d44f20(const DirectX::Image &srcImage, const _GUID &pfGUID, const _GUID &targetGUID, unsigned filter, float threshold, const DirectX::Image &destImage);
extern long FUN_141d450e0(const DirectX::Image &srcImage, const _GUID &pfGUID, unsigned filter, float threshold, const DirectX::Image &destImage);
extern long FUN_141d453b0(const DirectX::Image &srcImage, const _GUID &targetGUID, unsigned filter, float threshold, const DirectX::Image &destImage);
extern long FUN_141d45680(const DirectX::Image &srcImage, unsigned filter, const DirectX::Image &destImage);

static inline bool IsCompressed(DXGI_FORMAT fmt) {
  switch (fmt) {
  case 70:
  case 71:
  case 72:
  case 73:
  case 74:
  case 75:
  case 76:
  case 77:
  case 78:
  case 79:
  case 80:
  case 81:
  case 82:
  case 83:
  case 84:
  case 94:
  case 95:
  case 96:
  case 97:
  case 98:
  case 99:
    return true;
  default:
    return false;
  }
}

// src: PC_PDB_2019 0x141d40140
namespace DirectX {
long Convert(const Image *srcImages, size_t_ nimages, const TexMetadata &metadata, DXGI_FORMAT format, unsigned long filter, float threshold, ScratchImage &result) {
  if (!srcImages || !nimages || metadata.format == format || (size_t_)format - 1 > 98)
    return 0x80070057;
  if (IsCompressed(metadata.format) || IsCompressed(format) ||
      FUN_141d45980(metadata.format) || FUN_141d45980(format))
    return 0x80070032;
  if (metadata.width > 0xFFFFFFFF || metadata.height > 0xFFFFFFFF)
    return 0x80070057;

  TexMetadata mdata2 = metadata;
  mdata2.format = format;
  long hr = FUN_141d3ed90(&result, mdata2);
  if (hr < 0)
    return hr;
  if (nimages != result.m_nimages) {
    FUN_141d3f990(&result);
    return 0x80004005;
  }
  const Image *dest = result.m_image;
  if (!dest) {
    FUN_141d3f990(&result);
    return 0x80004003;
  }

  _GUID pfGUID, targetGUID;
  bool wicpf = FUN_141d38520(metadata.format, pfGUID);
  bool wictargetpf = FUN_141d38520(format, targetGUID);
  for (size_t_ index = 0; index < nimages; ++index) {
    const Image *img = &srcImages[index];
    if (img->format != metadata.format) {
      FUN_141d3f990(&result);
      return 0x80004005;
    }
    if (img->width > 0xFFFFFFFF || img->height > 0xFFFFFFFF)
      return 0x80004005;
    const Image *dst = &dest[index];
    if (img->width != dst->width || img->height != dst->height) {
      FUN_141d3f990(&result);
      return 0x80004005;
    }
    if (wicpf) {
      if (wictargetpf)
        hr = FUN_141d44f20(*img, pfGUID, targetGUID, filter, threshold, *dst);
      else
        hr = FUN_141d450e0(*img, pfGUID, filter, threshold, *dst);
    } else {
      if (wictargetpf)
        hr = FUN_141d453b0(*img, targetGUID, filter, threshold, *dst);
      else
        hr = FUN_141d45680(*img, filter, *dst);
    }
    if (hr < 0) {
      FUN_141d3f990(&result);
      return hr;
    }
  }
  return 0;
}
}  // namespace DirectX
}   // namespace f4m_141d40140

// @f4 0x141d40460
#pragma push_macro("NDEBUG")
namespace f4m_141d40460 {
#define NDEBUG 1

namespace DirectX
{
    struct ConvertData
    {
        DXGI_FORMAT format;
        size_t datasize;
        DWORD flags;
    };

    extern "C" const ConvertData DAT_142e3a270[73];
    int __cdecl FUN_141d44ef0( void* context, const void* ptr1, const void* ptr2 );

    // src: PC_PDB_2019 0x141d40460
    DWORD _GetConvertFlags( DXGI_FORMAT format )
    {
        ConvertData key = { format, 0 };
        const ConvertData* in = (const ConvertData*) bsearch_s( &key, DAT_142e3a270, 73, sizeof(ConvertData), FUN_141d44ef0, 0 );
        return (in) ? in->flags : 0;
    }
}
}   // namespace f4m_141d40460
#pragma pop_macro("NDEBUG")

// @f4 0x141d404c0
namespace f4m_141d404c0 {
// src: PC_PDB_2019 0x141d404c0
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_R32G32B32A32_TYPELESS = 1,
    DXGI_FORMAT_R32G32B32A32_FLOAT = 2,
    DXGI_FORMAT_R32G32B32A32_UINT = 3,
    DXGI_FORMAT_R32G32B32A32_SINT = 4,
    DXGI_FORMAT_R16G16B16A16_TYPELESS = 9,
    DXGI_FORMAT_R16G16B16A16_FLOAT = 10,
    DXGI_FORMAT_R16G16B16A16_UNORM = 11,
    DXGI_FORMAT_R16G16B16A16_UINT = 12,
    DXGI_FORMAT_R16G16B16A16_SNORM = 13,
    DXGI_FORMAT_R16G16B16A16_SINT = 14,
    DXGI_FORMAT_R10G10B10A2_TYPELESS = 23,
    DXGI_FORMAT_R10G10B10A2_UNORM = 24,
    DXGI_FORMAT_R10G10B10A2_UINT = 25,
    DXGI_FORMAT_R8G8B8A8_TYPELESS = 27,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    DXGI_FORMAT_R8G8B8A8_UINT = 30,
    DXGI_FORMAT_R8G8B8A8_SNORM = 31,
    DXGI_FORMAT_R8G8B8A8_SINT = 32,
    DXGI_FORMAT_A8_UNORM = 65,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM = 89,
    DXGI_FORMAT_B8G8R8A8_TYPELESS = 90,
    DXGI_FORMAT_B8G8R8A8_UNORM_SRGB = 91
};

namespace DirectX
{

enum
{
    TEXP_SCANLINE_SETALPHA = 0x1
};

void _CopyScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, uint32_t flags)
{
    if ( flags & TEXP_SCANLINE_SETALPHA )
    {
        switch( format )
        {
        case DXGI_FORMAT_R32G32B32A32_TYPELESS:
        case DXGI_FORMAT_R32G32B32A32_FLOAT:
        case DXGI_FORMAT_R32G32B32A32_UINT:
        case DXGI_FORMAT_R32G32B32A32_SINT:
            {
                uint32_t alpha;
                if ( format == DXGI_FORMAT_R32G32B32A32_FLOAT )
                    alpha = 0x3f800000;
                else if ( format == DXGI_FORMAT_R32G32B32A32_SINT )
                    alpha = 0x7fffffff;
                else
                    alpha = 0xffffffff;
                if ( pDestination == pSource )
                {
                    uint32_t *dPtr = reinterpret_cast<uint32_t*>(pDestination);
                    for( size_t count = 0; count < outSize; count += 16 )
                    {
                        dPtr += 3;
                        *(dPtr++) = alpha;
                    }
                }
                else
                {
                    const uint32_t * __restrict sPtr = reinterpret_cast<const uint32_t*>(pSource);
                    uint32_t * __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);
                    size_t size = std::min<size_t>( outSize, inSize );
                    for( size_t count = 0; count < size; count += 16 )
                    {
                        *(dPtr++) = *(sPtr++);
                        *(dPtr++) = *(sPtr++);
                        *(dPtr++) = *(sPtr++);
                        *(dPtr++) = alpha;
                        sPtr++;
                    }
                }
            }
            return;
        case DXGI_FORMAT_R16G16B16A16_TYPELESS:
        case DXGI_FORMAT_R16G16B16A16_FLOAT:
        case DXGI_FORMAT_R16G16B16A16_UNORM:
        case DXGI_FORMAT_R16G16B16A16_UINT:
        case DXGI_FORMAT_R16G16B16A16_SNORM:
        case DXGI_FORMAT_R16G16B16A16_SINT:
            {
                uint16_t alpha;
                if ( format == DXGI_FORMAT_R16G16B16A16_FLOAT )
                    alpha = 0x3c00;
                else if ( format == DXGI_FORMAT_R16G16B16A16_SNORM || format == DXGI_FORMAT_R16G16B16A16_SINT )
                    alpha = 0x7fff;
                else
                    alpha = 0xffff;
                if ( pDestination == pSource )
                {
                    uint16_t *dPtr = reinterpret_cast<uint16_t*>(pDestination);
                    for( size_t count = 0; count < outSize; count += 8 )
                    {
                        dPtr += 3;
                        *(dPtr++) = alpha;
                    }
                }
                else
                {
                    const uint16_t * __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
                    uint16_t * __restrict dPtr = reinterpret_cast<uint16_t*>(pDestination);
                    size_t size = std::min<size_t>( outSize, inSize );
                    for( size_t count = 0; count < size; count += 8 )
                    {
                        *(dPtr++) = *(sPtr++);
                        *(dPtr++) = *(sPtr++);
                        *(dPtr++) = *(sPtr++);
                        *(dPtr++) = alpha;
                        sPtr++;
                    }
                }
            }
            return;
        case DXGI_FORMAT_R10G10B10A2_TYPELESS:
        case DXGI_FORMAT_R10G10B10A2_UNORM:
        case DXGI_FORMAT_R10G10B10A2_UINT:
        case DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM:
            if ( pDestination == pSource )
            {
                uint32_t *dPtr = reinterpret_cast<uint32_t*>(pDestination);
                for( size_t count = 0; count < outSize; count += 4 )
                {
                    *dPtr |= 0xC0000000;
                    ++dPtr;
                }
            }
            else
            {
                const uint32_t * __restrict sPtr = reinterpret_cast<const uint32_t*>(pSource);
                uint32_t * __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);
                size_t size = std::min<size_t>( outSize, inSize );
                for( size_t count = 0; count < size; count += 4 )
                {
                    *(dPtr++) = *(sPtr++) | 0xC0000000;
                }
            }
            return;
        case DXGI_FORMAT_R8G8B8A8_TYPELESS:
        case DXGI_FORMAT_R8G8B8A8_UNORM:
        case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
        case DXGI_FORMAT_R8G8B8A8_UINT:
        case DXGI_FORMAT_R8G8B8A8_SNORM:
        case DXGI_FORMAT_R8G8B8A8_SINT:
        case DXGI_FORMAT_B8G8R8A8_UNORM:
        case DXGI_FORMAT_B8G8R8A8_TYPELESS:
        case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
            {
                const uint32_t alpha = ( format == DXGI_FORMAT_R8G8B8A8_SNORM || format == DXGI_FORMAT_R8G8B8A8_SINT ) ? 0x7f000000 : 0xff000000;
                if ( pDestination == pSource )
                {
                    uint32_t *dPtr = reinterpret_cast<uint32_t*>(pDestination);
                    for( size_t count = 0; count < outSize; count += 4 )
                    {
                        uint32_t t = *dPtr & 0xFFFFFF;
                        t |= alpha;
                        *(dPtr++) = t;
                    }
                }
                else
                {
                    const uint32_t * __restrict sPtr = reinterpret_cast<const uint32_t*>(pSource);
                    uint32_t * __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);
                    size_t size = std::min<size_t>( outSize, inSize );
                    for( size_t count = 0; count < size; count += 4 )
                    {
                        uint32_t t = *(sPtr++) & 0xFFFFFF;
                        t |= alpha;
                        *(dPtr++) = t;
                    }
                }
            }
            return;
        case DXGI_FORMAT_B5G5R5A1_UNORM:
            if ( pDestination == pSource )
            {
                uint16_t *dPtr = reinterpret_cast<uint16_t*>(pDestination);
                for( size_t count = 0; count < outSize; count += 2 )
                {
                    *(dPtr++) |= 0x8000;
                }
            }
            else
            {
                const uint16_t * __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
                uint16_t * __restrict dPtr = reinterpret_cast<uint16_t*>(pDestination);
                size_t size = std::min<size_t>( outSize, inSize );
                for( size_t count = 0; count < size; count += 2 )
                {
                    *(dPtr++) = *(sPtr++) | 0x8000;
                }
            }
            return;
        case DXGI_FORMAT_A8_UNORM:
            memset( pDestination, 0xff, outSize );
            return;
        }
    }
    if ( pDestination == pSource )
        return;
    size_t size = std::min<size_t>( outSize, inSize );
    memcpy_s( pDestination, outSize, pSource, size );
}

}
}   // namespace f4m_141d404c0

// @f4 0x141d408b0
namespace f4m_141d408b0 {
// src: PC_PDB_2019 0x141d408b0
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_R10G10B10A2_TYPELESS = 23,
    DXGI_FORMAT_R10G10B10A2_UNORM = 24,
    DXGI_FORMAT_R10G10B10A2_UINT = 25,
    DXGI_FORMAT_R8G8B8A8_TYPELESS = 27,
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_B8G8R8X8_UNORM = 88,
    DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM = 89,
    DXGI_FORMAT_B8G8R8A8_TYPELESS = 90,
    DXGI_FORMAT_B8G8R8A8_UNORM_SRGB = 91,
    DXGI_FORMAT_B8G8R8X8_TYPELESS = 92,
    DXGI_FORMAT_B8G8R8X8_UNORM_SRGB = 93
};

namespace DirectX
{

enum
{
    TEXP_SCANLINE_SETALPHA = 0x1,
    TEXP_SCANLINE_LEGACY = 0x2
};

void _SwizzleScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, uint32_t flags)
{
    switch (format)
    {
    case DXGI_FORMAT_R10G10B10A2_TYPELESS:
    case DXGI_FORMAT_R10G10B10A2_UNORM:
    case DXGI_FORMAT_R10G10B10A2_UINT:
    case DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM:
        if (flags & TEXP_SCANLINE_LEGACY)
        {
            if (pDestination == pSource)
            {
                uint32_t* dPtr = reinterpret_cast<uint32_t*>(pDestination);
                for (size_t count = 0; count < outSize; count += 4)
                {
                    uint32_t t = *dPtr;

                    uint32_t t1 = (t & 0x3ff00000) >> 20;
                    uint32_t t2 = (t & 0x000003ff) << 20;
                    uint32_t t3 = (t & 0x000ffc00);
                    uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xC0000000 : (t & 0xC0000000);

                    *(dPtr++) = t1 | t2 | t3 | ta;
                }
            }
            else
            {
                const uint32_t* __restrict sPtr = reinterpret_cast<const uint32_t*>(pSource);
                uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);
                size_t size = std::min<size_t>(outSize, inSize);
                for (size_t count = 0; count < size; count += 4)
                {
                    uint32_t t = *(sPtr++);

                    uint32_t t1 = (t & 0x3ff00000) >> 20;
                    uint32_t t2 = (t & 0x000003ff) << 20;
                    uint32_t t3 = (t & 0x000ffc00);
                    uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xC0000000 : (t & 0xC0000000);

                    *(dPtr++) = t1 | t2 | t3 | ta;
                }
            }
            return;
        }
        break;

    case DXGI_FORMAT_R8G8B8A8_TYPELESS:
    case DXGI_FORMAT_R8G8B8A8_UNORM:
    case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
    case DXGI_FORMAT_B8G8R8A8_UNORM:
    case DXGI_FORMAT_B8G8R8X8_UNORM:
    case DXGI_FORMAT_B8G8R8A8_TYPELESS:
    case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
    case DXGI_FORMAT_B8G8R8X8_TYPELESS:
    case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
        if (pDestination == pSource)
        {
            uint32_t* dPtr = reinterpret_cast<uint32_t*>(pDestination);
            for (size_t count = 0; count < outSize; count += 4)
            {
                uint32_t t = *dPtr;

                uint32_t t1 = (t & 0x00ff0000) >> 16;
                uint32_t t2 = (t & 0x000000ff) << 16;
                uint32_t t3 = (t & 0x0000ff00);
                uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : (t & 0xFF000000);

                *(dPtr++) = t1 | t2 | t3 | ta;
            }
        }
        else
        {
            const uint32_t* __restrict sPtr = reinterpret_cast<const uint32_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);
            size_t size = std::min<size_t>(outSize, inSize);
            for (size_t count = 0; count < size; count += 4)
            {
                uint32_t t = *(sPtr++);

                uint32_t t1 = (t & 0x00ff0000) >> 16;
                uint32_t t2 = (t & 0x000000ff) << 16;
                uint32_t t3 = (t & 0x0000ff00);
                uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : (t & 0xFF000000);

                *(dPtr++) = t1 | t2 | t3 | ta;
            }
        }
        return;
    }

    if (pDestination == pSource)
        return;

    size_t size = std::min<size_t>(outSize, inSize);
    memcpy_s(pDestination, outSize, pSource, size);
}

}
}   // namespace f4m_141d408b0

// @f4 0x141d40b80
namespace f4m_141d40b80 {
// src: PC_PDB_2019 0x141d40b80
// src: DirectXTex jan2013 DirectXTexConvert.cpp

enum DXGI_FORMAT
{
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_B5G6R5_UNORM = 85,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86
};

namespace DirectX
{

enum
{
    TEXP_SCANLINE_SETALPHA = 0x1
};

bool _ExpandScanline(void* pDestination, size_t outSize, DXGI_FORMAT outFormat, const void* pSource, size_t inSize, DXGI_FORMAT inFormat, uint32_t flags)
{
    switch (inFormat)
    {
    case DXGI_FORMAT_B5G6R5_UNORM:
        if (outFormat != DXGI_FORMAT_R8G8B8A8_UNORM)
            return false;

        {
            const uint16_t* __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); icount += 2, ocount += 4)
            {
                uint16_t t = *(sPtr++);

                uint32_t t1 = ((t & 0xf800) >> 8) | ((t & 0xe000) >> 13);
                uint32_t t2 = ((t & 0x07e0) << 5) | ((t & 0x0600) >> 5);
                uint32_t t3 = ((t & 0x001f) << 19) | ((t & 0x001c) << 14);

                *(dPtr++) = t1 | t2 | t3 | 0xff000000;
            }
        }
        return true;

    case DXGI_FORMAT_B5G5R5A1_UNORM:
        if (outFormat != DXGI_FORMAT_R8G8B8A8_UNORM)
            return false;

        {
            const uint16_t* __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); icount += 2, ocount += 4)
            {
                uint16_t t = *(sPtr++);

                uint32_t t1 = ((t & 0x7c00) >> 7) | ((t & 0x7000) >> 12);
                uint32_t t2 = ((t & 0x03e0) << 6) | ((t & 0x0380) << 1);
                uint32_t t3 = ((t & 0x001f) << 19) | ((t & 0x001c) << 14);
                uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : ((t & 0x8000) ? 0xff000000 : 0);

                *(dPtr++) = t1 | t2 | t3 | ta;
            }
        }
        return true;

    default:
        return false;
    }
}

}
}   // namespace f4m_141d40b80
