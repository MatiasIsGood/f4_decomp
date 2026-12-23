// src/f4staging/f4blk_141d30000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <dxgiformat.h>

// @f4 0x141d3b0a0
namespace f4m_141d3b0a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d3b0a0(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d3b0a0

// @f4 0x141d3b0e0
namespace f4m_141d3b0e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d3b0e0(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d3b0e0

// @f4 0x141d3b1a0
namespace f4m_141d3b1a0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct Buffer_141d3b1a0
{
    void FUN_141d3b1a0(void* newData);

    void* data;
};

void Buffer_141d3b1a0::FUN_141d3b1a0(void* newData)
{
    void* old = data;
    if (newData != old)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, old, false);
        data = newData;
    }
}
}   // namespace f4m_141d3b1a0

// @f4 0x141d3b340
namespace f4m_141d3b340 {
// src: DirectXTex (MIT License, Copyright (c) Microsoft Corporation), GetMetadataFromTGAFile
// in DirectXTexTGA.cpp: reads the TGA header from a file and decodes its metadata.

typedef long HRESULT;

typedef void* HANDLE;

union LARGE_INTEGER
{
    struct
    {
        uint32_t LowPart;
        int32_t  HighPart;
    };
    int64_t QuadPart;
};

struct FILE_STANDARD_INFO
{
    LARGE_INTEGER AllocationSize;
    LARGE_INTEGER EndOfFile;
    uint32_t      NumberOfLinks;
    uint8_t       DeletePending;
    uint8_t       Directory;
};

extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileW(const wchar_t* name, uint32_t access,
    uint32_t share, void* security, uint32_t creation, uint32_t flags, HANDLE templateFile);
extern "C" __declspec(dllimport) int __stdcall GetFileInformationByHandleEx(HANDLE file, int infoClass,
    void* info, uint32_t size);
extern "C" __declspec(dllimport) int __stdcall ReadFile(HANDLE file, void* buffer, uint32_t toRead,
    uint32_t* read, void* overlapped);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall CloseHandle(HANDLE object);

static inline long HResultFromWin32(uint32_t error)
{
    return (long)error <= 0 ? (long)error : (long)((error & 0x0000FFFF) | 0x80070000);
}

static inline HANDLE SafeHandle(HANDLE h)
{
    return (h == (HANDLE)-1) ? 0 : h;
}

class ScopedHandle
{
public:
    explicit ScopedHandle(HANDLE handle) : _handle(handle) {}
    ~ScopedHandle() { if (_handle) CloseHandle(_handle); }

    HANDLE get() const { return _handle; }
    bool operator!() const { return _handle == 0; }

private:
    HANDLE _handle;
};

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

static HRESULT _DecodeTGAHeader(const void* pSource, size_t size, TexMetadata& metadata, size_t& offset, uint32_t* convFlags)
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

HRESULT FUN_141d3b340(const wchar_t* szFile, TexMetadata& metadata)
{
    if (!szFile)
        return 0x80070057; // E_INVALIDARG

    ScopedHandle hFile(SafeHandle(CreateFileW(szFile, 0x80000000 /* GENERIC_READ */, 1 /* FILE_SHARE_READ */, 0,
        3 /* OPEN_EXISTING */, 0x08000000 /* FILE_FLAG_SEQUENTIAL_SCAN */, 0)));
    if (!hFile)
        return HResultFromWin32(GetLastError());

    // Get the file size
    LARGE_INTEGER fileSize;
    fileSize.QuadPart = 0;

    FILE_STANDARD_INFO fileInfo;
    if (!GetFileInformationByHandleEx(hFile.get(), 1 /* FileStandardInfo */, &fileInfo, sizeof(fileInfo)))
        return HResultFromWin32(GetLastError());
    fileSize = fileInfo.EndOfFile;

    // File is too big for 32-bit allocation, so reject read
    if (fileSize.HighPart > 0)
        return HResultFromWin32(223); // ERROR_FILE_TOO_LARGE

    // Need at least enough data to fill the header to be a valid TGA
    if (fileSize.LowPart < sizeof(TGA_HEADER))
        return 0x80004005; // E_FAIL

    // Read the header
    uint8_t header[sizeof(TGA_HEADER)];
    uint32_t bytesRead = 0;

    if (!ReadFile(hFile.get(), header, sizeof(TGA_HEADER), &bytesRead, 0))
        return HResultFromWin32(GetLastError());

    size_t offset;
    return _DecodeTGAHeader(header, bytesRead, metadata, offset, 0);
}
}   // namespace f4m_141d3b340

// @f4 0x141d3b580
namespace f4m_141d3b580 {
// src: PC_PDB_2019 0x141d3b580
// src: DirectXTex (MIT, Microsoft) DirectXTexTGA.cpp, 2012 release: LoadFromTGAMemory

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
  void Release();
  const Image* GetImage(size_t mip, size_t item, size_t slice) const;

private:
  size_t _nimages;
  size_t _size;
  TexMetadata _metadata;
  Image* _image;
  uint8_t* _memory;
};

enum CONVERSION_FLAGS { CONV_FLAGS_RLE = 0x8 };

__declspec(noalias) HRESULT FUN_141d3c140(const void* pSource, size_t size, TexMetadata& metadata, size_t& offset, DWORD* convFlags);   // Q14: noalias chosen for the bytes
HRESULT FUN_141d3c360(const void* pSource, size_t size, const Image* image, DWORD convFlags);
HRESULT FUN_141d3c910(const void* pSource, size_t size, const Image* image, DWORD convFlags);

HRESULT LoadFromTGAMemory(const void* pSource, size_t size, TexMetadata* metadata, ScratchImage& image) {
  if (!pSource || size == 0)
    return E_INVALIDARG;

  image.Release();

  size_t offset;
  DWORD convFlags = 0;
  TexMetadata mdata;
  HRESULT hr = FUN_141d3c140(pSource, size, mdata, offset, &convFlags);
  if (FAILED(hr))
    return hr;

  if (offset > size)
    return E_FAIL;

  const void* pPixels = reinterpret_cast<const void*>(reinterpret_cast<const uint8_t*>(pSource) + offset);

  size_t remaining = size - offset;
  if (remaining == 0)
    return E_FAIL;

  hr = image.Initialize2D(mdata.format, mdata.width, mdata.height, 1, 1);
  if (FAILED(hr))
    return hr;

  if (convFlags & CONV_FLAGS_RLE)
    hr = FUN_141d3c360(pPixels, remaining, image.GetImage(0, 0, 0), convFlags);
  else
    hr = FUN_141d3c910(pPixels, remaining, image.GetImage(0, 0, 0), convFlags);

  if (FAILED(hr)) {
    image.Release();
    return hr;
  }

  if (metadata)
    memcpy(metadata, &mdata, sizeof(TexMetadata));

  return S_OK;
}

}
}   // namespace f4m_141d3b580
