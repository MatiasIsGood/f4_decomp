// src/f4staging/f4blk_141d30000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <dxgiformat.h>
#include <d3d11.h>

// @f4 0x141d370b0
namespace f4m_141d370b0 {
struct ID3D11Texture2D;
struct D3D11_TEXTURE2D_DESC {
    uint32_t Width;
    uint32_t Height;
    uint32_t MipLevels;
    uint32_t ArraySize;
    uint32_t Format;
    uint32_t SampleCount;
    uint32_t SampleQuality;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};
struct ID3D11Texture2D {
    virtual void* v0(); virtual void* v1(); virtual void* v2(); virtual void* v3();
    virtual void* v4(); virtual void* v5(); virtual void* v6(); virtual void* v7();
    virtual void* v8();
    virtual void* v12();
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* desc);
};

namespace BSGraphics {
void UnregisterD3DTexture(ID3D11Texture2D* apTexture);
struct TextureHeader {
    uint16_t height;
    uint16_t width;
    uint8_t mipCount;
    uint8_t format;
    uint8_t flagsLo;
    uint8_t flagsHi;
};
void GetMipSizes(uint32_t* sizes, const TextureHeader& header);
}

extern volatile long DAT_146542b20;
extern uint64_t DAT_146542b18;

// src: PC_PDB_2019 0x141d370b0
void BSGraphics::UnregisterD3DTexture(ID3D11Texture2D* apTexture)
{
    _InterlockedDecrement(&DAT_146542b20);
    D3D11_TEXTURE2D_DESC desc;
    apTexture->GetDesc(&desc);
    TextureHeader header;
    header.width = (uint16_t)desc.Width;
    header.height = (uint16_t)desc.Height;
    uint8_t mipCount = (uint8_t)desc.MipLevels;
    header.mipCount = mipCount;
    header.flagsLo = 0;
    header.flagsHi = 0;
    header.format = (uint8_t)desc.Format;
    uint32_t uimipSizes[20];
    GetMipSizes(uimipSizes, header);
    uint32_t total = 0;
    for (uint32_t i = 0; i < (uint32_t)mipCount; i++)
        total += uimipSizes[i];
    DAT_146542b18 -= total * desc.ArraySize;
}
}   // namespace f4m_141d370b0

