// src/f4staging/f4blk_141d30000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <algorithm>

// @f4 0x141d3a100
namespace f4m_141d3a100 {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _FindLegacyFormat
// in DirectXTexDDS.cpp: picks the legacy DDS pixel layout from the conversion flags.

enum TEXP_LEGACY_FORMAT
{
    TEXP_LEGACY_UNKNOWN = 0,
    TEXP_LEGACY_R8G8B8,
    TEXP_LEGACY_R3G3B2,
    TEXP_LEGACY_A8R3G3B2,
    TEXP_LEGACY_P8,
    TEXP_LEGACY_A8P8,
    TEXP_LEGACY_A4L4,
    TEXP_LEGACY_B4G4R4A4,
};

enum CONVERSION_FLAGS
{
    CONV_FLAGS_PAL8 = 0x8,
    CONV_FLAGS_888  = 0x10,
    CONV_FLAGS_4444 = 0x80,
    CONV_FLAGS_44   = 0x100,
    CONV_FLAGS_332  = 0x200,
    CONV_FLAGS_8332 = 0x400,
    CONV_FLAGS_A8P8 = 0x800,
};

TEXP_LEGACY_FORMAT FUN_141d3a100(uint32_t flags)
{
    TEXP_LEGACY_FORMAT lformat = TEXP_LEGACY_UNKNOWN;

    if (flags & CONV_FLAGS_PAL8)
    {
        lformat = (flags & CONV_FLAGS_A8P8) ? TEXP_LEGACY_A8P8 : TEXP_LEGACY_P8;
    }
    else if (flags & CONV_FLAGS_888)
        lformat = TEXP_LEGACY_R8G8B8;
    else if (flags & CONV_FLAGS_332)
        lformat = TEXP_LEGACY_R3G3B2;
    else if (flags & CONV_FLAGS_8332)
        lformat = TEXP_LEGACY_A8R3G3B2;
    else if (flags & CONV_FLAGS_44)
        lformat = TEXP_LEGACY_A4L4;
    else if (flags & CONV_FLAGS_4444)
        lformat = TEXP_LEGACY_B4G4R4A4;

    return lformat;
}
}   // namespace f4m_141d3a100

// @f4 0x141d3a160
#pragma push_macro("TEXP_SCANLINE_SETALPHA")
namespace f4m_141d3a160 {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _LegacyExpandScanline
// in DirectXTexDDS.cpp (FUN_141d3a160): expands one scanline of a legacy DDS pixel layout to a DXGI format.

enum TEXP_LEGACY_FORMAT
{
    TEXP_LEGACY_UNKNOWN = 0,
    TEXP_LEGACY_R8G8B8,
    TEXP_LEGACY_R3G3B2,
    TEXP_LEGACY_A8R3G3B2,
    TEXP_LEGACY_P8,
    TEXP_LEGACY_A8P8,
    TEXP_LEGACY_A4L4,
    TEXP_LEGACY_B4G4R4A4,
};

enum
{
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_B5G6R5_UNORM = 85,
};

#define TEXP_SCANLINE_SETALPHA 0x1

bool _LegacyExpandScanline(void* pDestination, size_t outSize, int outFormat,
                   const void* pSource, size_t inSize, TEXP_LEGACY_FORMAT inFormat,
                   const uint32_t* pal8, uint32_t flags)
{
    switch (inFormat)
    {
    case TEXP_LEGACY_R8G8B8:
        if (outFormat != DXGI_FORMAT_R8G8B8A8_UNORM)
            return false;

        {
            const uint8_t* __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); icount += 3, ocount += 4)
            {
                uint32_t t1 = (*(sPtr) << 16);
                uint32_t t2 = (*(sPtr + 1) << 8);
                uint32_t t3 = *(sPtr + 2);

                *(dPtr++) = t1 | t2 | t3 | 0xff000000;
                sPtr += 3;
            }
        }
        return true;

