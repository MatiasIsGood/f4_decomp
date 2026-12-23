// src/f4staging/f4blk_141d30000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <windows.h>
#include <dxgiformat.h>
#include <ole2.h>
#include <wincodec.h>

// @f4 0x141d38070
namespace f4m_141d38070 {
// src: DirectXTex (MIT License, Microsoft Corporation), ComputePitch in
// DirectXTexUtil.cpp: row and slice pitch in bytes for a format and size.

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R8G8_B8G8_UNORM = 68,
    DXGI_FORMAT_G8R8_G8B8_UNORM = 69,
    DXGI_FORMAT_BC1_TYPELESS = 70,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC4_TYPELESS = 79,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_TYPELESS = 94,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

size_t FUN_141d37f80(DXGI_FORMAT fmt); // BitsPerPixel

// same result as std::max (returns a reference to the larger value)
template <class T> static inline const T& MaxOf(const T& a, const T& b)
{
    return (a < b) ? b : a;
}

static inline bool IsCompressed(DXGI_FORMAT fmt)
{
    switch (fmt)
    {
    case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77:
    case 78: case 79: case 80: case 81: case 82: case 83: case 84:
    case 94: case 95: case 96: case 97: case 98: case 99:
        return true;
    default:
        return false;
    }
}

static inline bool IsPacked(DXGI_FORMAT fmt)
{
    return ((fmt == DXGI_FORMAT_R8G8_B8G8_UNORM) || (fmt == DXGI_FORMAT_G8R8_G8B8_UNORM));
}

void FUN_141d38070(DXGI_FORMAT fmt, size_t width, size_t height, size_t& rowPitch, size_t& slicePitch, uint32_t flags)
{
    if (IsCompressed(fmt))
    {
        size_t bpb = (fmt == DXGI_FORMAT_BC1_TYPELESS
                     || fmt == DXGI_FORMAT_BC1_UNORM
                     || fmt == DXGI_FORMAT_BC1_UNORM_SRGB
                     || fmt == DXGI_FORMAT_BC4_TYPELESS
                     || fmt == DXGI_FORMAT_BC4_UNORM
                     || fmt == DXGI_FORMAT_BC4_SNORM) ? 8 : 16;
        size_t nbw = MaxOf<size_t>(1, (width + 3) / 4);
        size_t nbh = MaxOf<size_t>(1, (height + 3) / 4);
        rowPitch = nbw * bpb;

        slicePitch = rowPitch * nbh;
    }
    else if (IsPacked(fmt))
    {
        rowPitch = ((width + 1) >> 1) * 4;

        slicePitch = rowPitch * height;
    }
    else
    {
        size_t bpp;

        if (flags & 0x10000)      // CP_FLAGS_24BPP
            bpp = 24;
        else if (flags & 0x20000) // CP_FLAGS_16BPP
            bpp = 16;
        else if (flags & 0x40000) // CP_FLAGS_8BPP
            bpp = 8;
        else
            bpp = FUN_141d37f80(fmt);

        if (flags & 1) // CP_FLAGS_LEGACY_DWORD
        {
            // pitch rounded to DWORDs, as some legacy DDS files expect
            rowPitch = ((width * bpp + 31) / 32) * sizeof(uint32_t);
            slicePitch = rowPitch * height;
        }
        else
        {
            rowPitch = (width * bpp + 7) / 8;
            slicePitch = rowPitch * height;
        }
    }
}
}   // namespace f4m_141d38070