// @f4 0x141d37190
namespace f4m_141d37190 {
struct IUnknown {
  virtual long QueryInterface(const void *iid, void **object) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct ID3D11Texture2D : IUnknown {};
struct ID3D11ShaderResourceView : IUnknown {};
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN };
enum D3D11_USAGE { D3D11_USAGE_DEFAULT };
enum {
  D3D11_BIND_SHADER_RESOURCE = 8,
  D3D11_RESOURCE_MISC_TEXTURECUBE = 4,
  D3D11_SRV_DIMENSION_TEXTURE2D = 4,
  D3D11_SRV_DIMENSION_TEXTURECUBE = 9
};
struct D3D11_TEXTURE2D_DESC {
  unsigned Width, Height, MipLevels, ArraySize;
  DXGI_FORMAT Format;
  struct {
    unsigned Count, Quality;
  } SampleDesc;
  D3D11_USAGE Usage;
  unsigned BindFlags, CPUAccessFlags, MiscFlags;
};
struct D3D11_SUBRESOURCE_DATA {
  const void *pSysMem;
  unsigned SysMemPitch, SysMemSlicePitch;
};
struct D3D11_SHADER_RESOURCE_VIEW_DESC {
  DXGI_FORMAT Format;
  unsigned ViewDimension;
  unsigned MostDetailedMip, MipLevels;
  unsigned FirstArraySlice, ArraySize;
};
struct ID3D11Device {
  struct Methods {
    void *earlierMethods[5];
    long (*CreateTexture2D)(ID3D11Device *, const D3D11_TEXTURE2D_DESC *,
                            const D3D11_SUBRESOURCE_DATA *, ID3D11Texture2D **);
    void *CreateTexture3D;
    long (*CreateShaderResourceView)(ID3D11Device *, ID3D11Texture2D *,
                                     const D3D11_SHADER_RESOURCE_VIEW_DESC *,
                                     ID3D11ShaderResourceView **);
  } *methods;
};
struct DeviceContext {
  struct Methods {
    void *earlierMethods[46];
    void (*CopySubresourceRegion)(DeviceContext *, ID3D11Texture2D *, unsigned,
                                  unsigned, unsigned, unsigned,
                                  ID3D11Texture2D *, unsigned, const void *);
  } *methods;
};

struct BSD3DResourceCreator;
namespace BSGraphics {
class Texture {
public:
  struct TextureHeader {
    unsigned short height, width;
    unsigned char levels, format, flags, tilemode;
  };
  ID3D11ShaderResourceView *view;
  ID3D11Texture2D *texture;
  ID3D11Texture2D *unorderedView;
  void *data;
  void *stream;
  TextureHeader header;
  unsigned flags, refCount;
  unsigned frame;
  unsigned char state, firstMip, extraState1, extraState2;
};
struct Renderer {
  void FUN_141d0b390();
  void FUN_141d0b3b0();
};
} // namespace BSGraphics
struct BSD3DResourceCreator {};
struct RendererData {
  void *pShadowState;
  BSD3DResourceCreator *D3DResourceCreator;
};
struct TextureCreationRequest {
  BSGraphics::Texture *apTexture;
  const D3D11_SUBRESOURCE_DATA *apInitData;
  const D3D11_TEXTURE2D_DESC *apDesc;
};

extern BSGraphics::Renderer DAT_1461e0900;
extern ID3D11Device *DAT_14609bf88;
extern RendererData *DAT_14609bf80;
extern unsigned char DAT_1465422a1;
extern __declspec(thread) DeviceContext *DAT_146a8cb18;

extern void FUN_141d366d0(unsigned int *apOutSizes,
                          const BSGraphics::Texture::TextureHeader &aHeader);
extern void FUN_141d36d00(const BSGraphics::Texture::TextureHeader &aHeader,
                          unsigned int auiSkippedMips, char const *apBuffer,
                          unsigned int auiBufferSize,
                          D3D11_SUBRESOURCE_DATA *apInitData);
extern void FUN_141d36fd0(ID3D11Texture2D *apTexture);
extern void FUN_141d370b0(ID3D11Texture2D *apTexture);
extern void FUN_141d495a0(BSD3DResourceCreator *self,
                          BSGraphics::Texture *apTexture,
                          unsigned int aDegradeLevel,
                          D3D11_SUBRESOURCE_DATA *apSubResourceData);
extern void FUN_141d494b0(BSD3DResourceCreator *self,
                          const TextureCreationRequest &arRequest);
extern void FUN_141d49820(BSD3DResourceCreator *self,
                          BSGraphics::Texture *__restrict apTexture);
extern void FUN_141d09930(const BSGraphics::Texture *apTexture);

namespace BSGraphics {
// src: PC_PDB_2019 0x141d37190
void LoadTextureData(Texture *apTexture, const char *apData,
                     unsigned int auiDataSize, unsigned int auiFirstMip) {
  unsigned int uimipsize[100];
  D3D11_SUBRESOURCE_DATA srd[100];
  D3D11_TEXTURE2D_DESC desc;
  FUN_141d366d0(uimipsize, apTexture->header);
  unsigned int offset = 0;
  for (unsigned int i = 0; i < auiFirstMip; ++i)
    offset += uimipsize[i];
  FUN_141d36d00(apTexture->header, auiFirstMip, apData + offset,
                auiDataSize - offset, srd);
  if (DAT_1465422a1) {
    ID3D11Texture2D *pnewtex;
    ID3D11ShaderResourceView *pnewsrv;
    desc.Width = apTexture->header.width >> auiFirstMip;
    desc.Height = apTexture->header.height >> auiFirstMip;
    desc.MipLevels = apTexture->header.levels - auiFirstMip;
    desc.ArraySize = (apTexture->header.flags & 1) ? 6 : 1;
    desc.Format = (DXGI_FORMAT)apTexture->header.format;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = (apTexture->header.flags & 1) ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;
    pnewtex = 0;
    DAT_14609bf88->methods->CreateTexture2D(DAT_14609bf88, &desc, srd, &pnewtex);
    if (pnewtex) {
      FUN_141d36fd0(pnewtex);
      D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc = {};
      SRVDesc.Format = desc.Format;
      SRVDesc.ViewDimension = desc.MiscFlags ? D3D11_SRV_DIMENSION_TEXTURECUBE
                                             : D3D11_SRV_DIMENSION_TEXTURE2D;
      SRVDesc.MipLevels = desc.MipLevels;
      DAT_14609bf88->methods->CreateShaderResourceView(DAT_14609bf88, pnewtex,
                                                       &SRVDesc, &pnewsrv);
      if (apTexture->firstMip < apTexture->header.levels) {
        DAT_1461e0900.FUN_141d0b390();
        unsigned int oldMip = apTexture->firstMip;
        for (unsigned int i = oldMip; i < apTexture->header.levels; ++i)
          DAT_146a8cb18->methods->CopySubresourceRegion(
              DAT_146a8cb18, pnewtex, i - auiFirstMip, 0, 0, 0,
              apTexture->texture, i - oldMip, 0);
        DAT_1461e0900.FUN_141d0b3b0();
      }
      if (apTexture->texture) {
        FUN_141d370b0(apTexture->texture);
        apTexture->texture->Release();
      }
      if (apTexture->view) {
        apTexture->view->Release();
        apTexture->view = 0;
      }
      apTexture->texture = pnewtex;
      apTexture->firstMip = auiFirstMip;
      apTexture->view = pnewsrv;
    }
  } else {
    if (apTexture->texture) {
      FUN_141d495a0(DAT_14609bf80->D3DResourceCreator, apTexture, auiFirstMip,
                    srd);
      apTexture->extraState2 &= 2;
    } else {
      apTexture->firstMip = auiFirstMip;
      desc.Width = apTexture->header.width >> auiFirstMip;
      desc.Height = apTexture->header.height >> auiFirstMip;
      desc.MipLevels = apTexture->header.levels - auiFirstMip;
      desc.ArraySize = (apTexture->header.flags & 1) ? 6 : 1;
      desc.Format = (DXGI_FORMAT)apTexture->header.format;
      desc.SampleDesc.Count = 1;
      desc.SampleDesc.Quality = 0;
      desc.Usage = D3D11_USAGE_DEFAULT;
      desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
      desc.CPUAccessFlags = 0;
      desc.MiscFlags = (apTexture->header.flags & 1) ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;
      TextureCreationRequest request = {apTexture, srd, &desc};
      FUN_141d494b0(DAT_14609bf80->D3DResourceCreator, request);
      FUN_141d49820(DAT_14609bf80->D3DResourceCreator, apTexture);
    }
    FUN_141d09930(apTexture);
  }
}
} // namespace BSGraphics
}   // namespace f4m_141d37190

