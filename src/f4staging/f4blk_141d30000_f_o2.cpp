// src/f4staging/f4blk_141d30000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141d3f000
namespace f4m_141d3f000 {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::Initialize1D in
// DirectXTexImage.cpp: sets up a scratch 1D texture (array) image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* FUN_140042ee0(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return FUN_140042ee0(size); }
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    uint32_t    dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

HRESULT FUN_141d3f060(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

HRESULT FUN_141d3f000(ScratchImage* self, DXGI_FORMAT fmt, size_t length, size_t arraySize, size_t mipLevels)
{
    if (!IsValid(fmt) || !length || !arraySize)
        return 0x80070057; // E_INVALIDARG

    // 1D is a special case of the 2D case
    HRESULT hr = FUN_141d3f060(self, fmt, length, 1, arraySize, mipLevels);
    if (hr < 0)
        return hr;

    self->metadata.dimension = 2; // TEX_DIMENSION_TEXTURE1D

    return 0;
}
}   // namespace f4m_141d3f000

// @f4 0x141d3f060
namespace f4m_141d3f060 {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::Initialize2D in
// DirectXTexImage.cpp: sets up a scratch 2D texture (array) image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* FUN_140042ee0(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return FUN_140042ee0(size); }
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    uint32_t    dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

void FUN_141d3f990(ScratchImage* images); // ScratchImage::Release
bool FUN_141d51ed0(size_t width, size_t height, size_t& mipLevels);               // _CalculateMipLevels
void FUN_141d3faf0(const TexMetadata& metadata, uint32_t cpFlags, size_t& nImages, size_t& pixelSize); // _DetermineImageArray
bool FUN_141d3fc80(uint8_t* pMemory, size_t pixelSize, const TexMetadata& metadata, uint32_t cpFlags, Image* images, size_t nImages); // _SetupImageArray
void* FUN_1400f40c0(size_t alignment, size_t size); // aligned allocation

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

HRESULT FUN_141d3f060(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels)
{
    if (!IsValid(fmt) || !width || !height || !arraySize)
        return 0x80070057; // E_INVALIDARG

    if (!FUN_141d51ed0(width, height, mipLevels))
        return 0x80070057;

    FUN_141d3f990(self);

    self->metadata.width = width;
    self->metadata.height = height;
    self->metadata.depth = 1;
    self->metadata.arraySize = arraySize;
    self->metadata.mipLevels = mipLevels;
    self->metadata.miscFlags = 0;
    self->metadata.format = fmt;
    self->metadata.dimension = 3; // TEX_DIMENSION_TEXTURE2D

    size_t pixelSizeOut, nimagesOut;
    FUN_141d3faf0(self->metadata, 0, nimagesOut, pixelSizeOut);
    size_t nimages = nimagesOut;

    self->image = new Image[nimages];
    if (!self->image)
        return 0x8007000e; // E_OUTOFMEMORY

    self->nimages = nimages;
    memset(self->image, 0, sizeof(Image) * nimages);
    size_t pixelSize = pixelSizeOut;

    self->memory = reinterpret_cast<uint8_t*>(FUN_1400f40c0(16, pixelSize));
    if (!self->memory)
    {
        FUN_141d3f990(self);
        return 0x8007000e;
    }
    self->size = pixelSize;
    if (!FUN_141d3fc80(self->memory, pixelSize, self->metadata, 0, self->image, nimages))
    {
        FUN_141d3f990(self);
        return 0x80004005; // E_FAIL
    }

    return 0;
}
}   // namespace f4m_141d3f060

// @f4 0x141d3f1e0
namespace f4m_141d3f1e0 {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::Initialize3D in
// DirectXTexImage.cpp: sets up a scratch volume texture image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* FUN_140042ee0(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return FUN_140042ee0(size); }
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    uint32_t    dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

void FUN_141d3f990(ScratchImage* images); // ScratchImage::Release
bool FUN_141d51f80(size_t width, size_t height, size_t depth, size_t& mipLevels); // _CalculateMipLevels3D
void FUN_141d3faf0(const TexMetadata& metadata, uint32_t cpFlags, size_t& nImages, size_t& pixelSize); // _DetermineImageArray
bool FUN_141d3fc80(uint8_t* pMemory, size_t pixelSize, const TexMetadata& metadata, uint32_t cpFlags, Image* images, size_t nImages); // _SetupImageArray
void* FUN_1400f40c0(size_t alignment, size_t size); // aligned allocation

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

HRESULT FUN_141d3f1e0(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t depth, size_t mipLevels)
{
    if (!IsValid(fmt) || !width || !height || !depth)
        return 0x80070057; // E_INVALIDARG

    if (!FUN_141d51f80(width, height, depth, mipLevels))
        return 0x80070057;

    FUN_141d3f990(self);

    self->metadata.width = width;
    self->metadata.height = height;
    self->metadata.depth = depth;
    self->metadata.arraySize = 1;
    self->metadata.mipLevels = mipLevels;
    self->metadata.miscFlags = 0;
    self->metadata.format = fmt;
    self->metadata.dimension = 4; // TEX_DIMENSION_TEXTURE3D

    size_t pixelSizeOut, nimagesOut;
    FUN_141d3faf0(self->metadata, 0, nimagesOut, pixelSizeOut);
    size_t nimages = nimagesOut;

    self->image = new Image[nimages];
    if (!self->image)
    {
        FUN_141d3f990(self);
        return 0x8007000e; // E_OUTOFMEMORY
    }

    self->nimages = nimages;
    memset(self->image, 0, sizeof(Image) * nimages);
    size_t pixelSize = pixelSizeOut;

    self->memory = reinterpret_cast<uint8_t*>(FUN_1400f40c0(16, pixelSize));
    if (!self->memory)
    {
        FUN_141d3f990(self);
        return 0x8007000e;
    }
    self->size = pixelSize;
    if (!FUN_141d3fc80(self->memory, pixelSize, self->metadata, 0, self->image, nimages))
    {
        FUN_141d3f990(self);
        return 0x80004005; // E_FAIL
    }

    return 0;
}
}   // namespace f4m_141d3f1e0

// @f4 0x141d3f360
namespace f4m_141d3f360 {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::InitializeCube in
// DirectXTexImage.cpp: sets up a scratch cube map (array) image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* FUN_140042ee0(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return FUN_140042ee0(size); }
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    uint32_t    dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

HRESULT FUN_141d3f060(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

HRESULT FUN_141d3f360(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t nCubes, size_t mipLevels)
{
    if (!IsValid(fmt) || !width || !height || !nCubes)
        return 0x80070057; // E_INVALIDARG

    // A DirectX11 cubemap is just a 2D texture array that is a multiple of 6 for each cube
    HRESULT hr = FUN_141d3f060(self, fmt, width, height, nCubes * 6, mipLevels);
    if (hr < 0)
        return hr;

    self->metadata.miscFlags |= 4; // TEX_MISC_TEXTURECUBE

    return 0;
}
}   // namespace f4m_141d3f360

// @f4 0x141d3f3d0
namespace f4m_141d3f3d0 {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::InitializeFromImage in
// DirectXTexImage.cpp: makes a scratch image holding a copy of one image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* FUN_140042ee0(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return FUN_140042ee0(size); }
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    uint32_t    dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

HRESULT FUN_141d3f060(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

void FUN_141d404c0(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, uint32_t flags); // _CopyScanline

// ScratchImage::Initialize1D
static inline HRESULT Initialize1D(ScratchImage* self, DXGI_FORMAT fmt, size_t length, size_t arraySize, size_t mipLevels)
{
    if (!IsValid(fmt) || !length || !arraySize)
        return 0x80070057; // E_INVALIDARG

    // 1D is a special case of the 2D case
    HRESULT hr = FUN_141d3f060(self, fmt, length, 1, arraySize, mipLevels);
    if (hr < 0)
        return hr;

    self->metadata.dimension = 2; // TEX_DIMENSION_TEXTURE1D

    return 0;
}

HRESULT FUN_141d3f3d0(ScratchImage* self, const Image& srcImage, bool allow1D)
{
    HRESULT hr = (srcImage.height > 1 || !allow1D)
                 ? FUN_141d3f060(self, srcImage.format, srcImage.width, srcImage.height, 1, 1)
                 : Initialize1D(self, srcImage.format, srcImage.width, 1, 1);

    if (hr < 0)
        return hr;

    const uint8_t* sptr = reinterpret_cast<const uint8_t*>(srcImage.pixels);
    if (!sptr)
        return 0x80004003; // E_POINTER

    uint8_t* dptr = reinterpret_cast<uint8_t*>(self->image[0].pixels);
    if (!dptr)
        return 0x80004003;

    for (size_t y = 0; y < srcImage.height; ++y)
    {
        FUN_141d404c0(dptr, self->image[0].rowPitch, sptr, srcImage.rowPitch, srcImage.format, 0); // TEXP_SCANLINE_NONE
        sptr += srcImage.rowPitch;
        dptr += self->image[0].rowPitch;
    }

    return 0;
}
}   // namespace f4m_141d3f3d0

// @f4 0x141d3f510
namespace f4m_141d3f510 {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::InitializeArrayFromImages in
// DirectXTexImage.cpp: makes a scratch texture array holding copies of several images.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* FUN_140042ee0(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return FUN_140042ee0(size); }
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    uint32_t    dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

HRESULT FUN_141d3f060(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

void FUN_141d404c0(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, uint32_t flags); // _CopyScanline

// ScratchImage::Initialize1D
static inline HRESULT Initialize1D(ScratchImage* self, DXGI_FORMAT fmt, size_t length, size_t arraySize, size_t mipLevels)
{
    if (!IsValid(fmt) || !length || !arraySize)
        return 0x80070057; // E_INVALIDARG

    // 1D is a special case of the 2D case
    HRESULT hr = FUN_141d3f060(self, fmt, length, 1, arraySize, mipLevels);
    if (hr < 0)
        return hr;

    self->metadata.dimension = 2; // TEX_DIMENSION_TEXTURE1D

    return 0;
}

HRESULT FUN_141d3f510(ScratchImage* self, const Image* images, size_t nImages, bool allow1D)
{
    if (!images || !nImages)
        return 0x80070057; // E_INVALIDARG

    DXGI_FORMAT format = images[0].format;
    size_t width = images[0].width;
    size_t height = images[0].height;

    for (size_t index = 0; index < nImages; ++index)
    {
        if (!images[index].pixels)
            return 0x80004003; // E_POINTER

        if (images[index].format != format || images[index].width != width || images[index].height != height)
        {
            // All images must be the same format, width, and height
            return 0x80004005; // E_FAIL
        }
    }

    HRESULT hr = (height > 1 || !allow1D)
                 ? FUN_141d3f060(self, format, width, height, nImages, 1)
                 : Initialize1D(self, format, width, nImages, 1);

    if (hr < 0)
        return hr;

    for (size_t index = 0; index < nImages; ++index)
    {
        const uint8_t* sptr = reinterpret_cast<const uint8_t*>(images[index].pixels);
        if (!sptr)
            return 0x80004003;

        uint8_t* dptr = reinterpret_cast<uint8_t*>(self->image[index].pixels);
        if (!dptr)
            return 0x80004003;

        for (size_t y = 0; y < height; ++y)
        {
            FUN_141d404c0(dptr, self->image[index].rowPitch, sptr, images[index].rowPitch, format, 0); // TEXP_SCANLINE_NONE
            sptr += images[index].rowPitch;
            dptr += self->image[index].rowPitch;
        }
    }

    return 0;
}
}   // namespace f4m_141d3f510

// @f4 0x141d3f740
namespace f4m_141d3f740 {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::InitializeCubeFromImages in
// DirectXTexImage.cpp: makes a scratch cube map holding copies of 6*n images.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* FUN_140042ee0(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return FUN_140042ee0(size); }
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    uint32_t    dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

HRESULT FUN_141d3f510(ScratchImage* self, const Image* images, size_t nImages, bool allow1D); // ScratchImage::InitializeArrayFromImages

HRESULT FUN_141d3f740(ScratchImage* self, const Image* images, size_t nImages)
{
    if (!images || !nImages)
        return 0x80070057; // E_INVALIDARG

    // A DirectX11 cubemap is just a 2D texture array that is a multiple of 6 for each cube
    if ((nImages % 6) != 0)
        return 0x80070057;

    HRESULT hr = FUN_141d3f510(self, images, nImages, false);
    if (hr < 0)
        return hr;

    self->metadata.miscFlags |= 4; // TEX_MISC_TEXTURECUBE
    return 0;
}
}   // namespace f4m_141d3f740

// @f4 0x141d3f7b0
namespace f4m_141d3f7b0 {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::Initialize3DFromImages in
// DirectXTexImage.cpp: makes a scratch volume texture holding copies of its depth slices.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

void* FUN_140042ee0(size_t size);

struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;