// @f4 0x141d381f0
namespace f4m_141d381f0 {
// src: DirectXTex (MIT License, Microsoft Corporation), MakeSRGB in
// DirectXTexUtil.cpp: the sRGB twin of a DXGI format (or the format itself).

enum DXGI_FORMAT
{
    DXGI_FORMAT_R8G8B8A8_UNORM = 28,
    DXGI_FORMAT_R8G8B8A8_UNORM_SRGB = 29,
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC2_UNORM_SRGB = 75,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC3_UNORM_SRGB = 78,
    DXGI_FORMAT_B8G8R8A8_UNORM = 87,
    DXGI_FORMAT_B8G8R8X8_UNORM = 88,
    DXGI_FORMAT_B8G8R8A8_UNORM_SRGB = 91,
    DXGI_FORMAT_B8G8R8X8_UNORM_SRGB = 93,
    DXGI_FORMAT_BC7_UNORM = 98,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
};

DXGI_FORMAT FUN_141d381f0(DXGI_FORMAT fmt)
{
    switch (fmt)
    {
    case DXGI_FORMAT_R8G8B8A8_UNORM:
        return DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;

    case DXGI_FORMAT_BC1_UNORM:
        return DXGI_FORMAT_BC1_UNORM_SRGB;

    case DXGI_FORMAT_BC2_UNORM:
        return DXGI_FORMAT_BC2_UNORM_SRGB;

    case DXGI_FORMAT_BC3_UNORM:
        return DXGI_FORMAT_BC3_UNORM_SRGB;

    case DXGI_FORMAT_B8G8R8A8_UNORM:
        return DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;

    case DXGI_FORMAT_B8G8R8X8_UNORM:
        return DXGI_FORMAT_B8G8R8X8_UNORM_SRGB;

    case DXGI_FORMAT_BC7_UNORM:
        return DXGI_FORMAT_BC7_UNORM_SRGB;

    default:
        return fmt;
    }
}
}   // namespace f4m_141d381f0

// @f4 0x141d382c0
namespace f4m_141d382c0 {
// src: DirectXTex (MIT License, Microsoft Corporation), TexMetadata::ComputeIndex in
// DirectXTexUtil.cpp: position of one image in the image list, or -1.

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

struct TexMetadata
{
    size_t        width;
    size_t        height;
    size_t        depth;
    size_t        arraySize;
    size_t        mipLevels;
    uint32_t      miscFlags;
    DXGI_FORMAT   format;
    TEX_DIMENSION dimension;
};

size_t FUN_141d382c0(const TexMetadata* self, size_t mip, size_t item, size_t slice)
{
    if (mip >= self->mipLevels)
        return size_t(-1);

    switch (self->dimension)
    {
    case TEX_DIMENSION_TEXTURE1D:
    case TEX_DIMENSION_TEXTURE2D:
        if (slice > 0)
            return size_t(-1);

        if (item >= self->arraySize)
            return size_t(-1);

        return (item * (self->mipLevels) + mip);

    case TEX_DIMENSION_TEXTURE3D:
        if (item > 0)
        {
            // No support for arrays of volumes
            return size_t(-1);
        }
        else
        {
            size_t index = 0;
            size_t d = self->depth;

            for (size_t level = 0; level < mip; ++level)
            {
                index += d;
                if (d > 1)
                    d >>= 1;
            }

            if (slice >= d)
                return size_t(-1);

            index += slice;

            return index;
        }
        break;

    default:
        return size_t(-1);
    }
}
}   // namespace f4m_141d382c0

// @f4 0x141d38330
namespace f4m_141d38330 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AlignedBuffer
{
    void* data;
    size_t size;

    int32_t FUN_141d38330(size_t bytes);
};

void FUN_141d383d0(AlignedBuffer* buffer);

int32_t AlignedBuffer::FUN_141d38330(size_t bytes)
{
    const int32_t invalidArgument = static_cast<int32_t>(0x80070057u);
    const int32_t outOfMemory = static_cast<int32_t>(0x8007000eu);
    if (!bytes)
        return invalidArgument;

    FUN_141d383d0(this);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    data = FUN_141b0efd0(&DAT_1438cc980, bytes, 16, true);
    if (!data)
    {
        FUN_141d383d0(this);
        return outOfMemory;
    }

    size = bytes;
    return 0;
}
}   // namespace f4m_141d38330

// @f4 0x141d383d0
namespace f4m_141d383d0 {
// src: DirectXTex (MIT License, Microsoft Corporation), Blob::Release in
// DirectXTexUtil.cpp: frees a memory blob.

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

// _aligned_free through the game's memory manager
static inline void AlignedFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, true);
}

struct Blob
{
    void*  buffer;
    size_t size;
};

void FUN_141d383d0(Blob* self)
{
    if (self->buffer)
    {
        AlignedFree(self->buffer);
        self->buffer = 0;
    }

    self->size = 0;
}
}   // namespace f4m_141d383d0