// @f4 0x141d37520
namespace f4m_141d37520 {
enum TextureFormat {
  format_R8G8_B8G8_UNORM = 68,
  format_G8R8_G8B8_UNORM,
  format_BC1_TYPELESS,
  format_BC1_UNORM,
  format_BC1_UNORM_SRGB,
  format_BC2_TYPELESS,
  format_BC2_UNORM,
  format_BC2_UNORM_SRGB,
  format_BC3_TYPELESS,
  format_BC3_UNORM,
  format_BC3_UNORM_SRGB,
  format_BC4_TYPELESS,
  format_BC4_UNORM,
  format_BC4_SNORM,
  format_BC5_TYPELESS,
  format_BC5_UNORM,
  format_BC5_SNORM,
  format_BC6H_TYPELESS = 94,
  format_BC6H_UF16,
  format_BC6H_SF16,
  format_BC7_TYPELESS,
  format_BC7_UNORM,
  format_BC7_UNORM_SRGB
};

struct TextureDesc {
  unsigned width, height, mips, layers;
  TextureFormat format;
  unsigned samples, quality;
  unsigned usage, bindings, cpuAccess, misc;
};
struct Texture;
struct TextureMethods {
  void *resourceMethods[10];
  void (*getDesc)(Texture *, TextureDesc *);
};
struct Texture {
  TextureMethods *methods;
};
struct RenderTexture {
  void *owner;
  Texture *resource;
};
struct DeviceContext;
struct ContextMethods {
  void *beforeUpdate[48];
  void (*update)(DeviceContext *, Texture *, unsigned, const void *,
                 const void *, unsigned, unsigned);
};
struct DeviceContext {
  ContextMethods *methods;
};
extern __declspec(thread) DeviceContext *DAT_146a8cb18;
struct Renderer {
  void FUN_141d0b390();
  void FUN_141d0b3b0();
};
extern Renderer DAT_1461e0900;
extern unsigned FUN_141d365e0(unsigned);
static inline unsigned blockCount(unsigned extent) {
  unsigned n = (extent + 3) / 4;
  return n < 1 ? 1 : n;
}
static inline void surfaceSize(unsigned width, unsigned height,
                               TextureFormat format, unsigned &pitch,
                               unsigned &bytes) {
  bool bc = false, packed = false;
  unsigned block = 0;
  switch (format) {
  case format_BC1_TYPELESS:
  case format_BC1_UNORM:
  case format_BC1_UNORM_SRGB:
  case format_BC4_TYPELESS:
  case format_BC4_UNORM:
  case format_BC4_SNORM:
    bc = true;
    block = 8;
    break;
  case format_BC2_TYPELESS:
  case format_BC2_UNORM:
  case format_BC2_UNORM_SRGB:
  case format_BC3_TYPELESS:
  case format_BC3_UNORM:
  case format_BC3_UNORM_SRGB:
  case format_BC5_TYPELESS:
  case format_BC5_UNORM:
  case format_BC5_SNORM:
  case format_BC6H_TYPELESS:
  case format_BC6H_UF16:
  case format_BC6H_SF16:
  case format_BC7_TYPELESS:
  case format_BC7_UNORM:
  case format_BC7_UNORM_SRGB:
    bc = true;
    block = 16;
    break;
  case format_R8G8_B8G8_UNORM:
  case format_G8R8_G8B8_UNORM:
    packed = true;
    break;
  }
  unsigned rowBytes = 0, rows = 0;
  if (bc) {
    unsigned blocksWide = 0;
    if (width > 0)
      blocksWide = blockCount(width);
    unsigned blocksHigh = 0;
    if (height > 0)
      blocksHigh = blockCount(height);
    rowBytes = blocksWide * block;
    rows = blocksHigh;
  } else if (packed) {
    rowBytes = ((width + 1) >> 1) * 4;
    rows = height;
  } else {
    rowBytes = (width * FUN_141d365e0(format) + 7) / 8;
    rows = height;
  }
  bytes = rowBytes * rows;
  pitch = rowBytes;
}
bool FUN_141d37520(RenderTexture *source, const unsigned char *data,
                   unsigned length, unsigned arrayIndex) {
  Texture *texture = source->resource;
  TextureDesc desc;
  texture->methods->getDesc(texture, &desc);
  unsigned subresource = desc.mips * arrayIndex;
  unsigned faces = (desc.misc & 4) ? 6 : 1;
  unsigned consumed = 0;
  const unsigned char *cursor = data;
  DAT_1461e0900.FUN_141d0b390();
  for (unsigned face = 0; face < faces; ++face) {
    unsigned width = desc.width, height = desc.height;
    for (unsigned mip = 0; mip < desc.mips; ++mip, ++subresource) {
      unsigned pitch, bytes;
      surfaceSize(width == 0 ? 1u : width, height == 0 ? 1u : height,
                  desc.format, pitch, bytes);
      DAT_146a8cb18->methods->update(DAT_146a8cb18, texture, subresource, 0,
                                     cursor, pitch, 0);
      consumed += bytes;
      if (consumed >= length) {
        cursor = data;
        consumed = 0;
      }
      cursor += bytes;

      width >>= 1;
      height >>= 1;
    }
  }
  DAT_1461e0900.FUN_141d0b3b0();
  return true;
}
}   // namespace f4m_141d37520