    case TEXP_LEGACY_R3G3B2:
        switch (outFormat)
        {
        case DXGI_FORMAT_R8G8B8A8_UNORM:
            {
                const uint8_t* __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
                uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

                for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); ++icount, ocount += 4)
                {
                    uint8_t t = *(sPtr++);

                    uint32_t t1 = (t & 0xe0) | ((t & 0xe0) >> 3) | ((t & 0xc0) >> 6);
                    uint32_t t2 = ((t & 0x1c) << 11) | ((t & 0x1c) << 8) | ((t & 0x18) << 5);
                    uint32_t t3 = ((t & 0x03) << 22) | ((t & 0x03) << 20) | ((t & 0x03) << 18) | ((t & 0x03) << 16);

                    *(dPtr++) = t1 | t2 | t3 | 0xff000000;
                }
            }
            return true;

        case DXGI_FORMAT_B5G6R5_UNORM:
            {
                const uint8_t* __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
                uint16_t* __restrict dPtr = reinterpret_cast<uint16_t*>(pDestination);

                for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); ++icount, ocount += 2)
                {
                    uint8_t t = *(sPtr++);

                    uint16_t t1 = ((t & 0xe0) << 8) | ((t & 0xc0) << 5);
                    uint16_t t2 = ((t & 0x1c) << 6) | ((t & 0x1c) << 3);
                    uint16_t t3 = ((t & 0x03) << 3) | ((t & 0x03) << 1) | ((t & 0x02) >> 1);

                    *(dPtr++) = t1 | t2 | t3;
                }
            }
            return true;
        }
        break;

    case TEXP_LEGACY_A8R3G3B2:
        if (outFormat != DXGI_FORMAT_R8G8B8A8_UNORM)
            return false;

        {
            const uint16_t* __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); icount += 2, ocount += 4)
            {
                uint16_t t = *(sPtr++);

                uint32_t t1 = (t & 0x00e0) | ((t & 0x00e0) >> 3) | ((t & 0x00c0) >> 6);
                uint32_t t2 = ((t & 0x001c) << 11) | ((t & 0x001c) << 8) | ((t & 0x0018) << 5);
                uint32_t t3 = ((t & 0x0003) << 22) | ((t & 0x0003) << 20) | ((t & 0x0003) << 18) | ((t & 0x0003) << 16);
                uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : ((t & 0xff00) << 16);

                *(dPtr++) = t1 | t2 | t3 | ta;
            }
        }
        return true;

    case TEXP_LEGACY_P8:
        if ((outFormat != DXGI_FORMAT_R8G8B8A8_UNORM) || !pal8)
            return false;

        {
            const uint8_t* __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); ++icount, ocount += 4)
            {
                uint8_t t = *(sPtr++);

                *(dPtr++) = pal8[t];
            }
        }
        return true;

    case TEXP_LEGACY_A8P8:
        if ((outFormat != DXGI_FORMAT_R8G8B8A8_UNORM) || !pal8)
            return false;

        {
            const uint16_t* __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); icount += 2, ocount += 4)
            {
                uint16_t t = *(sPtr++);

                uint32_t t1 = pal8[t & 0xff];
                uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : ((t & 0xff00) << 16);

                *(dPtr++) = t1 | ta;
            }
        }
        return true;

    case TEXP_LEGACY_A4L4:
        switch (outFormat)
        {
        case DXGI_FORMAT_R8G8B8A8_UNORM:
            {
                const uint8_t* __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
                uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

                for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); ++icount, ocount += 4)
                {
                    uint8_t t = *(sPtr++);

                    uint32_t t1 = ((t & 0x0f) << 4) | (t & 0x0f);
                    uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : (((t & 0xf0) << 24) | ((t & 0xf0) << 20));

                    *(dPtr++) = t1 | (t1 << 8) | (t1 << 16) | ta;
                }
            }
            return true;
        }
        break;

    case TEXP_LEGACY_B4G4R4A4:
        if (outFormat != DXGI_FORMAT_R8G8B8A8_UNORM)
            return false;

        {
            const uint16_t* __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
            uint32_t* __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);

            for (size_t ocount = 0, icount = 0; ((icount < inSize) && (ocount < outSize)); icount += 2, ocount += 4)
            {
                uint16_t t = *(sPtr++);

                uint32_t t1 = ((t & 0x0f00) >> 4) | ((t & 0x0f00) >> 8);
                uint32_t t2 = ((t & 0x00f0) << 8) | ((t & 0x00f0) << 4);
                uint32_t t3 = ((t & 0x000f) << 20) | ((t & 0x000f) << 16);
                uint32_t ta = (flags & TEXP_SCANLINE_SETALPHA) ? 0xff000000 : (((t & 0xf000) << 16) | ((t & 0xf000) << 12));

                *(dPtr++) = t1 | t2 | t3 | ta;
            }
        }
        return true;
    }

    return false;
}
}   // namespace f4m_141d3a160
#pragma pop_macro("TEXP_SCANLINE_SETALPHA")