// @f4 0x141d38440
namespace f4m_141d38440 {
// src: DirectXTex (MIT License, Microsoft Corporation), _GetWICCodec in
// DirectXTexWIC.cpp: the WIC container GUID for a codec number.

struct GUID
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
};

extern "C" const GUID DAT_142e38e08; // GUID_ContainerFormatBmp
extern "C" const GUID DAT_142e38e38; // GUID_ContainerFormatJpeg
extern "C" const GUID DAT_142e38e18; // GUID_ContainerFormatPng
extern "C" const GUID DAT_142e38e48; // GUID_ContainerFormatTiff
extern "C" const GUID DAT_142e38e58; // GUID_ContainerFormatGif
extern "C" const GUID DAT_142e38e68; // GUID_ContainerFormatWmp
extern "C" const GUID DAT_142e38e28; // GUID_ContainerFormatIco
extern "C" const GUID DAT_142e39278; // GUID_NULL

enum WICCodecs
{
    WIC_CODEC_BMP = 1,
    WIC_CODEC_JPEG,
    WIC_CODEC_PNG,
    WIC_CODEC_TIFF,
    WIC_CODEC_GIF,
    WIC_CODEC_WMP,
    WIC_CODEC_ICO
};

const GUID& FUN_141d38440(WICCodecs codec)
{
    switch (codec)
    {
    case WIC_CODEC_BMP:  return DAT_142e38e08;
    case WIC_CODEC_JPEG: return DAT_142e38e38;
    case WIC_CODEC_PNG:  return DAT_142e38e18;
    case WIC_CODEC_TIFF: return DAT_142e38e48;
    case WIC_CODEC_GIF:  return DAT_142e38e58;
    case WIC_CODEC_WMP:  return DAT_142e38e68;
    case WIC_CODEC_ICO:  return DAT_142e38e28;
    default:             return DAT_142e39278;
    }
}
}   // namespace f4m_141d38440

// @f4 0x141d384d0
namespace f4m_141d384d0 {
// src: DirectXTex (MIT License, Microsoft Corporation), _WICToDXGI in
// DirectXTexUtil.cpp: the DXGI format for a WIC pixel format GUID.

struct GUID
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
};

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

struct WICTranslate
{
    GUID        wic;
    DXGI_FORMAT format;
};

extern WICTranslate DAT_143850d30[17]; // g_WICFormats

DXGI_FORMAT FUN_141d384d0(const GUID& guid)
{
    for (size_t i = 0; i < 17; ++i)
    {
        if (memcmp(&DAT_143850d30[i].wic, &guid, sizeof(GUID)) == 0)
            return DAT_143850d30[i].format;
    }

    return DXGI_FORMAT_UNKNOWN;
}
}   // namespace f4m_141d384d0

// @f4 0x141d38520
#pragma push_macro("NDEBUG")
namespace f4m_141d38520 {
#define NDEBUG 1

struct WICTranslate
{
    GUID        wic;
    DXGI_FORMAT format;
};

extern "C" WICTranslate DAT_143850d30[17];
extern "C" const uint64_t DAT_142e39068[2];
extern "C" const uint64_t DAT_142e39058[2];
extern "C" const uint64_t DAT_142e38ff8[2];
extern "C" const uint64_t DAT_142e39038[2];
extern "C" const uint64_t DAT_142e39028[2];
extern "C" const uint64_t DAT_142e39278[2];

namespace DirectX
{
    // src: PC_PDB_2019 0x141d38520
    bool _DXGIToWIC( DXGI_FORMAT format, GUID& guid )
    {
        for( size_t i=0; i < 17; ++i )
        {
            if ( DAT_143850d30[i].format == format )
            {
                uint64_t* dst = (uint64_t*)&guid;
                const uint64_t* src = (const uint64_t*)&DAT_143850d30[i].wic;
                dst[0] = src[0];
                dst[1] = src[1];
                return true;
            }
        }

        switch( format )
        {
        case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = DAT_142e39068[0];
                dst[1] = DAT_142e39068[1];
            }
            return true;

        case DXGI_FORMAT_D32_FLOAT:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = DAT_142e39058[0];
                dst[1] = DAT_142e39058[1];
            }
            return true;

