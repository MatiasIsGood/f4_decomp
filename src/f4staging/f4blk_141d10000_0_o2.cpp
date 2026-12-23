// src/f4staging/f4blk_141d10000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11.h>

// @f4 0x141d100d0
namespace f4m_141d100d0 {
// Does nothing (an empty override or callback).
void FUN_141d100d0()
{
}
}   // namespace f4m_141d100d0

// @f4 0x141d100e0
namespace f4m_141d100e0 {
struct Arg1;
class Type_146a8cb18;
struct Type_146a8cb20;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41(unsigned int, unsigned int, unsigned int);
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69(unsigned __int64, unsigned int, unsigned int);
	virtual void V70();
	virtual void V71(unsigned int, unsigned int, void*);
};

struct Member1b40_Type_146a8cb20
{
	char data[0x8];
};

struct Type_146a8cb20
{
	char pad00[0x1b40];
	Member1b40_Type_146a8cb20 k1b40;
};

extern __declspec(thread) Type_146a8cb18* DAT_146a8cb18;
extern __declspec(thread) Type_146a8cb20* DAT_146a8cb20;
void FUN_141d16c00(unsigned int, unsigned char);

void FUN_141d100e0(void*, Arg1* apArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	FUN_141d16c00(0, 1);
	DAT_146a8cb18->V69(apArg1->u8, 0, 0);
	DAT_146a8cb18->V71(0, 1, &DAT_146a8cb20->k1b40);
	DAT_146a8cb18->V41((unsigned int)auiArg2, (unsigned int)auiArg3, (unsigned int)auiArg4);
}
}   // namespace f4m_141d100e0

// @f4 0x141d101a0
namespace f4m_141d101a0 {
enum DXGI_FORMAT { DXGI_FORMAT_UNKNOWN = 0, DXGI_FORMAT_R8G8B8A8_UNORM = 28 };
enum D3D11_SRV_DIMENSION {
  D3D11_SRV_DIMENSION_UNKNOWN = 0,
  D3D11_SRV_DIMENSION_TEXTURE2D = 4
};
struct D3D11_TEXTURE2D_DESC {
  unsigned Width, Height, MipLevels, ArraySize;
  DXGI_FORMAT Format;
  struct {
    unsigned Count, Quality;
  } SampleDesc;
  unsigned Usage, BindFlags, CPUAccessFlags, MiscFlags;
};
struct D3D11_TEX2D_SRV {
  unsigned MostDetailedMip, MipLevels;
};
struct D3D11_SHADER_RESOURCE_VIEW_DESC {
  DXGI_FORMAT Format;
  D3D11_SRV_DIMENSION ViewDimension;
  union {
    D3D11_TEX2D_SRV Texture2D;
    struct {
      unsigned MostDetailedMip, MipLevels, FirstArraySlice, ArraySize;
    } Texture2DArray;
  };
};
struct _GUID;
struct IUnknown {
  virtual long QueryInterface(const _GUID &, void **) = 0;
  virtual unsigned long AddRef() = 0;
  virtual unsigned long Release() = 0;
};
struct ID3D11Device;
struct ID3D11Buffer;
struct ID3D11Texture1D;
struct ID3D11Texture2D;
struct ID3D11Texture3D;
struct D3D11_BUFFER_DESC;
struct D3D11_TEXTURE1D_DESC;
struct D3D11_TEXTURE3D_DESC;
struct D3D11_SUBRESOURCE_DATA;
enum D3D11_RESOURCE_DIMENSION : unsigned;
struct ID3D11DeviceChild : IUnknown {
  virtual void GetDevice(ID3D11Device **) = 0;
  virtual long GetPrivateData(const _GUID &, unsigned *, void *) = 0;
  virtual long SetPrivateData(const _GUID &, unsigned, const void *) = 0;
  virtual long SetPrivateDataInterface(const _GUID &, const IUnknown *) = 0;
};
struct ID3D11Resource : ID3D11DeviceChild {
  virtual void GetType(D3D11_RESOURCE_DIMENSION *) = 0;
  virtual void SetEvictionPriority(unsigned) = 0;
  virtual unsigned GetEvictionPriority() = 0;
};
struct ID3D11Texture2D : ID3D11Resource {
  virtual void GetDesc(D3D11_TEXTURE2D_DESC *) = 0;
};
struct ID3D11ShaderResourceView : ID3D11DeviceChild {
  virtual void GetResource(ID3D11Resource **) = 0;
};
struct ID3D11Device : IUnknown {
  virtual long CreateBuffer(const D3D11_BUFFER_DESC *,
                            const D3D11_SUBRESOURCE_DATA *,
                            ID3D11Buffer **) = 0;
  virtual long CreateTexture1D(const D3D11_TEXTURE1D_DESC *,
                               const D3D11_SUBRESOURCE_DATA *,
                               ID3D11Texture1D **) = 0;
  virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC *,
                               const D3D11_SUBRESOURCE_DATA *,
                               ID3D11Texture2D **) = 0;
  virtual long CreateTexture3D(const D3D11_TEXTURE3D_DESC *,
                               const D3D11_SUBRESOURCE_DATA *,
                               ID3D11Texture3D **) = 0;
  virtual long CreateShaderResourceView(ID3D11Resource *,
                                        const D3D11_SHADER_RESOURCE_VIEW_DESC *,
                                        ID3D11ShaderResourceView **) = 0;
};
struct ID3D11DeviceContext;