// @f4 0x141d3a6f0
namespace f4m_141d3a6f0 {

// src: PC_PDB_2019 0x141d3a6f0 DirectX::_CopyImage (BSGraphics/Win32/DirectXTex/DirectXTexDDS.cpp)
// src: DirectXTex jan2013 DirectXTexDDS.cpp, _CopyImage (MIT, Copyright (c) Microsoft Corporation)

enum DXGI_FORMAT
{
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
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
    DXGI_FORMAT_B5G6R5_UNORM = 85,
    DXGI_FORMAT_B5G5R5A1_UNORM = 86
};

enum TEXP_LEGACY_FORMAT
{
    TEXP_LEGACY_UNKNOWN = 0,
    TEXP_LEGACY_R8G8B8,
    TEXP_LEGACY_R3G3B2,
    TEXP_LEGACY_A8R3G3B2,
    TEXP_LEGACY_P8,
    TEXP_LEGACY_A8P8,
    TEXP_LEGACY_A4L4,
    TEXP_LEGACY_B4G4R4A4
};

void* operator new[](size_t size);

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
    int dimension;
};

class ScratchImage
{
public:
    size_t GetImageCount() const { return _nimages; }
    const Image* GetImages() const { return _image; }
private:
    size_t _nimages;
    size_t _size;
    TexMetadata _metadata;
    Image* _image;
    uint8_t* _memory;
};

enum CONV_FLAGS
{
    CONV_FLAGS_EXPAND = 0x1,
    CONV_FLAGS_NOALPHA = 0x2,
    CONV_FLAGS_SWIZZLE = 0x4,
    CONV_FLAGS_PAL8 = 0x8,
    CONV_FLAGS_888 = 0x10,
    CONV_FLAGS_565 = 0x20,
    CONV_FLAGS_5551 = 0x40,
    CONV_FLAGS_4444 = 0x80,
    CONV_FLAGS_44 = 0x100,
    CONV_FLAGS_332 = 0x200,
    CONV_FLAGS_8332 = 0x400,
    CONV_FLAGS_A8P8 = 0x800
};

enum
{
    CP_FLAGS_24BPP = 0x10000,
    CP_FLAGS_16BPP = 0x20000,
    CP_FLAGS_8BPP = 0x40000
};

enum
{
    TEXP_SCANLINE_SETALPHA = 0x1,
    TEXP_SCANLINE_LEGACY = 0x2
};

enum
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

void _DetermineImageArray(const TexMetadata& metadata, unsigned long cpFlags, size_t& nImages, size_t& pixelSize);
bool _SetupImageArray(uint8_t* pMemory, size_t pixelSize, const TexMetadata& metadata, unsigned long cpFlags, Image* images, size_t nImages);
bool _ExpandScanline(void* pDestination, size_t outSize, DXGI_FORMAT outFormat, const void* pSource, size_t inSize, DXGI_FORMAT inFormat, unsigned long flags);
void _SwizzleScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, unsigned long flags);
void _CopyScanline(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, unsigned long flags);
}

bool _LegacyExpandScanline(void* pDestination, size_t outSize, int outFormat, const void* pSource, size_t inSize, TEXP_LEGACY_FORMAT inFormat, const uint32_t* pal8, unsigned int flags);