// @f4 0x141d377a0
namespace f4m_141d377a0 {
// The resource system's binary stream, as far as this function needs it (PC_PDB_2019: BSResourceNiBinaryStream is
// 48 bytes, NiBinaryStream at 0, then spStream (16), pBuffer (24), uiStreamPos (32) and eLastError (40)).
class NiBinaryStream
{
public:
    // What GetBufferInfo reports about a stream (48 bytes).
    struct BufferInfo
    {
        void* pExternalBuffer;    // 0: null unless the whole stream sits in one external buffer
        uint64_t uiTotalSize;     // 8: size of the stream
        void* pBuffer;            // 0x10: the locked read buffer
        uint64_t uiBufferSize;    // 0x18: its size
        uint64_t uiStreamPos;     // 0x20: stream position the buffer starts at
        uint64_t unk28;           // 0x28: meaning unknown
    };

    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(int64_t aiOffset);
    virtual uint64_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arInfo);
    virtual uint64_t Read(void* apBuffer, uint64_t auiSize);

    uint64_t m_uiAbsoluteCurrentPos;    // 8: running total of the bytes Read() handed out
};

class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    void* spStream;        // 16: BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
    void* pBuffer;         // 24: BSResourceNiBinaryStream::BufferType*
    uint64_t uiStreamPos;  // 32
    int32_t eLastError;    // 40: BSResource::ErrorCode
};

// The serialized DDS file: the four-byte magic, then the header.
struct DdsPixelFormat
{
    uint32_t dwSize;          // 0x4c
    uint32_t dwFlags;         // 0x50
    uint32_t dwFourCC;        // 0x54
    uint32_t dwRGBBitCount;   // 0x58
    uint32_t dwRBitMask;      // 0x5c
    uint32_t dwGBitMask;      // 0x60
    uint32_t dwBBitMask;      // 0x64
    uint32_t dwABitMask;      // 0x68
};