    static void* operator new[](size_t size) { return FUN_140042ee0(size); }
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    uint32_t    dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

HRESULT FUN_141d3f060(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D


void FUN_141d404c0(void* pDestination, size_t outSize, const void* pSource, size_t inSize, DXGI_FORMAT format, uint32_t flags); // _CopyScanline

HRESULT FUN_141d3f1e0(ScratchImage* self, DXGI_FORMAT fmt, size_t width, size_t height, size_t depth, size_t mipLevels); // ScratchImage::Initialize3D

HRESULT FUN_141d3f7b0(ScratchImage* self, const Image* images, size_t depth)
{
    if (!images || !depth)
        return 0x80070057; // E_INVALIDARG

    DXGI_FORMAT format = images[0].format;
    size_t width = images[0].width;
    size_t height = images[0].height;

    for (size_t slice = 0; slice < depth; ++slice)
    {
        if (!images[slice].pixels)
            return 0x80004003; // E_POINTER

        if (images[slice].format != format || images[slice].width != width || images[slice].height != height)
        {
            // All images must be the same format, width, and height
            return 0x80004005; // E_FAIL
        }
    }

    HRESULT hr = FUN_141d3f1e0(self, format, width, height, depth, 1);

    if (hr < 0)
        return hr;

    for (size_t slice = 0; slice < depth; ++slice)
    {
        const uint8_t* sptr = reinterpret_cast<const uint8_t*>(images[slice].pixels);
        if (!sptr)
            return 0x80004003;

        uint8_t* dptr = reinterpret_cast<uint8_t*>(self->image[slice].pixels);
        if (!dptr)
            return 0x80004003;

        for (size_t y = 0; y < height; ++y)
        {
            FUN_141d404c0(dptr, self->image[slice].rowPitch, sptr, images[slice].rowPitch, format, 0); // TEXP_SCANLINE_NONE
            sptr += images[slice].rowPitch;
            dptr += self->image[slice].rowPitch;
        }
    }

    return 0;
}
}   // namespace f4m_141d3f7b0

// @f4 0x141d3f990
namespace f4m_141d3f990 {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::Release in
// DirectXTexImage.cpp: frees a scratch image.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};


extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

static inline void GameFree(void* memory, bool aligned)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, aligned);
}
struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    uint32_t    dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

void FUN_141d3f990(ScratchImage* self)
{
    self->nimages = 0;
    self->size = 0;

    if (self->image)
    {
        GameFree(self->image, false); // delete [] _image
        self->image = 0;
    }

    if (self->memory)
    {
        GameFree(self->memory, true); // _aligned_free
        self->memory = 0;
    }

    memset(&self->metadata, 0, sizeof(self->metadata));
}
}   // namespace f4m_141d3f990

// @f4 0x141d3fa60
namespace f4m_141d3fa60 {
// src: DirectXTex (MIT License, Microsoft Corporation), ScratchImage::GetImage in
// DirectXTexImage.cpp: finds one image by mip level, array item and depth slice.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};


struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;
};

enum TEX_DIMENSION
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

const Image* FUN_141d3fa60(const ScratchImage* self, size_t mip, size_t item, size_t slice)
{
    if (mip >= self->metadata.mipLevels)
        return 0;

    size_t index = 0;

    switch (self->metadata.dimension)
    {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        if (slice > 0)
            return 0;

        if (item >= self->metadata.arraySize)
            return 0;

        index = item * (self->metadata.mipLevels) + mip;
        break;

    case TEX_DIMENSION_TEXTURE3D:
        if (item > 0)
        {
            // No support for arrays of volumes
            return 0;
        }
        else
        {
            size_t d = self->metadata.depth;

            for (size_t level = 0; level < mip; ++level)
            {
                index += d;
                if (d > 1)
                    d >>= 1;
            }

            if (slice >= d)
                return 0;

            index += slice;
        }
        break;

    default:
        return 0;
    }

    return &self->image[index];
}
}   // namespace f4m_141d3fa60

// @f4 0x141d3faf0
namespace f4m_141d3faf0 {
// src: DirectXTex (MIT License, Microsoft Corporation), _DetermineImageArray in
// DirectXTexImage.cpp: counts the images and pixel bytes a texture needs.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};


struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;
};

enum TEX_DIMENSION
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

void FUN_141d38070(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, uint32_t flags); // ComputePitch

void FUN_141d3faf0(const TexMetadata& metadata, uint32_t cpFlags, size_t& nImages, size_t& pixelSize)
{
    size_t totalPixelSize = 0;
    size_t nimages = 0;

    switch (metadata.dimension)
    {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        for (size_t item = 0; item < metadata.arraySize; ++item)
        {
            size_t w = metadata.width;
            size_t h = metadata.height;

            for (size_t level = 0; level < metadata.mipLevels; ++level)
            {
                size_t rowPitch, slicePitch;
                FUN_141d38070(metadata.format, w, h, rowPitch, slicePitch, cpFlags);

                totalPixelSize += slicePitch;
                ++nimages;

                if (h > 1)
                    h >>= 1;
                if (w > 1)
                    w >>= 1;
            }
        }
        break;

    case TEX_DIMENSION_TEXTURE3D:
        {
            size_t w = metadata.width;
            size_t h = metadata.height;
            size_t d = metadata.depth;

            for (size_t level = 0; level < metadata.mipLevels; ++level)
            {
                size_t rowPitch, slicePitch;
                FUN_141d38070(metadata.format, w, h, rowPitch, slicePitch, cpFlags);

                for (size_t slice = 0; slice < d; ++slice)
                {
                    totalPixelSize += slicePitch;
                    ++nimages;
                }

                if (h > 1)
                    h >>= 1;
                if (w > 1)
                    w >>= 1;
                if (d > 1)
                    d >>= 1;
            }
        }
        break;

    default:
        break;
    }

    nImages = nimages;
    pixelSize = totalPixelSize;
}
}   // namespace f4m_141d3faf0

// @f4 0x141d3fc80
namespace f4m_141d3fc80 {
// src: DirectXTex (MIT License, Microsoft Corporation), _SetupImageArray in
// DirectXTexImage.cpp: fills in the image list over one block of pixel memory.

typedef long HRESULT;

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};


struct Image
{
    size_t      width;
    size_t      height;
    DXGI_FORMAT format;
    size_t      rowPitch;
    size_t      slicePitch;
    uint8_t*    pixels;
};

enum TEX_DIMENSION
{
    TEX_DIMENSION_TEXTURE1D = 2,
    TEX_DIMENSION_TEXTURE2D = 3,
    TEX_DIMENSION_TEXTURE3D = 4
};

struct TexMetadata
{
    size_t      width;
    size_t      height;
    size_t      depth;
    size_t      arraySize;
    size_t      mipLevels;
    uint32_t    miscFlags;
    DXGI_FORMAT format;
    TEX_DIMENSION dimension;
};

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

void FUN_141d38070(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, uint32_t flags); // ComputePitch

bool FUN_141d3fc80(uint8_t* pMemory, size_t pixelSize, const TexMetadata& metadata, uint32_t cpFlags, Image* images, size_t nImages)
{
    if (!images)
        return false;

    size_t index = 0;
    uint8_t* pixels = pMemory;
    const uint8_t* pEndBits = pMemory + pixelSize;

    switch (metadata.dimension)
    {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        if (metadata.arraySize == 0 || metadata.mipLevels == 0)
            return false;

        for (size_t item = 0; item < metadata.arraySize; ++item)
        {
            size_t w = metadata.width;
            size_t h = metadata.height;

            for (size_t level = 0; level < metadata.mipLevels; ++level)
            {
                if (index >= nImages)
                    return false;

                size_t rowPitch, slicePitch;
                FUN_141d38070(metadata.format, w, h, rowPitch, slicePitch, cpFlags);

                images[index].width = w;
                images[index].height = h;
                images[index].format = metadata.format;
                images[index].rowPitch = rowPitch;
                images[index].slicePitch = slicePitch;
                images[index].pixels = pixels;
                ++index;

                pixels += slicePitch;
                if (pixels > pEndBits)
                    return false;

                if (h > 1)
                    h >>= 1;

                if (w > 1)
                    w >>= 1;
            }
        }
        return true;

    case TEX_DIMENSION_TEXTURE3D:
        {
            if (metadata.mipLevels == 0 || metadata.depth == 0)
                return false;

            size_t w = metadata.width;
            size_t h = metadata.height;
            size_t d = metadata.depth;

            for (size_t level = 0; level < metadata.mipLevels; ++level)
            {
                size_t rowPitch, slicePitch;
                FUN_141d38070(metadata.format, w, h, rowPitch, slicePitch, cpFlags);

                for (size_t slice = 0; slice < d; ++slice)
                {
                    if (index >= nImages)
                        return false;

                    // all slices of one mip level sit next to each other in memory
                    images[index].width = w;
                    images[index].height = h;
                    images[index].format = metadata.format;
                    images[index].rowPitch = rowPitch;
                    images[index].slicePitch = slicePitch;
                    images[index].pixels = pixels;
                    ++index;

                    pixels += slicePitch;
                    if (pixels > pEndBits)
                        return false;
                }

                if (h > 1)
                    h >>= 1;

                if (w > 1)
                    w >>= 1;

                if (d > 1)
                    d >>= 1;
            }
        }
        return true;

    default:
        return false;
    }
}
}   // namespace f4m_141d3fc80