// src: PDB 1.10.155 0x141d3a100 (DirectX::_FindLegacyFormat)
static TEXP_LEGACY_FORMAT FUN_141d3a100(unsigned long flags)
{
    TEXP_LEGACY_FORMAT lformat = TEXP_LEGACY_UNKNOWN;

    if (flags & 0x8)
    {
        lformat = (flags & 0x800) ? TEXP_LEGACY_A8P8 : TEXP_LEGACY_P8;
    }
    else if (flags & 0x10)
        lformat = TEXP_LEGACY_R8G8B8;
    else if (flags & 0x200)
        lformat = TEXP_LEGACY_R3G3B2;
    else if (flags & 0x400)
        lformat = TEXP_LEGACY_A8R3G3B2;
    else if (flags & 0x100)
        lformat = TEXP_LEGACY_A4L4;
    else if (flags & 0x80)
        lformat = TEXP_LEGACY_B4G4R4A4;

    return lformat;
}

namespace DirectX
{
namespace
{
class ImageArray
{
public:
    explicit ImageArray(Image* p) : _p(p) {}
    ~ImageArray() { MemoryManager::Instance().Deallocate(_p, false); }
    Image* get() const { return _p; }
    Image& operator[](size_t i) const { return _p[i]; }
private:
    Image* _p;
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
}

long _CopyImage(const void* pPixels, size_t size, const TexMetadata& metadata, unsigned long cpFlags, unsigned long convFlags, const uint32_t* pal8, const ScratchImage& image)
{
    if (!size)
        return 0x80004005;

    if (convFlags & CONV_FLAGS_EXPAND)
    {
        if (convFlags & CONV_FLAGS_888)
            cpFlags |= CP_FLAGS_24BPP;
        else if (convFlags & (CONV_FLAGS_565 | CONV_FLAGS_5551 | CONV_FLAGS_4444 | CONV_FLAGS_8332 | CONV_FLAGS_A8P8))
            cpFlags |= CP_FLAGS_16BPP;
        else if (convFlags & (CONV_FLAGS_44 | CONV_FLAGS_332 | CONV_FLAGS_PAL8))
            cpFlags |= CP_FLAGS_8BPP;
    }

    size_t pixelSize, nimages;
    _DetermineImageArray(metadata, cpFlags, nimages, pixelSize);
    if ((nimages == 0) || (nimages != image.GetImageCount()))
    {
        return 0x80004005;
    }

    ImageArray timages(new Image[nimages]);
    if (!_SetupImageArray((uint8_t*)pPixels, size, metadata, cpFlags, timages.get(), nimages))
    {
        return 0x80004005;
    }

    if (nimages != image.GetImageCount())
    {
        return 0x80004005;
    }

    const Image* images = image.GetImages();
    if (!images)
    {
        return 0x80004005;
    }

    unsigned long tflags = (convFlags & CONV_FLAGS_NOALPHA) ? TEXP_SCANLINE_SETALPHA : 0;
    if (convFlags & CONV_FLAGS_SWIZZLE)
        tflags |= TEXP_SCANLINE_LEGACY;

    switch (metadata.dimension)
    {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        {
            size_t index = 0;
            for (size_t item = 0; item < metadata.arraySize; ++item)
            {
                for (size_t level = 0; level < metadata.mipLevels; ++level, ++index)
                {
                    if (index >= nimages)
                        return 0x80004005;

                    if (images[index].height != timages[index].height)
                        return 0x80004005;

                    size_t dpitch = images[index].rowPitch;
                    size_t spitch = timages[index].rowPitch;

                    const uint8_t* pSrc = const_cast<const uint8_t*>(timages[index].pixels);
                    if (!pSrc)
                        return 0x80004003;

                    uint8_t* pDest = images[index].pixels;
                    if (!pDest)
                        return 0x80004003;

                    if (IsCompressed(metadata.format))
                    {
                        size_t csize = std::min<size_t>(images[index].slicePitch, timages[index].slicePitch);
                        memcpy_s(pDest, images[index].slicePitch, pSrc, csize);
                    }
                    else
                    {
                        for (size_t h = 0; h < images[index].height; ++h)
                        {
                            if (convFlags & CONV_FLAGS_EXPAND)
                            {
                                if (convFlags & (CONV_FLAGS_565 | CONV_FLAGS_5551))
                                {
                                    if (!_ExpandScanline(pDest, dpitch, DXGI_FORMAT_R8G8B8A8_UNORM,
                                                         pSrc, spitch,
                                                         (convFlags & CONV_FLAGS_565) ? DXGI_FORMAT_B5G6R5_UNORM : DXGI_FORMAT_B5G5R5A1_UNORM,
                                                         tflags))
                                        return 0x80004005;
                                }
                                else
                                {
                                    TEXP_LEGACY_FORMAT lformat = FUN_141d3a100(convFlags);
                                    if (!_LegacyExpandScanline(pDest, dpitch, metadata.format,
                                                               pSrc, spitch, lformat, pal8,
                                                               tflags))
                                        return 0x80004005;
                                }
                            }
                            else if (convFlags & CONV_FLAGS_SWIZZLE)
                            {
                                _SwizzleScanline(pDest, dpitch, pSrc, spitch, metadata.format, tflags);
                            }
                            else
                            {
                                _CopyScanline(pDest, dpitch, pSrc, spitch, metadata.format, tflags);
                            }

                            pSrc += spitch;
                            pDest += dpitch;
                        }
                    }
                }
            }
        }
        break;

    case TEX_DIMENSION_TEXTURE3D:
        {
            size_t index = 0;
            size_t d = metadata.depth;

            for (size_t level = 0; level < metadata.mipLevels; ++level)
            {
                for (size_t slice = 0; slice < d; ++slice, ++index)
                {
                    if (index >= nimages)
                        return 0x80004005;

                    if (images[index].height != timages[index].height)
                        return 0x80004005;

                    size_t dpitch = images[index].rowPitch;
                    size_t spitch = timages[index].rowPitch;

                    const uint8_t* pSrc = const_cast<const uint8_t*>(timages[index].pixels);
                    if (!pSrc)
                        return 0x80004003;

                    uint8_t* pDest = images[index].pixels;
                    if (!pDest)
                        return 0x80004003;

                    if (IsCompressed(metadata.format))
                    {
                        size_t csize = std::min<size_t>(images[index].slicePitch, timages[index].slicePitch);
                        memcpy_s(pDest, images[index].slicePitch, pSrc, csize);
                    }
                    else
                    {
                        for (size_t h = 0; h < images[index].height; ++h)
                        {
                            if (convFlags & CONV_FLAGS_EXPAND)
                            {
                                if (convFlags & (CONV_FLAGS_565 | CONV_FLAGS_5551))
                                {
                                    if (!_ExpandScanline(pDest, dpitch, DXGI_FORMAT_R8G8B8A8_UNORM,
                                                         pSrc, spitch,
                                                         (convFlags & CONV_FLAGS_565) ? DXGI_FORMAT_B5G6R5_UNORM : DXGI_FORMAT_B5G5R5A1_UNORM,
                                                         tflags))
                                        return 0x80004005;
                                }
                                else
                                {
                                    TEXP_LEGACY_FORMAT lformat = FUN_141d3a100(convFlags);
                                    if (!_LegacyExpandScanline(pDest, dpitch, metadata.format,
                                                               pSrc, spitch, lformat, pal8,
                                                               tflags))
                                        return 0x80004005;
                                }
                            }
                            else if (convFlags & CONV_FLAGS_SWIZZLE)
                            {
                                _SwizzleScanline(pDest, dpitch, pSrc, spitch, metadata.format, tflags);
                            }
                            else
                            {
                                _CopyScanline(pDest, dpitch, pSrc, spitch, metadata.format, tflags);
                            }

                            pSrc += spitch;
                            pDest += dpitch;
                        }
                    }
                }

                if (d > 1)
                    d >>= 1;
            }
        }
        break;

    default:
        return 0x80004005;
    }

    return 0;
}
}
}   // namespace f4m_141d3a6f0