namespace DirectX {
struct Image;
struct TexMetadata {
  size_t width, height, depth, arraySize, mipLevels;
  unsigned miscFlags;
  DXGI_FORMAT format;
  unsigned dimension;
};
struct Rect {
  size_t x, y, w, h;
  Rect(size_t left, size_t top, size_t width, size_t height)
      : x(left), y(top), w(width), h(height) {}
};
class ScratchImage {
public:
  size_t imageCount, allocationSize;
  TexMetadata metadata;
  Image *images;
  unsigned char *pixels;
  ScratchImage() : imageCount(0), allocationSize(0), images(0), pixels(0) {}
  const Image *GetImage(size_t, size_t, size_t) const;
  void Release();
  ~ScratchImage() { Release(); }
};
} // namespace DirectX

namespace DirectX {
long CaptureTexture(ID3D11Device *, ID3D11DeviceContext *, ID3D11Resource *,
                    ScratchImage &);
long CopyRectangle(const Image &, const Rect &, const Image &, unsigned long,
                   size_t, size_t);
long CreateTexture(ID3D11Device *, const Image *, size_t, const TexMetadata &,
                   ID3D11Resource **);
} // namespace DirectX
namespace BSGraphics {
class Texture {
public:
  ID3D11ShaderResourceView *view;
};
struct RendererData {
  char deviceState[0x48];
  ID3D11Device *device;
  ID3D11DeviceContext *context;
};
class Renderer {
public:
  bool bSkipNextPresent;
  void (*ResetRenderTargets)();
  RendererData Data;
  void GetTextureDimensions(Texture *texture, unsigned &width,
                            unsigned &height) {
    if (texture->view) {
      ID3D11Resource *resource;
      texture->view->GetResource(&resource);
      D3D11_TEXTURE2D_DESC desc;
      static_cast<ID3D11Texture2D *>(resource)->GetDesc(&desc);
      width = desc.Width;
      height = desc.Height;
      resource->Release();
    }
  }
  void CopyTexturesOffline(Texture *, unsigned, Texture **, const int *,
                           const int *);
};
} // namespace BSGraphics
extern ID3D11Device *DAT_14609bf88;

// src: PC_PDB_2019 0x141d101a0
void BSGraphics::Renderer::CopyTexturesOffline(Texture *apDst,
                                               unsigned auiTextureCount,
                                               Texture **apSrc,
                                               const int *aiDstX,
                                               const int *aiDstY) {
  ID3D11Resource *pdst;
  apDst->view->GetResource(&pdst);
  DirectX::ScratchImage dst;
  DirectX::CaptureTexture(Data.device, Data.context, pdst, dst);
  const DirectX::Image *destination = dst.GetImage(0, 0, 0);
  unsigned src_w, src_h;
  for (unsigned i = 0; i < auiTextureCount; ++i) {
    ID3D11Resource *psrc;
    apSrc[i]->view->GetResource(&psrc);
    DirectX::ScratchImage src;
    DirectX::CaptureTexture(Data.device, Data.context, psrc, src);
    const DirectX::Image *image = src.GetImage(0, 0, 0);
    GetTextureDimensions(apSrc[i], src_w, src_h);
    DirectX::Rect rect(0, 0, src_w, src_h);
    DirectX::CopyRectangle(*image, rect, *destination, 0x100000, aiDstX[i],
                           aiDstY[i]);
    psrc->Release();
  }
  ID3D11Resource *pnewTex = 0;
  DirectX::CreateTexture(Data.device, destination, 1, dst.metadata, &pnewTex);
  D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc;
  memset(static_cast<void *>(&SRVDesc), 0, sizeof(SRVDesc));
  SRVDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
  SRVDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
  SRVDesc.Texture2D.MipLevels = 1;
  DAT_14609bf88->CreateShaderResourceView(pnewTex, &SRVDesc, &apDst->view);
  pnewTex->Release();
  pdst->Release();
}
}   // namespace f4m_141d101a0