// @f4 0x141d3ff50
#pragma push_macro("E_INVALIDARG")
#pragma push_macro("E_POINTER")
#pragma push_macro("HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED")
namespace f4m_141d3ff50 {
// src: PC_PDB_2019 0x141d3ff50, DirectXTex (DirectXTexConvert.cpp), DirectX::Convert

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

struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};
typedef _GUID WICPixelFormatGUID;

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
        long Initialize2D(DXGI_FORMAT fmt, unsigned __int64 width, unsigned __int64 height, unsigned __int64 arraySize, unsigned __int64 mipLevels);
        void Release();
        const Image* GetImage(unsigned __int64 mip, unsigned __int64 item, unsigned __int64 slice) const;
    };

    bool IsTypeless(DXGI_FORMAT fmt);
    bool _DXGIToWIC(DXGI_FORMAT format, _GUID& guid);

    inline bool IsValid(DXGI_FORMAT fmt)
    {
        return (static_cast<unsigned __int64>(fmt) >= 1 && static_cast<unsigned __int64>(fmt) <= 99);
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
}

// file-local converters of DirectXTexConvert.cpp
long FUN_141d44f20(const DirectX::Image& srcImage, const WICPixelFormatGUID& pfGUID, const WICPixelFormatGUID& targetGUID, unsigned long filter, float threshold, const DirectX::Image& destImage);   // _ConvertUsingWIC
long FUN_141d450e0(const DirectX::Image& srcImage, const WICPixelFormatGUID& pfGUID, unsigned long filter, float threshold, const DirectX::Image& destImage);   // _ConvertFromWIC
long FUN_141d453b0(const DirectX::Image& srcImage, const WICPixelFormatGUID& targetGUID, unsigned long filter, float threshold, const DirectX::Image& destImage);   // _ConvertToWIC
long FUN_141d45680(const DirectX::Image& srcImage, unsigned long filter, const DirectX::Image& destImage);   // _Convert