        case DXGI_FORMAT_D16_UNORM:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = DAT_142e38ff8[0];
                dst[1] = DAT_142e38ff8[1];
            }
            return true;

        case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = DAT_142e39038[0];
                dst[1] = DAT_142e39038[1];
            }
            return true;

        case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
            {
                uint64_t* dst = (uint64_t*)&guid;
                dst[0] = DAT_142e39028[0];
                dst[1] = DAT_142e39028[1];
            }
            return true;

        default:
            break;
        }

        {
            uint64_t* dst = (uint64_t*)&guid;
            dst[0] = DAT_142e39278[0];
            dst[1] = DAT_142e39278[1];
        }
        return false;
    }
}
}   // namespace f4m_141d38520
#pragma pop_macro("NDEBUG")

// @f4 0x141d38620
#pragma push_macro("NDEBUG")
#pragma push_macro("NOMINMAX")
namespace f4m_141d38620 {
#define NDEBUG 1
#define NOMINMAX

template<class T> class ScopedObject
{
public:
    explicit ScopedObject( T *p = 0 ) : _pointer(p) {}
    ~ScopedObject()
    {
        if ( _pointer )
        {
            _pointer->Release();
            _pointer = nullptr;
        }
    }

    bool IsNull() const { return (!_pointer); }

    T& operator*() { return *_pointer; }
    T* operator->() { return _pointer; }
    T** operator&() { return &_pointer; }

    T* Get() const { return _pointer; }

private:
    ScopedObject(const ScopedObject&);
    ScopedObject& operator=(const ScopedObject&);

    T* _pointer;
};

extern "C" IWICImagingFactory* DAT_146542b88;
extern "C" const GUID DAT_142e38cc8;
extern "C" const GUID DAT_142e39418;
extern "C" const GUID DAT_142e39408;

namespace DirectX
{
    inline IWICImagingFactory* _GetWIC()
    {
        if ( DAT_146542b88 )
            return DAT_146542b88;

        HRESULT hr = CoCreateInstance( DAT_142e38cc8, nullptr, CLSCTX_INPROC_SERVER, DAT_142e39418, (LPVOID*)&DAT_146542b88 );

        if ( FAILED(hr) )
        {
            DAT_146542b88 = nullptr;
            return nullptr;
        }

        return DAT_146542b88;
    }

    // src: PC_PDB_2019 0x141d38620
    size_t _WICBitsPerPixel( REFGUID targetGuid )
    {
        IWICImagingFactory* pWIC = _GetWIC();
        if ( !pWIC )
            return 0;

        ScopedObject<IWICComponentInfo> cinfo;
        if ( FAILED( pWIC->CreateComponentInfo( targetGuid, &cinfo ) ) )
            return 0;

        WICComponentType type;
        if ( FAILED( cinfo->GetComponentType( &type ) ) )
            return 0;

        if ( type != WICPixelFormat )
            return 0;

        ScopedObject<IWICPixelFormatInfo> pfinfo;
        if ( FAILED( cinfo->QueryInterface( DAT_142e39408, reinterpret_cast<void**>( &pfinfo ) ) ) )
            return 0;

        UINT bpp;
        if ( FAILED( pfinfo->GetBitsPerPixel( &bpp ) ) )
            return 0;

        return bpp;
    }
}
}   // namespace f4m_141d38620
#pragma pop_macro("NDEBUG")
#pragma pop_macro("NOMINMAX")

// @f4 0x141d38740
namespace f4m_141d38740 {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), _GetWIC in
// DirectXTexUtil.cpp: returns the shared WIC imaging factory, creating it on first use.

struct GUID
{
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t  Data4[8];
};

extern "C" __declspec(dllimport) long __stdcall CoCreateInstance(const GUID& rclsid, void* outer,
    unsigned long context, const GUID& riid, void** object);

struct IWICImagingFactory;

extern const GUID DAT_142e38cc8; // CLSID_WICImagingFactory
extern const GUID DAT_142e39418; // IID_IWICImagingFactory
extern IWICImagingFactory* DAT_146542b88;