// @f4 0x141d10400
namespace f4m_141d10400 {
namespace BSGraphics {
class DomainShader;
class HullShader;
class PixelShader;
class Renderer;
class VertexShader;
}
namespace BSGraphics {
class Renderer {
public:
    void SetShaders(BSGraphics::VertexShader * apVShader, BSGraphics::HullShader * apHShader, BSGraphics::DomainShader * apDShader, BSGraphics::PixelShader * apPShader);
};
}

extern int64_t DAT_1461ddc68;
extern __declspec(thread) int64_t * DAT_146a8cb18;
extern __declspec(thread) int64_t DAT_146a8cb20;

// src: PC_PDB_2019 0x141d10400
void BSGraphics::Renderer::SetShaders(BSGraphics::VertexShader * apVShader, BSGraphics::HullShader * apHShader, BSGraphics::DomainShader * apDShader, BSGraphics::PixelShader * apPShader)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apVShader;
    uint8_t * a2 = (uint8_t *)apHShader;
    uint8_t * a3 = (uint8_t *)apDShader;
    uint8_t * a4 = (uint8_t *)apPShader;
    uint64_t v2;
    uint32_t *v3;
    uint64_t v5;
    int64_t v4;

        v4 = (DAT_146a8cb20 != 0) ? DAT_146a8cb20 + 0x1b70 : DAT_1461ddc68 + 0x1b70;
    v3 = (uint32_t *)(v4);
    v5 = 0;
    if (a1 != *(uint8_t **)(v4 + 0x688)) {
        v2 = v5;
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*DAT_146a8cb18 + 0x58))(DAT_146a8cb18,(a1 != (uint8_t *)0x0 ? *(uint64_t *)(a1 + 8) : v2),0,0);
        *v3 = *v3 | 0x20;
        *(uint8_t **)(v4 + 0x688) = a1;
    }
    if (a2 != *(uint8_t **)(v4 + 0x698)) {
        v2 = v5;
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*DAT_146a8cb18 + 0x1e0))(DAT_146a8cb18,(a2 != (uint8_t *)0x0 ? *(uint64_t *)(a2 + 8) : v2),0,0);
        *(uint8_t **)(v4 + 0x698) = a2;
    }
    if (a3 != *(uint8_t **)(v4 + 0x690)) {
        v2 = v5;
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*DAT_146a8cb18 + 0x200))(DAT_146a8cb18,(a3 != (uint8_t *)0x0 ? *(uint64_t *)(a3 + 8) : v2),0,0);
        *(uint8_t **)(v4 + 0x690) = a3;
    }
    if (a4 != *(uint8_t **)(v4 + 0x6a0)) {
        if (a4 != (uint8_t *)0x0) {
            v5 = *(uint64_t *)(a4 + 8);
        }
        (*(void (**)(int64_t *, uint64_t, uint64_t, uint64_t))(*DAT_146a8cb18 + 0x48))(DAT_146a8cb18,v5,0,0);
        *(uint8_t **)(v4 + 0x6a0) = a4;
    }
    if ((a2 == (uint8_t *)0x0) && (a3 == (uint8_t *)0x0)) {
        if (*(int *)(v4 + 0x6a8) == 4) {
            return;
        }
        *(uint32_t *)(v4 + 0x6a8) = 4;
    }
    else {
        if (*(int *)(v4 + 0x6a8) == 0x23) {
            return;
        }
        *(uint32_t *)(v4 + 0x6a8) = 0x23;
    }
    *v3 = *v3 | 0x40;
    return;
}
}   // namespace f4m_141d10400