namespace DirectX
{
    long Convert(const Image& srcImage, DXGI_FORMAT format, unsigned long filter, float threshold, ScratchImage& image)
    {
        if ((srcImage.format == format) || !IsValid(format))
            return E_INVALIDARG;

        if (!srcImage.pixels)
            return E_POINTER;

        if (IsCompressed(srcImage.format) || IsCompressed(format)
            || IsTypeless(srcImage.format) || IsTypeless(format))
            return HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED;

        if ((srcImage.width > 0xFFFFFFFF) || (srcImage.height > 0xFFFFFFFF))
            return E_INVALIDARG;

        long hr = image.Initialize2D(format, srcImage.width, srcImage.height, 1, 1);
        if (hr < 0)
            return hr;

        const Image* rimage = image.GetImage(0, 0, 0);
        if (!rimage)
        {
            image.Release();
            return E_POINTER;
        }

        WICPixelFormatGUID pfGUID;
        if (_DXGIToWIC(srcImage.format, pfGUID))
        {
            WICPixelFormatGUID targetGUID;
            if (_DXGIToWIC(format, targetGUID))
            {
                // both formats are WIC supported
                hr = FUN_141d44f20(srcImage, pfGUID, targetGUID, filter, threshold, *rimage);
            }
            else
            {
                // only the source format is WIC supported
                hr = FUN_141d450e0(srcImage, pfGUID, filter, threshold, *rimage);
            }
        }
        else
        {
            WICPixelFormatGUID targetGUID;
            if (_DXGIToWIC(format, targetGUID))
            {
                // only the target format is WIC supported
                hr = FUN_141d453b0(srcImage, targetGUID, filter, threshold, *rimage);
            }
            else
            {
                // neither format is WIC supported
                hr = FUN_141d45680(srcImage, filter, *rimage);
            }
        }

        if (hr < 0)
        {
            image.Release();
            return hr;
        }

        return 0;
    }
}
}   // namespace f4m_141d3ff50
#pragma pop_macro("E_INVALIDARG")
#pragma pop_macro("E_POINTER")
#pragma pop_macro("HRESULT_FROM_WIN32_ERROR_NOT_SUPPORTED")