// @f4 0x141d3ad20
namespace f4m_141d3ad20 {
struct ResourceEntry {
    uint64_t field_00;
    uint64_t count;
    uint64_t field_10;
    uint64_t elementSize;
    uint64_t field_20;
    uint8_t* data;
};

struct ResourceSet {
    uint64_t entryCount;
    uint8_t field_08[0x34];
    int32_t sharedParam;
    uint8_t field_40[8];
    ResourceEntry* entries;
    void* field_50;
};

extern int32_t FUN_141d404c0(uint8_t* data, uint64_t size, uint8_t* data2, uint64_t size2, int32_t param, int32_t flags);
extern int32_t FUN_141d408b0(uint8_t* data, uint64_t size, uint8_t* data2, uint64_t size2, int32_t param, int32_t flags);

int32_t FUN_141d3ad20(uint32_t options, ResourceSet* set)
{
    if (set->field_50 == 0) {
        return 0x80004005;
    }
    ResourceEntry* entry = set->entries;
    if (entry == 0) {
        return 0x80004005;
    }
    int32_t flags = (options >> 1) & 1;
    if (options & 4) {
        flags |= 2;
    }
    for (uint64_t i = 0; i < set->entryCount; ++i, ++entry) {
        uint8_t* data = entry->data;
        if (data == 0) {
            return 0x80004003;
        }
        uint64_t size = entry->elementSize;
        for (uint64_t j = 0; j < entry->count; ++j) {
            if (options & 4) {
                FUN_141d408b0(data, size, data, size, set->sharedParam, flags);
            } else {
                FUN_141d404c0(data, size, data, size, set->sharedParam, flags);
            }
            data += size;
        }
    }
    return 0;
}
}   // namespace f4m_141d3ad20

