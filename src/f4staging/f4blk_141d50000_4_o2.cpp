// src/f4staging/f4blk_141d50000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include "MemoryManager.h"
#include <stdexcept>
#include <xmmintrin.h>

// @f4 0x141d54020
namespace f4m_141d54020 {
namespace std {
    __declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char* message);
}

// A three-pointer view of the vector's storage. Each element occupies 48 bytes.
struct ElementVector {
    char* first;       // +0x00
    char* last;        // +0x08
    char* storageEnd;  // +0x10
};

void* FUN_141d53e20(ElementVector* self, size_t count);
void FUN_141d53eb0(ElementVector* self, void* fresh);

// FUN_141d54020: reserve room for `count` additional elements when the current
// capacity is too small, then grow through the two helper routines.
// src: reasoned name from the MSVC std::vector<T>::reserve shape (max_size magic
// and the "vector<T> too long" length check).
void FUN_141d54020(ElementVector* self, size_t count)
{
    ptrdiff_t availableBytes = self->storageEnd - self->last;
    size_t available = (size_t)(availableBytes / (ptrdiff_t)48);
    if (available >= count)
        return;

    ptrdiff_t usedBytes = self->last - self->first;
    size_t used = (size_t)(usedBytes / (ptrdiff_t)48);
    if (0x555555555555555ULL - used < count)
        std::_Xlength_error("vector<T> too long");

    void* fresh = FUN_141d53e20(self, used + count);
    FUN_141d53eb0(self, fresh);
}
}   // namespace f4m_141d54020