struct DdsHeader
{
    uint32_t dwSize;               // 0x04
    uint32_t dwFlags;              // 0x08
    uint32_t dwHeight;             // 0x0c
    uint32_t dwWidth;              // 0x10
    uint32_t dwPitchOrLinearSize;  // 0x14
    uint32_t dwDepth;              // 0x18
    uint32_t dwMipMapCount;        // 0x1c
    uint32_t dwReserved1[11];      // 0x20
    DdsPixelFormat ddspf;          // 0x4c
    uint32_t dwCaps;               // 0x6c
    uint32_t dwCaps2;              // 0x70
    uint32_t dwCaps3;              // 0x74
    uint32_t dwCaps4;              // 0x78
    uint32_t dwReserved2;          // 0x7c
};

// Follows the header when the pixel format's fourCC is 'DX10'.
struct DdsHeaderDx10
{
    DXGI_FORMAT dxgiFormat;      // 0x80
    uint32_t resourceDimension;  // 0x84
    uint32_t miscFlag;           // 0x88
    uint32_t arraySize;          // 0x8c
    uint32_t miscFlags2;         // 0x90
};

struct DdsFile
{
    uint32_t magic;      // 0
    DdsHeader header;    // 4
};

const uint32_t DDPF_FOURCC = 0x4;
const uint32_t DDSCAPS2_CUBEMAP = 0x200;
const uint32_t DDS_FOURCC_DX10 = 0x30315844;

struct ID3D11ShaderResourceView;
struct ID3D11Texture2D;
struct ID3D11UnorderedAccessView;
class BSEventFlag;

template <class T>
class BSTAtomicValue
{
    volatile T unk00;    // layout from the PDB (one T); the member's name is not known
};

namespace BSGraphics
{
    struct TextureHeader
    {
        uint16_t usHeight;      // 0
        uint16_t usWidth;       // 2
        uint8_t uiMipLevels;    // 4
        uint8_t eFormat;        // 5: DXGI_FORMAT
        uint8_t bCube;          // 6
        uint8_t unk07;          // 7: meaning unknown
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;           // 0
        ID3D11Texture2D* pTexture2D;                 // 8
        ID3D11UnorderedAccessView* pUAView;          // 16
        class TextureStreamData* pStreamData;        // 24
        class BSEventFlag* pRequestEventToWait;      // 32
        TextureHeader Header;                        // 40
        BSTAtomicValue<unsigned int> PendingRequests;// 48
        uint32_t uiRefCount;                         // 52
        uint32_t uiCreationFrame;                    // 56
        uint8_t uiMinLOD;                            // 60
        uint8_t uiDegradeLevel;                      // 61
        uint8_t usDesiredDegradeLevel;               // 62
        uint8_t usFlags;                             // 63
    };

    Texture* CreateTexture(const TextureHeader& arHeader, bool abForceSRGB);
    void LoadTextureData(Texture* apTexture, const char* apData, unsigned int auiSize, unsigned int auiFlags);
    Texture* CreateLooseDDSTexture(BSResourceNiBinaryStream* apStream, bool abForceSRGB, bool aAllowDegrade);
}

DXGI_FORMAT GetDdsDxgiFormat(const DdsPixelFormat& arFormat);