IWICImagingFactory* FUN_141d38740()
{
    if (DAT_146542b88)
        return DAT_146542b88;

    long hr = CoCreateInstance(DAT_142e38cc8, 0, 1 /* CLSCTX_INPROC_SERVER */, DAT_142e39418,
        (void**)&DAT_146542b88);
    if (hr < 0)
    {
        DAT_146542b88 = 0;
        return 0;
    }

    return DAT_146542b88;
}
}   // namespace f4m_141d38740

// @f4 0x141d387d0
namespace f4m_141d387d0 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectHolder
{
    VirtualObject* object;
};

void FUN_141d387d0(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        object->unknown010();
        holder->object = NULL;
    }
}
}   // namespace f4m_141d387d0

// @f4 0x141d38800
namespace f4m_141d38800 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void FUN_141d38800(Virtual3** apObject)
{
	if (*apObject)
	{
		(*apObject)->F2();
		*apObject = 0;
	}
}
}   // namespace f4m_141d38800

// @f4 0x141d388a0
namespace f4m_141d388a0 {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), GetMetadataFromDDSMemory
// in DirectXTexDDS.cpp: checks the arguments, then decodes the DDS header with no conversion flags.

struct TexMetadata;

// _DecodeDDSHeader
long FUN_141d39dd0(const void* source, uint64_t size, uint32_t flags, TexMetadata* metadata, uint32_t* convFlags);

long FUN_141d388a0(const void* source, uint64_t size, uint32_t flags, TexMetadata* metadata)
{
    if (!source || size == 0)
        return 0x80070057; // E_INVALIDARG

    return FUN_141d39dd0(source, size, flags, metadata, 0);
}
}   // namespace f4m_141d388a0

// @f4 0x141d38a30
namespace f4m_141d38a30 {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), LoadFromDDSMemory
// in DirectXTexDDS.cpp: decodes a DDS file held in memory into a scratch image.

typedef long HRESULT;

struct Image;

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

struct ScratchImage
{
    size_t      nimages;
    size_t      size;
    TexMetadata metadata;
    Image*      image;
    uint8_t*    memory;
};

void FUN_141d3f990(ScratchImage* images);                             // ScratchImage::Release
HRESULT FUN_141d3ed90(ScratchImage* images, const TexMetadata& mdata); // ScratchImage::Initialize
HRESULT FUN_141d39dd0(const void* source, size_t size, uint32_t flags, TexMetadata& metadata, uint32_t* convFlags); // _DecodeDDSHeader
HRESULT FUN_141d3a6f0(const void* pixels, size_t size, const TexMetadata& metadata, uint32_t cpFlags,
    uint32_t convFlags, const uint32_t* pal8, const ScratchImage& image); // _CopyImage

HRESULT FUN_141d38a30(const void* pSource, size_t size, uint32_t flags, TexMetadata* metadata, ScratchImage& image)
{
    if (!pSource || size == 0)
        return 0x80070057; // E_INVALIDARG

    FUN_141d3f990(&image);

    uint32_t convFlagsOut = 0;
    TexMetadata mdata;
    HRESULT hr = FUN_141d39dd0(pSource, size, flags, mdata, &convFlagsOut);
    if (hr < 0)
        return hr;
    uint32_t convFlags = convFlagsOut;

    size_t offset = sizeof(uint32_t) + 124; // magic + DDS_HEADER
    if (convFlags & 0x10000) // CONV_FLAGS_DX10
        offset += 20;        // DDS_HEADER_DXT10

    const uint32_t* pal8 = 0;
    if (convFlags & 0x8) // CONV_FLAGS_PAL8
    {
        pal8 = reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(pSource) + offset);
        offset += (256 * sizeof(uint32_t));
        if (size < offset)
            return 0x80004005; // E_FAIL
    }

    hr = FUN_141d3ed90(&image, mdata);
    if (hr < 0)
        return hr;

    const void* pPixels = reinterpret_cast<const uint8_t*>(pSource) + offset;
    hr = FUN_141d3a6f0(pPixels, size - offset, mdata, (flags & 0x1 /* DDS_FLAGS_LEGACY_DWORD */) ? 0x1 : 0,
        convFlags, pal8, image);
    if (hr < 0)
    {
        FUN_141d3f990(&image);
        return hr;
    }
    if (metadata)
        memcpy(metadata, &mdata, sizeof(TexMetadata));

    return 0;
}
}   // namespace f4m_141d38a30