// @f4 0x141d10580
namespace f4m_141d10580 {
struct BSIStream_141d10580 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct Shader_141d10580 {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint32_t size;
    uint32_t pad14;
    uint64_t f18;
    void* f20;
    uint64_t pad28;
    uint64_t f30;
    void* f38;
    uint64_t pad40;
    uint64_t f48;
    void* f50;
    uint64_t pad58;
    uint64_t f60;
    uint8_t f68[0x20];
    uint8_t bytecode[1];
};

struct D3DDevice_141d10580 {
    void** vtbl;
};

extern "C" {
    extern void* DAT_146505300[];
    extern D3DDevice_141d10580* DAT_14609bf88;
    uint32_t FUN_141cc5a20(void* traits, void* dst, uint32_t bytes);
    Shader_141d10580* FUN_141d168a0(uint32_t bytes);
}

struct Renderer_141d10580 {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10580
    Shader_141d10580* CreateShaderFromStream_141d10580(BSIStream_141d10580* stream);
};

Shader_141d10580* Renderer_141d10580::CreateShaderFromStream_141d10580(BSIStream_141d10580* stream) {
    Shader_141d10580* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        FUN_141cc5a20(traits, &magic, 4);
        if (magic == 0x11223344) {
            uint32_t size;
            FUN_141cc5a20(traits, &size, 4);
            s = FUN_141d168a0(size + 0x88);
            s->size = size;
            FUN_141cc5a20(traits, s, 4);
            FUN_141cc5a20(traits, &s->f60, 8);
            FUN_141cc5a20(traits, s->f68, 0x20);
            uint8_t flags[4];
            FUN_141cc5a20(traits, flags, 4);
            FUN_141cc5a20(traits, s->bytecode, size);
            if (flags[0]) {
                s->f18 = flags[0];
            } else {
                s->f18 = 0;
                s->f20 = DAT_146505300;
            }
            if (flags[1]) {
                s->f30 = flags[1];
            } else {
                s->f30 = 0;
                s->f38 = DAT_146505300;
            }
            if (flags[2]) {
                s->f48 = flags[2];
            } else {
                s->f48 = 0;
                s->f50 = DAT_146505300;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(DAT_14609bf88->vtbl[12]))(DAT_14609bf88, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace f4m_141d10580

// @f4 0x141d10700
namespace f4m_141d10700 {
// src: PC_PDB_2019 0x141d10700
//
// Creates a vertex shader object from a compiled byte-code buffer. The object and
// its copy of the byte code are one allocation; the constant groups fall back to
// the scratch buffer when the constant-buffer description does not ask for one.

namespace BSGraphics {
    struct ConstantGroup {
        unsigned __int64 uiData;   // +0x00
        void* pBuffer;             // +0x08
        unsigned __int64 uiUnused; // +0x10
    };

    struct VertexShader {
        unsigned int uiID;                    // +0x00
        void* pShader;                        // +0x08
        unsigned int uiByteCodeSize;          // +0x10
        ConstantGroup ConstantBuffers[3];     // +0x18
        unsigned __int64 uiShaderDesc;        // +0x60
        unsigned char ConstantTable[32];      // +0x68
    };

    class Renderer {
    public:
        VertexShader* CreateVertexShaderFromBuffer(void const* apBuffer, unsigned __int64 auiBufferSize,
                                                   unsigned int auiID, unsigned __int64 auiShaderDesc,
                                                   unsigned char* apConstantBuffer, unsigned char* apConstantTable);
    };

    void* AllocateUCodeBuffer(unsigned int auiSize);
}

extern char DAT_146505300;
extern void* DAT_14609bf88;

typedef long (*CreateVertexShaderProc)(void* apDevice, void const* apBuffer, unsigned __int64 auiBufferSize,
                                       void* apClassLinkage, void** appShader);

BSGraphics::VertexShader* BSGraphics::Renderer::CreateVertexShaderFromBuffer(void const* apBuffer, unsigned __int64 auiBufferSize,
                                                                            unsigned int auiID, unsigned __int64 auiShaderDesc,
                                                                            unsigned char* apConstantBuffer, unsigned char* apConstantTable)
{
    BSGraphics::VertexShader* pShader = nullptr;
    if (apBuffer && auiBufferSize) {
        pShader = (BSGraphics::VertexShader*)BSGraphics::AllocateUCodeBuffer(
            (unsigned int)(auiBufferSize + sizeof(BSGraphics::VertexShader)));
        pShader->uiByteCodeSize = (unsigned int)auiBufferSize;
        memcpy_s(pShader + 1, auiBufferSize, apBuffer, auiBufferSize);

        pShader->uiID = auiID;
        pShader->uiShaderDesc = auiShaderDesc;
        if (apConstantTable) {
            memcpy_s(pShader->ConstantTable, sizeof(pShader->ConstantTable), apConstantTable, sizeof(pShader->ConstantTable));
        } else {
            memset(pShader->ConstantTable, 0, sizeof(pShader->ConstantTable));
        }

        if (apConstantBuffer) {
            for (int i = 0; i < 3; ++i) {
                if (apConstantBuffer[i]) {
                    pShader->ConstantBuffers[i].uiData = apConstantBuffer[i];
                } else {
                    pShader->ConstantBuffers[i].uiData = 0;
                    pShader->ConstantBuffers[i].pBuffer = &DAT_146505300;
                }
            }
        } else {
            for (int i = 0; i < 3; ++i) {
                pShader->ConstantBuffers[i].uiData = 0;
                pShader->ConstantBuffers[i].pBuffer = &DAT_146505300;
            }
        }

        void** ppVtbl = *(void***)DAT_14609bf88;
        ((CreateVertexShaderProc)ppVtbl[12])(DAT_14609bf88, apBuffer, auiBufferSize, nullptr, &pShader->pShader);
    }

    return pShader;
}
}   // namespace f4m_141d10700

// @f4 0x141d10860
namespace f4m_141d10860 {
struct Listener {
    virtual void OnAttach();
    virtual void OnDetach();
    virtual void Notify();
};
struct ListenerEntry {
    const void* owner;
    Listener* listener;
};
struct NotificationDispatcher {
    void FUN_141d10860(const ListenerEntry& entry);
};

void NotificationDispatcher::FUN_141d10860(const ListenerEntry& entry)
{
    if (entry.listener)
        entry.listener->Notify();
}
}   // namespace f4m_141d10860

// @f4 0x141d10880
namespace f4m_141d10880 {
struct BSIStream_141d10880 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct Shader_141d10880 {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint32_t size;
    uint32_t pad14;
    uint64_t f18;
    void* f20;
    uint64_t pad28;
    uint64_t f30;
    void* f38;
    uint64_t pad40;
    uint64_t f48;
    void* f50;
    uint64_t pad58;
    uint64_t f60;
    uint8_t f68[0x20];
    uint8_t bytecode[1];
};

struct D3DDevice_141d10880 {
    void** vtbl;
};

extern "C" {
    extern void* DAT_146505880[];
    extern D3DDevice_141d10880* DAT_14609bf88;
    uint32_t FUN_141cc5a20(void* traits, void* dst, uint32_t bytes);
    Shader_141d10880* FUN_141d168a0(uint32_t bytes);
}

struct Renderer_141d10880 {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10880
    Shader_141d10880* CreateShaderFromStream_141d10880(BSIStream_141d10880* stream);
};

Shader_141d10880* Renderer_141d10880::CreateShaderFromStream_141d10880(BSIStream_141d10880* stream) {
    Shader_141d10880* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        FUN_141cc5a20(traits, &magic, 4);
        if (magic == 0x11223344) {
            uint32_t size;
            FUN_141cc5a20(traits, &size, 4);
            s = FUN_141d168a0(size + 0x88);
            s->size = size;
            FUN_141cc5a20(traits, s, 4);
            FUN_141cc5a20(traits, &s->f60, 8);
            FUN_141cc5a20(traits, s->f68, 0x20);
            uint8_t flags[4];
            FUN_141cc5a20(traits, flags, 4);
            FUN_141cc5a20(traits, s->bytecode, size);
            if (flags[0]) {
                s->f18 = flags[0];
            } else {
                s->f18 = 0;
                s->f20 = DAT_146505880;
            }
            if (flags[1]) {
                s->f30 = flags[1];
            } else {
                s->f30 = 0;
                s->f38 = DAT_146505880;
            }
            if (flags[2]) {
                s->f48 = flags[2];
            } else {
                s->f48 = 0;
                s->f50 = DAT_146505880;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(DAT_14609bf88->vtbl[16]))(DAT_14609bf88, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace f4m_141d10880

// @f4 0x141d10a10
namespace f4m_141d10a10 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct Container
{
    uint8_t unknown000[8];
    VirtualObject* object;
};

void FUN_141d10a10(void* context, Container* container)
{
    VirtualObject* object = container->object;
    if (object != NULL)
        object->unknown010();
}
}   // namespace f4m_141d10a10

// @f4 0x141d10a30
namespace f4m_141d10a30 {
struct BSIStream_141d10a30 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct Shader_141d10a30 {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint32_t size;
    uint32_t pad14;
    uint64_t f18;
    void* f20;
    uint64_t pad28;
    uint64_t f30;
    void* f38;
    uint64_t pad40;
    uint64_t f48;
    void* f50;
    uint64_t pad58;
    uint64_t f60;
    uint8_t f68[0x20];
    uint8_t bytecode[1];
};

struct D3DDevice_141d10a30 {
    void** vtbl;
};

extern "C" {
    extern void* DAT_146505a80[];
    extern D3DDevice_141d10a30* DAT_14609bf88;
    uint32_t FUN_141cc5a20(void* traits, void* dst, uint32_t bytes);
    Shader_141d10a30* FUN_141d168a0(uint32_t bytes);
}

struct Renderer_141d10a30 {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10a30
    Shader_141d10a30* CreateShaderFromStream_141d10a30(BSIStream_141d10a30* stream);
};

Shader_141d10a30* Renderer_141d10a30::CreateShaderFromStream_141d10a30(BSIStream_141d10a30* stream) {
    Shader_141d10a30* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        FUN_141cc5a20(traits, &magic, 4);
        if (magic == 0x11223344) {
            uint32_t size;
            FUN_141cc5a20(traits, &size, 4);
            s = FUN_141d168a0(size + 0x88);
            s->size = size;
            FUN_141cc5a20(traits, s, 4);
            FUN_141cc5a20(traits, &s->f60, 8);
            FUN_141cc5a20(traits, s->f68, 0x20);
            uint8_t flags[4];
            FUN_141cc5a20(traits, flags, 4);
            FUN_141cc5a20(traits, s->bytecode, size);
            if (flags[0]) {
                s->f18 = flags[0];
            } else {
                s->f18 = 0;
                s->f20 = DAT_146505a80;
            }
            if (flags[1]) {
                s->f30 = flags[1];
            } else {
                s->f30 = 0;
                s->f38 = DAT_146505a80;
            }
            if (flags[2]) {
                s->f48 = flags[2];
            } else {
                s->f48 = 0;
                s->f50 = DAT_146505a80;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(DAT_14609bf88->vtbl[17]))(DAT_14609bf88, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace f4m_141d10a30

// @f4 0x141d10bc0
namespace f4m_141d10bc0 {
// Forwards to the held object's third virtual when one is attached.
struct HeldObject
{
    virtual ~HeldObject();
    virtual void Unk01();
    virtual void Unk02();
};

struct Holder
{
    void* unk00;
    HeldObject* object;
};

void FUN_141d10bc0(void* context, Holder* holder)
{
    if (holder->object)
        holder->object->Unk02();
}
}   // namespace f4m_141d10bc0

// @f4 0x141d10be0
namespace f4m_141d10be0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern ID3D11Device* DAT_14609bf88;
extern float DAT_146505500[];

namespace BSGraphics {
class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

class PixelShader {
public:
    unsigned int uiID;
    ID3D11PixelShader* pShader;
    ConstantGroup ConstantBuffers[3];
    unsigned char ConstantTable[32]; // Shader constant lookup table.
};

class Renderer {
public:
    PixelShader* CreatePixelShaderFromBuffer(const void* apBuffer, size_t auiBufferSize,
        unsigned int auiID, unsigned char* apConstantBuffers, unsigned char* apConstantTable);
};

// src: PC_PDB_2019 0x141d10be0
PixelShader* Renderer::CreatePixelShaderFromBuffer(const void* apBuffer, size_t auiBufferSize,
    unsigned int auiID, unsigned char* apConstantBuffers, unsigned char* apConstantTable)
{
    PixelShader* shader = 0;
    if (apBuffer && auiBufferSize) {
        shader = static_cast<PixelShader*>(
            MemoryManager::GetSingleton().Allocate(sizeof(PixelShader), 0, false));
        shader->uiID = auiID;
        if (apConstantTable)
            memcpy_s(shader->ConstantTable, sizeof(shader->ConstantTable), apConstantTable, sizeof(shader->ConstantTable));
        else
            memset(shader->ConstantTable, 0, sizeof(shader->ConstantTable));

        if (apConstantBuffers) {
            for (unsigned int i = 0; i < 3; ++i) {
                if (apConstantBuffers[i]) {
                    shader->ConstantBuffers[i].pBuffer = reinterpret_cast<ID3D11Buffer*>(static_cast<uintptr_t>(apConstantBuffers[i]));
                } else {
                    shader->ConstantBuffers[i].pBuffer = 0;
                    shader->ConstantBuffers[i].pData = DAT_146505500;
                }
            }
        } else {
            for (unsigned int i = 0; i < 3; ++i) {
                shader->ConstantBuffers[i].pBuffer = 0;
                shader->ConstantBuffers[i].pData = DAT_146505500;
            }
        }

        DAT_14609bf88->CreatePixelShader(apBuffer, auiBufferSize, 0, &shader->pShader);
    }
    return shader;
}
}
}   // namespace f4m_141d10be0

// @f4 0x141d10d40
namespace f4m_141d10d40 {
struct BSIStream_141d10d40 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct PixelShader_141d10d40 {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint64_t f10;
    void* f18;
    uint64_t pad20;
    uint64_t f28;
    void* f30;
    uint64_t pad38;
    uint64_t f40;
    void* f48;
    uint64_t pad50;
    uint8_t f58[0x20];
};

struct D3DDevice_141d10d40 {
    void** vtbl;
};

extern "C" {
    extern uint8_t DAT_1438cc980[];
    extern uint32_t DAT_1438cce00;
    extern void* DAT_146505500[];
    extern D3DDevice_141d10d40* DAT_14609bf88;
    uint32_t FUN_141cc5a20(void* traits, void* dst, uint32_t bytes);
    PixelShader_141d10d40* FUN_141d1b0e0();
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void* FUN_141b0e470(void* mgr);
    void* FUN_141b13f70(void* heap, size_t size, size_t align);
    void FUN_141b14580(void* heap, void* ptr);
}

static inline void* GetMemMgr_141d10d40() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct Renderer_141d10d40 {
    // src: PC_PDB_2019 0x141d10d40
    PixelShader_141d10d40* CreatePixelShaderFromStream(BSIStream_141d10d40* stream);
};

PixelShader_141d10d40* Renderer_141d10d40::CreatePixelShaderFromStream(BSIStream_141d10d40* stream) {
    PixelShader_141d10d40* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        FUN_141cc5a20(traits, &magic, 4);
        if (magic == 0x11223344) {
            s = FUN_141d1b0e0();
            uint32_t size;
            FUN_141cc5a20(traits, &size, 4);
            FUN_141cc5a20(traits, s, 4);
            FUN_141cc5a20(traits, s->f58, 0x20);
            uint8_t flags[4];
            FUN_141cc5a20(traits, flags, 4);
            void* bc = FUN_141b13f70(FUN_141b0e470(GetMemMgr_141d10d40()), size, 8);
            FUN_141cc5a20(traits, bc, size);
            if (flags[0]) {
                s->f10 = flags[0];
            } else {
                s->f10 = 0;
                s->f18 = DAT_146505500;
            }
            if (flags[1]) {
                s->f28 = flags[1];
            } else {
                s->f28 = 0;
                s->f30 = DAT_146505500;
            }
            if (flags[2]) {
                s->f40 = flags[2];
            } else {
                s->f40 = 0;
                s->f48 = DAT_146505500;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(DAT_14609bf88->vtbl[15]))(DAT_14609bf88, bc, size, 0, &s->dxShader);
            FUN_141b14580(FUN_141b0e470(GetMemMgr_141d10d40()), bc);
        }
    }
    return s;
}
}   // namespace f4m_141d10d40

// @f4 0x141d10f10
namespace f4m_141d10f10 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct Container
{
    uint8_t unknown000[8];
    VirtualObject* object;
};

void FUN_141d10f10(void* context, Container* container)
{
    VirtualObject* object = container->object;
    if (object != NULL)
        object->unknown010();
}
}   // namespace f4m_141d10f10

// @f4 0x141d10f30
namespace f4m_141d10f30 {
struct ThreadLocalObject_141d10f30
{
    void** vtable;
};

extern __declspec(thread) ThreadLocalObject_141d10f30* DAT_146a8cb18;

void FUN_141d10f30()
{
    ((void (*)(ThreadLocalObject_141d10f30*, uint64_t, uint64_t, uint32_t))DAT_146a8cb18->vtable[9])(DAT_146a8cb18, 0, 0, 0);
}
}   // namespace f4m_141d10f30

// @f4 0x141d10f70
namespace f4m_141d10f70 {
class Type_146a8cb18;

class Type_146a8cb18
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69(unsigned int, unsigned int, unsigned int);
};

extern __declspec(thread) Type_146a8cb18* DAT_146a8cb18;

void FUN_141d10f70()
{
	DAT_146a8cb18->V69(0, 0, 0);
}
}   // namespace f4m_141d10f70

// @f4 0x141d10fb0
namespace f4m_141d10fb0 {
struct BSIStream_141d10fb0 {
    uint64_t pad00;
    uint8_t streamTraits[8];
    uint8_t valid;
};

struct Shader_141d10fb0 {
    uint32_t header;
    uint32_t pad04;
    void* dxShader;
    uint32_t size;
    uint32_t pad14;
    uint64_t f18;
    void* f20;
    uint64_t pad28;
    uint64_t f30;
    void* f38;
    uint64_t pad40;
    uint64_t f48;
    void* f50;
    uint64_t pad58;
    uint64_t f60;
    uint8_t f68[0x20];
    uint8_t bytecode[1];
};

struct D3DDevice_141d10fb0 {
    void** vtbl;
};

extern "C" {
    extern void* DAT_146505c80[];
    extern D3DDevice_141d10fb0* DAT_14609bf88;
    uint32_t FUN_141cc5a20(void* traits, void* dst, uint32_t bytes);
    Shader_141d10fb0* FUN_141d168a0(uint32_t bytes);
}

struct Renderer_141d10fb0 {
    // Reads compiled shader bytecode from a BSIStream and creates the D3D11 shader object.
    // src: PC_PDB_2019 0x141d10fb0
    Shader_141d10fb0* CreateShaderFromStream_141d10fb0(BSIStream_141d10fb0* stream);
};

Shader_141d10fb0* Renderer_141d10fb0::CreateShaderFromStream_141d10fb0(BSIStream_141d10fb0* stream) {
    Shader_141d10fb0* s = 0;
    if (stream->valid) {
        void* traits = stream->streamTraits;
        uint32_t magic;
        FUN_141cc5a20(traits, &magic, 4);
        if (magic == 0x11223344) {
            uint32_t size;
            FUN_141cc5a20(traits, &size, 4);
            s = FUN_141d168a0(size + 0x88);
            s->size = size;
            FUN_141cc5a20(traits, s, 4);
            FUN_141cc5a20(traits, &s->f60, 8);
            FUN_141cc5a20(traits, s->f68, 0x20);
            uint8_t flags[4];
            FUN_141cc5a20(traits, flags, 4);
            FUN_141cc5a20(traits, s->bytecode, size);
            if (flags[0]) {
                s->f18 = flags[0];
            } else {
                s->f18 = 0;
                s->f20 = DAT_146505c80;
            }
            if (flags[1]) {
                s->f30 = flags[1];
            } else {
                s->f30 = 0;
                s->f38 = DAT_146505c80;
            }
            if (flags[2]) {
                s->f48 = flags[2];
            } else {
                s->f48 = 0;
                s->f50 = DAT_146505c80;
            }
            typedef void (__fastcall *CreateShaderFn)(void* dev, void* bc, uint32_t sz, void* linkage, void** out);
            ((CreateShaderFn)(DAT_14609bf88->vtbl[18]))(DAT_14609bf88, s->bytecode, size, 0, &s->dxShader);
        }
    }
    return s;
}
}   // namespace f4m_141d10fb0