// Reads a whole DDS file from the stream, makes a texture from its header and queues the texel data for upload.
// A texture of at least 256x256 may be degraded when aAllowDegrade is set.
// src: PC_PDB_2019 0x141d377a0
BSGraphics::Texture* BSGraphics::CreateLooseDDSTexture(BSResourceNiBinaryStream* apStream, bool abForceSRGB, bool aAllowDegrade)
{
    NiBinaryStream::BufferInfo kfileinfo;
    kfileinfo.pExternalBuffer = nullptr;
    kfileinfo.uiTotalSize = 0;
    kfileinfo.pBuffer = nullptr;
    kfileinfo.uiBufferSize = 0;
    kfileinfo.uiStreamPos = 0;
    kfileinfo.unk28 = 0;
    apStream->GetBufferInfo(kfileinfo);

    uint32_t uiTotalSize = static_cast<uint32_t>(kfileinfo.uiTotalSize);
    Texture* pResult = nullptr;    // Q14: shares the zero of the buffer info.
    if (uiTotalSize)
    {
        // Q14: the file buffer never overlaps the local texture header, and __restrict says so; with it the
        // mip-count load is hoisted up to the width load.
        DdsFile* __restrict pFile = static_cast<DdsFile*>(MemoryManager::Instance().Allocate(uiTotalSize, 0, false));
        apStream->m_uiAbsoluteCurrentPos += apStream->Read(pFile, uiTotalSize);

        const DdsPixelFormat& pixelFormat = pFile->header.ddspf;
        const bool bDX10 = (pixelFormat.dwFlags & DDPF_FOURCC) != 0 && pixelFormat.dwFourCC == DDS_FOURCC_DX10;
        const char* pFileBytes = reinterpret_cast<const char*>(pFile);
        const DdsHeaderDx10* pDx10Header = bDX10 ? reinterpret_cast<const DdsHeaderDx10*>(pFileBytes + sizeof(DdsFile)) : nullptr;
        const uint32_t uiDataOffset = sizeof(DdsFile) + (bDX10 ? sizeof(DdsHeaderDx10) : 0);
        const char* pTextureData = pFileBytes + uiDataOffset;
        const DXGI_FORMAT eFormat = pDx10Header ? pDx10Header->dxgiFormat : GetDdsDxgiFormat(pixelFormat);

        uint32_t uiDegrade = 1;
        TextureHeader header;
        header.usWidth = static_cast<uint16_t>(pFile->header.dwWidth);
        uint32_t uiMipCount = pFile->header.dwMipMapCount;
        header.usHeight = static_cast<uint16_t>(pFile->header.dwHeight);
        header.eFormat = static_cast<uint8_t>(eFormat);
        header.uiMipLevels = uiMipCount < 1 ? 1 : static_cast<uint8_t>(uiMipCount);
        header.bCube = (pFile->header.dwCaps2 & DDSCAPS2_CUBEMAP) != 0;
        header.unk07 = 0;

        Texture* pTexture = CreateTexture(header, abForceSRGB);
        if (pFile->header.dwWidth < 0x100 || pFile->header.dwHeight < 0x100 || !aAllowDegrade)
            uiDegrade = 0;
        pTexture->usFlags |= static_cast<uint8_t>(uiDegrade);

        LoadTextureData(pTexture, pTextureData, uiTotalSize - uiDataOffset, 0);
        MemoryManager::Instance().Deallocate(pFile, false);
        pResult = pTexture;
    }
    return pResult;
}
}   // namespace f4m_141d377a0

// @f4 0x141d37990
namespace f4m_141d37990 {
namespace MemoryManager
{
class AutoScrapBuffer
{
public:
    AutoScrapBuffer(size_t aSize, size_t aAlignment);
    ~AutoScrapBuffer();

    void* m_pBuffer;
};
}

extern "C" void* FUN_141d1e880(void* aPool);

struct Texture141d37990
{
    void* spSRV;            // 0x00
    void* spResource;       // 0x08
    uint64_t a10;           // 0x10
    uint64_t a18;           // 0x18
    uint64_t a20;           // 0x20
    uint64_t a28;           // 0x28
    union
    {
        uint64_t a30;       // 0x30
        struct
        {
            uint32_t pad30; // 0x30
            uint32_t refCount;  // 0x34
        };
    };
    uint32_t format;        // 0x38
    union
    {
        uint32_t flags3c;   // 0x3c
        uint8_t byte3c;     // 0x3c
    };
};

extern "C"
{
    extern ID3D11Device* DAT_14609bf88;
    extern uint8_t* DAT_14609bf80;
    extern unsigned int DAT_146541f88;
    extern Texture141d37990* DAT_146542018;
}

namespace BSGraphics
{
// src: PC_PDB_2019 0x141d37990
void InitImagespaceLUT()
{
    MemoryManager::AutoScrapBuffer buffer(0x4000, 8);

    uint8_t* pixels = (uint8_t*)buffer.m_pBuffer;
    uint32_t blue = 0;
    do
    {
        uint32_t green = 0;
        do
        {
            uint32_t red = 0;
            do
            {
                *pixels++ = (uint8_t)red;
                *pixels++ = (uint8_t)green;
                *pixels++ = (uint8_t)blue;
                *pixels++ = 0xff;
                red += 0x11;
            } while (red <= 0xff);
            green += 0x11;
        } while (green <= 0xff);
        blue += 0x11;
    } while (blue <= 0xff);

    D3D11_SUBRESOURCE_DATA srd;
    srd.pSysMem = buffer.m_pBuffer;
    srd.SysMemSlicePitch = 0x400;
    srd.SysMemPitch = 0x40;

    D3D11_TEXTURE3D_DESC desc;
    desc.Depth = 0x10;
    desc.Width = 0x10;
    desc.Height = 0x10;
    desc.MipLevels = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;

    ID3D11Texture3D* pD3DTex3D;
    DAT_14609bf88->CreateTexture3D(&desc, &srd, &pD3DTex3D);

    D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc = {};
    SRVDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE3D;
    SRVDesc.Texture3D.MipLevels = 1;

    void* pPool = *(void**)(*(uint8_t**)(DAT_14609bf80 + 8) + 0x90);
    Texture141d37990* pTexture = (Texture141d37990*)FUN_141d1e880(pPool);
    if (pTexture)
    {
        pTexture->spSRV = 0;
        pTexture->spResource = 0;
        pTexture->a10 = 0;
        pTexture->a18 = 0;
        pTexture->a20 = 0;
        pTexture->a28 = 0;
        pTexture->a30 = 0;
        pTexture->format = DAT_146541f88;
        pTexture->flags3c = 0;
    }
    else
    {
        pTexture = 0;
    }
    DAT_146542018 = pTexture;
    DAT_146542018->refCount = 1;
    DAT_146542018->spResource = 0;
    DAT_146542018->byte3c = 0;

    DAT_14609bf88->CreateShaderResourceView(pD3DTex3D, &SRVDesc, (ID3D11ShaderResourceView**)DAT_146542018);
    pD3DTex3D->Release();
}
}
}   // namespace f4m_141d37990