// @f4 0x141d540c0
namespace f4m_141d540c0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_141d540c0(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_141d540c0

// @f4 0x141d54160
namespace f4m_141d54160 {
// FUN_141d54160: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_141d54160()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_141d54160

// @f4 0x141d54180
namespace f4m_141d54180 {
// FUN_141d54180: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_141d54180 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_141d54180(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_141d54180 {
    Item_141d54180* FUN_141d54180(size_t a_count);
};

Item_141d54180* Allocator_141d54180::FUN_141d54180(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_141d54180) < a_count ||
               (block = HeapAllocate_141d54180(a_count * sizeof(Item_141d54180))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_141d54180*>(block);
}
}   // namespace f4m_141d54180

// @f4 0x141d541f0
namespace f4m_141d541f0 {
// FUN_141d541f0: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_141d541f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_141d541f0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_141d541f0 {
    Item_141d541f0* FUN_141d541f0(size_t a_count);
};

Item_141d541f0* Allocator_141d541f0::FUN_141d541f0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_141d541f0) < a_count ||
               (block = HeapAllocate_141d541f0(a_count * sizeof(Item_141d541f0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_141d541f0*>(block);
}
}   // namespace f4m_141d541f0

// @f4 0x141d54290
namespace f4m_141d54290 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d54290(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d54290

// @f4 0x141d542d0
namespace f4m_141d542d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d542d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d542d0

// @f4 0x141d54350
namespace f4m_141d54350 {
extern "C" void FUN_141d54020(void* self, uint32_t count);

struct Elem_141d54350 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
};

struct Cls_141d54350 {
    Elem_141d54350* begin;
    Elem_141d54350* end;
    Elem_141d54350* capacityEnd;
};

extern "C" void FUN_141d54350(Cls_141d54350* self, Elem_141d54350* pos)
{
    Elem_141d54350* end = self->end;
    if (pos < end && self->begin <= pos) {
        int64_t diff = reinterpret_cast<int64_t>(pos) - reinterpret_cast<int64_t>(self->begin);
        int64_t idx = diff / 0x30;
        if (end == self->capacityEnd) {
            FUN_141d54020(self, 1);
        }
        Elem_141d54350* dst = self->end;
        Elem_141d54350* src = self->begin + idx;
        if (dst != nullptr) {
            dst->f00 = src->f00;
            dst->f08 = src->f08;
            dst->f10 = src->f10;
            dst->f18 = src->f18;
            dst->f20 = src->f20;
            dst->f28 = src->f28;
        }
        self->end = reinterpret_cast<Elem_141d54350*>(reinterpret_cast<uint8_t*>(self->end) + 0x30);
        return;
    }
    if (end == self->capacityEnd) {
        FUN_141d54020(self, 1);
    }
    Elem_141d54350* dst = self->end;
    if (dst != nullptr) {
        dst->f00 = pos->f00;
        dst->f08 = pos->f08;
        dst->f10 = pos->f10;
        dst->f18 = pos->f18;
        dst->f20 = pos->f20;
        dst->f28 = pos->f28;
    }
    self->end = reinterpret_cast<Elem_141d54350*>(reinterpret_cast<uint8_t*>(self->end) + 0x30);
}
}   // namespace f4m_141d54350

// @f4 0x141d54460
namespace f4m_141d54460 {
// src: reasoned (a 48-byte element)
struct Element_141d54460
{
    uint64_t q[6];
};

// src: reasoned (VS2012 std::vector layout)
struct Vector_141d54460
{
    void FUN_141d54460(size_t count);
    void FUN_141d53eb0(size_t count); // _Reallocate

    Element_141d54460* first; // 0x00
    Element_141d54460* last;  // 0x08
    Element_141d54460* end;   // 0x10
};

// reserve(count).
void Vector_141d54460::FUN_141d54460(size_t count)
{
    if ((size_t)(end - first) < count)
    {
        if (count > (size_t)-1 / sizeof(Element_141d54460))
            std::_Xlength_error("vector<T> too long");
        FUN_141d53eb0(count);
    }
}
}   // namespace f4m_141d54460

// @f4 0x141d544f0
namespace f4m_141d544f0 {
// src: DirectXTex (MIT License, Microsoft Corporation), Compress in
// DirectXTexCompress.cpp: block-compresses one image.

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

bool        FUN_141d45980(DXGI_FORMAT fmt);                              // IsTypeless
void        FUN_141d3f990(ScratchImage* images);                         // ScratchImage::Release
HRESULT     FUN_141d3f060(ScratchImage* images, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D
const Image* FUN_141d3fa60(const ScratchImage* images, size_t mip, size_t item, size_t slice); // ScratchImage::GetImage
HRESULT     FUN_141d54bb0(const Image& image, const Image& result, uint32_t bcflags, float alphaRef, bool degenerate); // _CompressBC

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

HRESULT FUN_141d544f0(const Image& srcImage, DXGI_FORMAT format, uint32_t compress, float alphaRef, ScratchImage& image)
{
    if (IsCompressed(srcImage.format) || !IsCompressed(format) || FUN_141d45980(format))
        return 0x80070057; // E_INVALIDARG

    // Image size must be a multiple of 4 (degenerate cases for mipmaps are allowed)
    bool degenerate = false;

    size_t width = srcImage.width;
    if ((width % 4) != 0)
    {
        if (width != 1 && width != 2)
            return 0x80070057;

        degenerate = true;
    }

    size_t height = srcImage.height;
    if ((height % 4) != 0)
    {
        if (height != 1 && height != 2)
            return 0x80070057;

        degenerate = true;
    }

    // Create compressed image
    HRESULT hr = FUN_141d3f060(&image, format, width, height, 1, 1);
    if (hr < 0)
        return hr;

    const Image* img = FUN_141d3fa60(&image, 0, 0, 0);
    if (!img)
    {
        FUN_141d3f990(&image);
        return 0x80004003; // E_POINTER
    }

    // Compress single image
    if ((compress & 0x10000000) && !degenerate) // TEX_COMPRESS_PARALLEL
    {
        return 0x80004001; // E_NOTIMPL (built without OpenMP)
    }
    else
    {
        // _GetBCFlags: dither RGB, dither alpha, uniform
        hr = FUN_141d54bb0(srcImage, *img, compress & 0x70000, alphaRef, degenerate);
    }

    if (hr < 0)
        FUN_141d3f990(&image);

    return hr;
}
}   // namespace f4m_141d544f0

// @f4 0x141d54650
namespace f4m_141d54650 {
// src: DirectXTex (MIT License, Microsoft Corporation), Compress in
// DirectXTexCompress.cpp: block-compresses an array of images.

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

bool        FUN_141d45980(DXGI_FORMAT fmt);                              // IsTypeless
void        FUN_141d3f990(ScratchImage* images);                         // ScratchImage::Release
HRESULT     FUN_141d3ed90(ScratchImage* images, const TexMetadata* mdata); // ScratchImage::Initialize
HRESULT     FUN_141d54bb0(const Image& image, const Image& result, uint32_t bcflags, float alphaRef, bool degenerate); // _CompressBC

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

HRESULT FUN_141d54650(const Image* srcImages, size_t nimages, const TexMetadata& metadata,
                      DXGI_FORMAT format, uint32_t compress, float alphaRef, ScratchImage& cImages)
{
    if (!srcImages || !nimages)
        return 0x80070057; // E_INVALIDARG

    if (!IsCompressed(format) || FUN_141d45980(format))
        return 0x80070057;

    // Image size must be a multiple of 4 (degenerate cases for mipmaps are allowed)
    size_t width = srcImages[0].width;
    if ((width % 4) != 0)
    {
        if (width != 1 && width != 2)
            return 0x80070057;
    }

    size_t height = srcImages[0].height;
    if ((height % 4) != 0)
    {
        if (height != 1 && height != 2)
            return 0x80070057;
    }

    FUN_141d3f990(&cImages);

    TexMetadata mdata2 = metadata;
    mdata2.format = format;
    HRESULT hr = FUN_141d3ed90(&cImages, &mdata2);
    if (hr < 0)
        return hr;

    if (nimages != cImages.nimages)
    {
        FUN_141d3f990(&cImages);
        return 0x80004005; // E_FAIL
    }

    const Image* dest = cImages.image;
    if (!dest)
    {
        FUN_141d3f990(&cImages);
        return 0x80004003; // E_POINTER
    }

    for (size_t index = 0; index < nimages; ++index)
    {
        const Image& src = srcImages[index];

        height = src.height;
        width = src.width;
        if (width != dest[index].width || height != dest[index].height)
        {
            FUN_141d3f990(&cImages);
            return 0x80004005;
        }

        bool degenerate = ((height < 4) || (width < 4)) != 0;

        if ((compress & 0x10000000) && !degenerate) // TEX_COMPRESS_PARALLEL
        {
            return 0x80004001; // E_NOTIMPL (built without OpenMP)
        }
        else
        {
            // _GetBCFlags: dither RGB, dither alpha, uniform
            hr = FUN_141d54bb0(src, dest[index], compress & 0x70000, alphaRef, degenerate);
            if (hr < 0)
            {
                FUN_141d3f990(&cImages);
                return hr;
            }
        }
    }

    return 0;
}
}   // namespace f4m_141d54650

// @f4 0x141d548b0
namespace f4m_141d548b0 {
// src: DirectXTex (MIT License, Microsoft Corporation), Decompress in
// DirectXTexCompress.cpp: decodes one block-compressed image.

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

bool        FUN_141d45980(DXGI_FORMAT fmt);                              // IsTypeless
DXGI_FORMAT FUN_141d55040(DXGI_FORMAT fmt);                              // _DefaultDecompress
void        FUN_141d3f990(ScratchImage* images);                         // ScratchImage::Release
HRESULT     FUN_141d3f060(ScratchImage* images, DXGI_FORMAT fmt, size_t width, size_t height, size_t arraySize, size_t mipLevels); // ScratchImage::Initialize2D
const Image* FUN_141d3fa60(const ScratchImage* images, size_t mip, size_t item, size_t slice); // ScratchImage::GetImage
HRESULT     FUN_141d550e0(const Image& cImage, const Image& result);     // _DecompressBC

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

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

HRESULT FUN_141d548b0(const Image& cImage, DXGI_FORMAT format, ScratchImage& image)
{
    if (IsCompressed(format) || FUN_141d45980(format))
        return 0x80070057; // E_INVALIDARG

    if (format == DXGI_FORMAT_UNKNOWN)
    {
        // Pick a default decompressed format based on BC input format
        format = FUN_141d55040(cImage.format);
        if (format == DXGI_FORMAT_UNKNOWN)
            return 0x80070057;
    }
    else
    {
        if (!IsCompressed(cImage.format) || !IsValid(format))
            return 0x80070057;
    }

    // Create decompressed image
    HRESULT hr = FUN_141d3f060(&image, format, cImage.width, cImage.height, 1, 1);
    if (hr < 0)
        return hr;

    const Image* img = FUN_141d3fa60(&image, 0, 0, 0);
    if (!img)
    {
        FUN_141d3f990(&image);
        return 0x80004003; // E_POINTER
    }

    // Decompress single image
    hr = FUN_141d550e0(cImage, *img);
    if (hr < 0)
        FUN_141d3f990(&image);

    return hr;
}
}   // namespace f4m_141d548b0

// @f4 0x141d549b0
namespace f4m_141d549b0 {
// src: DirectXTex (MIT License, Microsoft Corporation), Decompress in
// DirectXTexCompress.cpp: decodes an array of block-compressed images.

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

bool        FUN_141d45980(DXGI_FORMAT fmt);                              // IsTypeless
DXGI_FORMAT FUN_141d55040(DXGI_FORMAT fmt);                              // _DefaultDecompress
void        FUN_141d3f990(ScratchImage* images);                         // ScratchImage::Release
HRESULT     FUN_141d3ed90(ScratchImage* images, const TexMetadata* mdata); // ScratchImage::Initialize
HRESULT     FUN_141d550e0(const Image& cImage, const Image& result);     // _DecompressBC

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

static inline bool IsValid(DXGI_FORMAT fmt)
{
    return (static_cast<size_t>(fmt) >= 1 && static_cast<size_t>(fmt) <= 99);
}

HRESULT FUN_141d549b0(const Image* cImages, size_t nimages, const TexMetadata& metadata,
                      DXGI_FORMAT format, ScratchImage& images)
{
    if (!cImages || !nimages)
        return 0x80070057; // E_INVALIDARG

    if (IsCompressed(format) || FUN_141d45980(format))
        return 0x80070057;

    if (format == DXGI_FORMAT_UNKNOWN)
    {
        format = FUN_141d55040(cImages[0].format);
        if (format == DXGI_FORMAT_UNKNOWN)
            return 0x80004005; // E_FAIL
    }
    else
    {
        if (!IsValid(format))
            return 0x80070057;
    }

    FUN_141d3f990(&images);

    TexMetadata mdata2 = metadata;
    mdata2.format = format;
    HRESULT hr = FUN_141d3ed90(&images, &mdata2);
    if (hr < 0)
        return hr;

    if (nimages != images.nimages)
    {
        FUN_141d3f990(&images);
        return 0x80004005;
    }

    const Image* dest = images.image;
    if (!dest)
    {
        FUN_141d3f990(&images);
        return 0x80004003; // E_POINTER
    }

    for (size_t index = 0; index < nimages; ++index)
    {
        const Image& src = cImages[index];
        if (!IsCompressed(src.format))
        {
            FUN_141d3f990(&images);
            return 0x80004005;
        }

        if (src.width != dest[index].width || src.height != dest[index].height)
        {
            FUN_141d3f990(&images);
            return 0x80004005;
        }

        hr = FUN_141d550e0(src, dest[index]);
        if (hr < 0)
        {
            FUN_141d3f990(&images);
            return hr;
        }
    }

    return 0;
}
}   // namespace f4m_141d549b0

// @f4 0x141d54bb0
namespace f4m_141d54bb0 {
// Block-compresses one image into a BC1-BC7 destination image, four rows of pixels at a time.

typedef int32_t HRESULT;
typedef __m128 XMVECTOR;

enum DXGI_FORMAT
{
    DXGI_FORMAT_BC1_UNORM = 71,
    DXGI_FORMAT_BC1_UNORM_SRGB = 72,
    DXGI_FORMAT_BC2_UNORM = 74,
    DXGI_FORMAT_BC2_UNORM_SRGB = 75,
    DXGI_FORMAT_BC3_UNORM = 77,
    DXGI_FORMAT_BC3_UNORM_SRGB = 78,
    DXGI_FORMAT_BC4_UNORM = 80,
    DXGI_FORMAT_BC4_SNORM = 81,
    DXGI_FORMAT_BC5_UNORM = 83,
    DXGI_FORMAT_BC5_SNORM = 84,
    DXGI_FORMAT_BC6H_UF16 = 95,
    DXGI_FORMAT_BC6H_SF16 = 96,
    DXGI_FORMAT_BC7_UNORM = 98,
    DXGI_FORMAT_BC7_UNORM_SRGB = 99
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

typedef void (*BC_ENCODE)(uint8_t* block, const XMVECTOR* colors, uint32_t flags);

size_t FUN_141d37f80(DXGI_FORMAT format);
bool FUN_141d40d30(XMVECTOR* destination, size_t count, const void* source, size_t size, DXGI_FORMAT format);
void FUN_141d44810(XMVECTOR* pixels, size_t count, DXGI_FORMAT outFormat, DXGI_FORMAT inFormat, uint32_t flags);
void FUN_141d559b0(uint8_t* block, const XMVECTOR* colors, float alphaRef, uint32_t flags);

void FUN_141d55b70(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void FUN_141d56290(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void FUN_141d59670(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void FUN_141d596c0(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void FUN_141d59710(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void FUN_141d597b0(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void DAT_141d62a00(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void DAT_141d62a10(uint8_t* block, const XMVECTOR* colors, uint32_t flags);
void DAT_141d62a20(uint8_t* block, const XMVECTOR* colors, uint32_t flags);

static const HRESULT kResultOk = 0;
static const HRESULT kResultFail = (HRESULT)0x80004005;
static const HRESULT kResultPointer = (HRESULT)0x80004003;
static const HRESULT kResultNotSupported = (HRESULT)0x80070032;

HRESULT FUN_141d54bb0(const Image& image, const Image& result, uint32_t bcflags, float alphaRef, bool degenerate)
{
    if (!image.pixels || !result.pixels)
        return kResultPointer;

    const DXGI_FORMAT format = image.format;
    size_t sbpp = FUN_141d37f80(format);
    if (!sbpp)
        return kResultFail;

    if (sbpp < 8)
        return kResultNotSupported;

    sbpp = (sbpp + 7) / 8;

    uint8_t* pDest = result.pixels;

    BC_ENCODE pfEncode;
    size_t blocksize;
    switch (result.format)
    {
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB: pfEncode = 0; blocksize = 8; break;
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB: pfEncode = FUN_141d55b70; blocksize = 16; break;
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB: pfEncode = FUN_141d56290; blocksize = 16; break;
    case DXGI_FORMAT_BC4_UNORM: pfEncode = FUN_141d59670; blocksize = 8; break;
    case DXGI_FORMAT_BC4_SNORM: pfEncode = FUN_141d596c0; blocksize = 8; break;
    case DXGI_FORMAT_BC5_UNORM: pfEncode = FUN_141d59710; blocksize = 16; break;
    case DXGI_FORMAT_BC5_SNORM: pfEncode = FUN_141d597b0; blocksize = 16; break;
    case DXGI_FORMAT_BC6H_UF16: pfEncode = DAT_141d62a00; blocksize = 16; break;
    case DXGI_FORMAT_BC6H_SF16: pfEncode = DAT_141d62a10; blocksize = 16; break;
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB: pfEncode = DAT_141d62a20; blocksize = 16; break;
    default:
        return kResultNotSupported;
    }

    XMVECTOR temp[16];
    const uint8_t* pSrc = image.pixels;
    const size_t rowPitch = image.rowPitch;
    for (size_t h = 0; h < image.height; h += 4)
    {
        const uint8_t* sptr = pSrc;
        uint8_t* dptr = pDest;
        for (size_t count = 0; count < rowPitch; count += sbpp * 4)
        {
            if (!FUN_141d40d30(&temp[0], 4, sptr, rowPitch, format))
                return kResultFail;

            if (image.height > 1)
            {
                if (!FUN_141d40d30(&temp[4], 4, sptr + rowPitch, rowPitch, format))
                    return kResultFail;

                if (image.height > 2)
                {
                    if (!FUN_141d40d30(&temp[8], 4, sptr + rowPitch * 2, rowPitch, format))
                        return kResultFail;

                    if (!FUN_141d40d30(&temp[12], 4, sptr + rowPitch * 3, rowPitch, format))
                        return kResultFail;
                }
            }

            if (degenerate)
            {
                const size_t uSrc[] = { 0, 0, 0, 1 };

                if (image.width < 4)
                {
                    for (size_t t = 0; t < image.height && t < 4; ++t)
                    {
                        for (size_t s = image.width; s < 4; ++s)
                            temp[t * 4 + s] = temp[t * 4 + uSrc[s]];
                    }
                }

                if (image.height < 4)
                {
                    for (size_t t = image.height; t < 4; ++t)
                    {
                        for (size_t s = 0; s < 4; ++s)
                            temp[t * 4 + s] = temp[uSrc[t] * 4 + s];
                    }
                }
            }

            FUN_141d44810(temp, 16, result.format, format, 0);

            if (pfEncode)
                pfEncode(dptr, temp, bcflags);
            else
                FUN_141d559b0(dptr, temp, alphaRef, bcflags);

            sptr += sbpp * 4;
            dptr += blocksize;
        }

        pSrc += rowPitch * 4;
        pDest += result.rowPitch;
    }

    return kResultOk;
}
}   // namespace f4m_141d54bb0