// @f4 0x141d3aed0
namespace f4m_141d3aed0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d3aed0(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d3aed0

// @f4 0x141d3af10
namespace f4m_141d3af10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d3af10(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d3af10

// @f4 0x141d3af50
namespace f4m_141d3af50 {
extern "C" __declspec(dllimport) int32_t __stdcall CloseHandle(void* handle);

void FUN_141d3af50(void* const* ownedHandle)
{
    if (void* handle = *ownedHandle)
        CloseHandle(handle);
}
}   // namespace f4m_141d3af50

// @f4 0x141d3af70
namespace f4m_141d3af70 {
struct Element_141d3af70 {
    char data[0x30];
};

struct Array_141d3af70 {
    Element_141d3af70* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element_141d3af70* FUN_141d3af70(const Array_141d3af70* array, unsigned long long i)
{
    return &array->elements[i];
}
}   // namespace f4m_141d3af70

// @f4 0x141d3af80
namespace f4m_141d3af80 {
// An object whose first member is a pointer that is null until it is set up.
struct PointerStatus_141d3af80
{
	void* m_pointer;  // 00

	int FUN_141d3af80() const;
};

// Returns 0 when the pointer is set, -1 when it is null.
int PointerStatus_141d3af80::FUN_141d3af80() const
{
	return m_pointer ? 0 : -1;
}
}   // namespace f4m_141d3af80

// @f4 0x141d3af90
namespace f4m_141d3af90 {
// An object whose first member is a pointer that is null until it is set up.
struct PointerStatus_141d3af90
{
	void* m_pointer;  // 00

	int FUN_141d3af90() const;
};

// Returns 0 when the pointer is set, -1 when it is null.
int PointerStatus_141d3af90::FUN_141d3af90() const
{
	return m_pointer ? 0 : -1;
}
}   // namespace f4m_141d3af90

// @f4 0x141d3afa0
namespace f4m_141d3afa0 {
// An object whose first member is a pointer that is null until it is set up.
struct PointerStatus_141d3afa0
{
	void* m_pointer;  // 00

	int FUN_141d3afa0() const;
};

// Returns 0 when the pointer is set, -1 when it is null.
int PointerStatus_141d3afa0::FUN_141d3afa0() const
{
	return m_pointer ? 0 : -1;
}
}   // namespace f4m_141d3afa0

// @f4 0x141d3afb0
namespace f4m_141d3afb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d3afb0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d3afb0

// @f4 0x141d3aff0
namespace f4m_141d3aff0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d3aff0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d3aff0