// @f4 0x141d37b50
namespace f4m_141d37b50 {
namespace BSResource {
struct ID {
  unsigned file, ext, dir;
};
} // namespace BSResource
namespace BSGraphics {
struct TextureHeader {
  unsigned short height, width;
  unsigned char mipCount, format, flags, tiling;
};
class Texture {
public:
  char pad00[0x3f];
  unsigned char flags;
};
Texture *CreateTexture(const TextureHeader &arHeader, bool abForceSRGB);
} // namespace BSGraphics
namespace BSTextureStreamer {
struct ChunkDesc {
  unsigned __int64 offset;
  unsigned packedSize, size;
  unsigned short first, last;
  unsigned align;
};
struct TextureDescHeader {
  BSResource::ID id;
  unsigned char dataFileIndex, chunkCount;
  unsigned short chunkOffset;
};
template <class T> struct NativeDesc : TextureDescHeader {
  T header;
};
struct ChunkReadDesc {
  unsigned *pSizes;
  void *pBuffer;
  unsigned short chunkCount, dataFileIndex;
  unsigned short firstChunk, lastChunk;
};
} // namespace BSTextureStreamer
extern BSTextureStreamer::ChunkDesc *FUN_141caec60(const BSTextureStreamer::TextureDescHeader *self);
extern bool DAT_143850d18;
extern __declspec(thread) unsigned DAT_146a8d530;

namespace BSGraphics {
bool CreateStreamingDDSTexture(const BSTextureStreamer::NativeDesc<TextureHeader> &arInDesc, Texture **ppTexture,
                               bool abForceSRGB, BSTextureStreamer::ChunkReadDesc &arOutDesc, bool aAllowDegrade);
}

// src: PC_PDB_2019 0x141d37b50
bool BSGraphics::CreateStreamingDDSTexture(const BSTextureStreamer::NativeDesc<TextureHeader> &arInDesc,
                                           Texture **ppTexture, bool abForceSRGB,
                                           BSTextureStreamer::ChunkReadDesc &arOutDesc, bool aAllowDegrade) {
  TextureHeader desc = arInDesc.header;
  unsigned faces = (desc.flags & 1) ? 6 : 1;
  unsigned mipCount = desc.mipCount;
  Texture *pTexture = CreateTexture(arInDesc.header, abForceSRGB);
  unsigned count = arInDesc.chunkCount;
  const BSTextureStreamer::ChunkDesc *pChunks = FUN_141caec60(&arInDesc);
  unsigned *pSizes = arOutDesc.pSizes;
  for (unsigned i = 0; i < count; ++i)
    pSizes[i] = pChunks[i].size;
  arOutDesc.pBuffer = 0;
  arOutDesc.chunkCount = arInDesc.chunkCount;
  arOutDesc.dataFileIndex = arInDesc.dataFileIndex;
  if (arInDesc.chunkCount != 1 && DAT_143850d18 && (desc.height >= 0x200 || desc.width >= 0x200) &&
      mipCount != 1 && faces != 6 && aAllowDegrade) {
    unsigned last = arInDesc.chunkCount - 1;
    unsigned first = (last == 3) + 1;
    unsigned mip = FUN_141caec60(&arInDesc)[first].first;
    unsigned limit = DAT_146a8d530;
    if (limit > mip && limit <= mipCount - 1)
      mip = limit;
    while (mip > FUN_141caec60(&arInDesc)[first].last && first <= last)
      ++first;
    if (first <= last)
      FUN_141caec60(&arInDesc);
    pTexture->flags |= 1;
    arOutDesc.firstChunk = first;
    arOutDesc.lastChunk = last;
  } else {
    arOutDesc.firstChunk = 0;
    arOutDesc.lastChunk = arInDesc.chunkCount - 1;
  }
  *ppTexture = pTexture;
  return true;
}
}   // namespace f4m_141d37b50

// @f4 0x141d37d40
namespace f4m_141d37d40 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141d37d40(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141d37d40

// @f4 0x141d37dd0
namespace f4m_141d37dd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d0800;

void FUN_1400ee860(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141d37dd0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d0800);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee860(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141d37dd0

// @f4 0x141d37e20
namespace f4m_141d37e20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d0800;

void FUN_1400ee860(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141d37e20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d0800);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee860(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141d37e20

// @f4 0x141d37ee0
namespace f4m_141d37ee0 {
// True for the value kinds 29, 72, 75, 78, 91, 93 and 99. Real name and enum unknown.

bool FUN_141d37ee0(int32_t kind)
{
    switch (kind) {
    case 29:
    case 72:
    case 75:
    case 78:
    case 91:
    case 93:
    case 99:
        return true;
    default:
        return false;
    }
}
}   // namespace f4m_141d37ee0

// @f4 0x141d37f60
namespace f4m_141d37f60 {
// movzx eax, byte ptr [rcx + 0x3b1]. // src: reasoned name

unsigned char FUN_141d37f60(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x3b1);
}
}   // namespace f4m_141d37f60

// @f4 0x141d37f70
namespace f4m_141d37f70 {
void FUN_141d37f70(uint64_t *destination, uint64_t first, uint64_t second,
                   uint64_t third) {
  destination[0] = first;
  destination[1] = second;
  destination[2] = third;
}
}   // namespace f4m_141d37f70

// @f4 0x141d37f80
namespace f4m_141d37f80 {
// src: DirectXTex (MIT License, Microsoft Corporation), BitsPerPixel in
// DirectXTexUtil.cpp: bits per pixel for each DXGI format (0 if unknown).

enum DXGI_FORMAT
{
    DXGI_FORMAT_UNKNOWN = 0
};

size_t FUN_141d37f80(DXGI_FORMAT fmt)
{
    switch (static_cast<int>(fmt))
    {
    case 1: case 2: case 3: case 4: // R32G32B32A32_*
        return 128;

    case 5: case 6: case 7: case 8: // R32G32B32_*
        return 96;

    case 9: case 10: case 11: case 12: case 13: case 14: // R16G16B16A16_*
    case 15: case 16: case 17: case 18:                  // R32G32_*
    case 19: case 20: case 21: case 22:                  // R32G8X24 and depth views
        return 64;

    case 23: case 24: case 25: case 26:                  // R10G10B10A2_*
    case 27: case 28: case 29: case 30: case 31: case 32: // R8G8B8A8_*
    case 33: case 34: case 35: case 36: case 37: case 38: // R16G16_*
    case 39: case 40: case 41: case 42: case 43:          // R32_*
    case 44: case 45: case 46: case 47:                   // R24G8 and depth views
    case 67: case 68: case 69:                            // R9G9B9E5, R8G8_B8G8, G8R8_G8B8
    case 87: case 88: case 89: case 90: case 91: case 92: case 93: // B8G8R8A8/X8, XR_BIAS
        return 32;

    case 48: case 49: case 50: case 51: case 52:                   // R8G8_*
    case 53: case 54: case 55: case 56: case 57: case 58: case 59: // R16_*
    case 85: case 86:                                              // B5G6R5, B5G5R5A1
        return 16;

    case 60: case 61: case 62: case 63: case 64: case 65: // R8_*, A8_UNORM
    case 73: case 74: case 75: case 76: case 77: case 78: // BC2, BC3
    case 82: case 83: case 84:                            // BC5
    case 94: case 95: case 96: case 97: case 98: case 99: // BC6H, BC7
        return 8;

    case 66: // R1_UNORM
        return 1;

    case 70: case 71: case 72: // BC1
    case 79: case 80: case 81: // BC4
        return 4;

    default:
        return 0;
    }
}
}   // namespace f4m_141d37f80
