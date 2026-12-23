// src/f4staging/f4blk_141d00000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdlib.h>
#include <stdint.h>
#include <atomic>
#include <d3d11.h>

// @f4 0x141d0f050
namespace f4m_141d0f050 {
struct ID3D11Device;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
struct ID3D11Texture2D;

namespace DirectX
{
    struct TexMetadata { uint64_t data[7]; };
    struct Image { uint64_t data[10]; };
    class ScratchImage
    {
    public:
        uint64_t data[12];
        ScratchImage() { data[0]=0; data[1]=0; data[9]=0; data[10]=0; }
        ~ScratchImage() { Release(); }
        void Release();
    };
    long LoadFromDDSFile(const wchar_t*, unsigned long, TexMetadata*, ScratchImage&);
    long LoadFromTGAFile(const wchar_t*, TexMetadata*, ScratchImage&);
    long LoadFromWICFile(const wchar_t*, unsigned long, TexMetadata*, ScratchImage&);
    long CreateShaderResourceView(ID3D11Device*, const Image*, size_t, const TexMetadata&, ID3D11ShaderResourceView**);
}

namespace BSGraphics
{
    enum class TextureFileFormat { Unknown = -1, Other = 0, PNG = 1, TGA = 2, WIC = 3, DDS = 4 };

    struct Texture
    {
        void* fields[6];
        unsigned int pendingRequests;
        unsigned int uiRefCount;
        unsigned int uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    struct RendererData
    {
        void* poolHolder;
        uint8_t pad[0x40];
        void* device;
    };

    struct Renderer
    {
        bool bSkipNextPresent;
        uint8_t pad01[7];
        void* ResetRenderTargets;
        RendererData Data;
        Texture* CreateTextureFromFile(char const*, TextureFileFormat, bool);
    };
}

extern unsigned int DAT_146541f88;
extern void* DAT_14609bf88;
extern "C" __declspec(dllimport) size_t __stdcall mbstowcs(wchar_t*, const char*, size_t);
extern "C" void* FUN_141d1e880(void*);

// src: PC_PDB_2019 0x141d0f050
BSGraphics::Texture* BSGraphics::Renderer::CreateTextureFromFile(char const* apFilename, BSGraphics::TextureFileFormat eFormat, bool abSupportUnorderedAccess)
{
    wchar_t pfilenameW[0x104];
    mbstowcs(pfilenameW, apFilename, 0x104);
    DirectX::ScratchImage image;
    DirectX::TexMetadata data;
    memset(&data, 0, sizeof(data));

    switch (eFormat)
    {
    case TextureFileFormat::DDS: DirectX::LoadFromDDSFile(pfilenameW, 0, &data, image); break;
    case TextureFileFormat::TGA: DirectX::LoadFromTGAFile(pfilenameW, &data, image); break;
    case TextureFileFormat::WIC:
    case TextureFileFormat::PNG:
    case TextureFileFormat::Other: DirectX::LoadFromWICFile(pfilenameW, 0, &data, image); break;
    default: break;
    }

    ID3D11ShaderResourceView* pview = 0;
    BSGraphics::Texture* presource = 0;
    ID3D11Device* dev = *(ID3D11Device**)((char*)this + 0x58);
    if (DirectX::CreateShaderResourceView(dev, (const DirectX::Image*)image.data[9], image.data[0], data, &pview) >= 0)
    {
        void* pool = *(void**)((char*)this + 0x18);
        void* raw = FUN_141d1e880(*(void**)((char*)pool + 0x90));
        if (raw)
        {
            ((unsigned long long*)raw)[0] = 0;
            ((unsigned long long*)raw)[1] = 0;
            ((unsigned long long*)raw)[2] = 0;
            ((unsigned long long*)raw)[3] = 0;
            ((unsigned long long*)raw)[4] = 0;
            ((unsigned long long*)raw)[5] = 0;
            ((unsigned long long*)raw)[6] = 0;
            Texture* tex = (Texture*)raw;
            tex->uiCreationFrame = DAT_146541f88;
            tex->uiMinLOD = 0; tex->uiDegradeLevel = 0; tex->usDesiredDegradeLevel = 0; tex->usFlags = 0;
            presource = (BSGraphics::Texture*)raw;
        }
        *(unsigned int*)((char*)presource + 0x34) = 1;
        *(void**)presource = pview;
        if (abSupportUnorderedAccess)
        {
            void* deviceChild;
            void** manager;
            ((void(__fastcall**)(ID3D11ShaderResourceView*, void**))*(void**)pview)[7](pview, &deviceChild);
            manager = (void**)DAT_14609bf88;
            ((void(__fastcall**)(void*, void*, void*, void*))*manager)[8](manager, deviceChild, 0, (char*)presource + 0x10);
            ((void(__fastcall**)(void*))*(void**)deviceChild)[2](deviceChild);
        }
    }
    return presource;
}
}   // namespace f4m_141d0f050

// @f4 0x141d0f210
namespace f4m_141d0f210 {
// BSGraphics::Renderer::GetTextureInfoFromFile  // src: PDB 1.10.155
// Reads a texture file's metadata (DDS, TGA or WIC) into arInfo_out.

namespace DirectX {
struct TexMetadata {
    size_t width;
    size_t height;
    size_t depth;
    size_t arraySize;
    size_t mipLevels;
    uint32_t miscFlags;
    uint32_t miscFlags2;
    uint32_t format;
    uint32_t dimension;
};
}

struct TextureInfo {  // src: PDB 1.10.155
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiMipmapLevels;
};

extern "C" int FUN_141d388e0(const wchar_t* filename, int flags, DirectX::TexMetadata* metadata);   // DirectX::GetMetadataFromDDSFile
extern "C" int FUN_141d3b340(const wchar_t* filename, DirectX::TexMetadata* metadata);               // DirectX::GetMetadataFromTGAFile
extern "C" int FUN_141d3cfa0(const wchar_t* filename, int flags, DirectX::TexMetadata* metadata);   // DirectX::GetMetadataFromWICFile

extern "C" char FUN_141d0f210(void* renderer, const char* filename, int format, TextureInfo* info)
{
    wchar_t filenameW[264];
    mbstowcs(filenameW, filename, 0x104);

    DirectX::TexMetadata data = { 0 };

    size_t width = 0;
    size_t height = 0;
    size_t mipLevels = 0;

    int result = 0;
    switch (format) {
    case 0:
    case 1:
    case 3:
        result = FUN_141d3cfa0(filenameW, 0, &data);
        break;
    case 2:
        result = FUN_141d3b340(filenameW, &data);
        break;
    case 4:
        result = FUN_141d388e0(filenameW, 0, &data);
        break;
    }
    if (result >= 0) {
        mipLevels = data.mipLevels;
        height = data.height;
        width = data.width;
    } else {
        return 0;
    }

    info->uiHeight = (uint32_t)height;
    info->uiWidth = (uint32_t)width;
    info->uiMipmapLevels = (uint32_t)mipLevels;
    return 1;
}
}   // namespace f4m_141d0f210

// @f4 0x141d0f2f0
namespace f4m_141d0f2f0 {
struct Arg1;
class Type_146a8cb18;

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
	virtual unsigned int V14(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned __int64);
};

extern __declspec(thread) Type_146a8cb18* DAT_146a8cb18;

unsigned char FUN_141d0f2f0(void*, Arg1* apArg1, unsigned int auiArg2, unsigned __int64 auiArg3)
{
	if (apArg1)
	{
	unsigned int r0 = DAT_146a8cb18->V14(apArg1->u8, 0, (unsigned int)auiArg2, 0, auiArg3);
	return !(unsigned int)r0;
	}
	return 0;
}
}   // namespace f4m_141d0f2f0

// @f4 0x141d0f350
namespace f4m_141d0f350 {
class DispatchInterface141d0f350_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

extern __declspec(thread) uint64_t DAT_146a8cb18;

void FUN_141d0f350(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        const uint64_t value341 = DAT_146a8cb18;
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value341);
        reinterpret_cast<DispatchInterface141d0f350_2c*>(value341)->Invoke(value201, 0);
    }
}
}   // namespace f4m_141d0f350

// @f4 0x141d0f390
namespace f4m_141d0f390 {
struct Node
{
    int minX;
    int minY;
    int unused;
    int maxX;
    int maxY;
    int flag;
};

struct Source
{
    void* vtable;
    void* handle;
};

class Dispatcher;
extern __declspec(thread) Dispatcher* DAT_146a8cb18;

class Dispatcher
{
public:
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void slot27() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void slot30() = 0;
    virtual void slot31() = 0;
    virtual void slot32() = 0;
    virtual void slot33() = 0;
    virtual void slot34() = 0;
    virtual void slot35() = 0;
    virtual void slot36() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void slot39() = 0;
    virtual void slot40() = 0;
    virtual void slot41() = 0;
    virtual void slot42() = 0;
    virtual void slot43() = 0;
    virtual void slot44() = 0;
    virtual void slot45() = 0;
    virtual void dispatch(void* a, int b, int c, int d, int e, void* f, int g, Node* h) = 0;
};

void FUN_141d0f390(void* self, Source* src, Source* dst, int a4, int a5, int a6, int a7)
{
    Node node;
    node.minX = a4;
    node.minY = a5;
    node.unused = 0;
    node.maxX = a6 + a4;
    node.maxY = a7 + a5;
    node.flag = 1;

    DAT_146a8cb18->dispatch(dst->handle, 0, a4, a5, 0, src->handle, 0, &node);
}
}   // namespace f4m_141d0f390

// @f4 0x141d0f440
namespace f4m_141d0f440 {
// Asks the source for an object (virtual slot 7 hands it back through an out pointer), passes it on with the
// caller's arguments to FUN_141d19050, then lets it go (virtual slot 2).
struct Handle
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Release();
};

struct Source
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Acquire(Handle** a_out);
};

void FUN_141d19050(Handle* a_handle, void* a_data, uint32_t a_index, bool a_flag1, bool a_flag2);

struct Forwarder
{
	void FUN_141d0f440(Source** a_source, void* a_data, uint32_t a_index, bool a_flag1, bool a_flag2);
};

void Forwarder::FUN_141d0f440(Source** a_source, void* a_data, uint32_t a_index, bool a_flag1, bool a_flag2)
{
	Handle* handle;
	(*a_source)->Acquire(&handle);
	FUN_141d19050(handle, a_data, a_index, a_flag1, a_flag2);
	handle->Release();
}
}   // namespace f4m_141d0f440

// @f4 0x141d0f4a0
namespace f4m_141d0f4a0 {
// A reference-counted object. The 32-bit reference count sits at offset 0x34; the
// state that precedes it is unknown.
struct RefObject {
    const void* vtable;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    volatile long refCount; // 0x34
};

static_assert(offsetof(RefObject, refCount) == 0x34, "refCount is at 0x34");

// Windows atomic increment; the compiler lowers a call to it to a locked increment.
extern "C" long __cdecl _InterlockedIncrement(volatile long* Addend);

// FUN_141d0f4a0: 5 bytes. Adds one reference to the object.
void FUN_141d0f4a0(void* owner, RefObject* object) {
    _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_141d0f4a0

// @f4 0x141d0f4b0
namespace f4m_141d0f4b0 {
uint64_t FUN_141d49b90(uint64_t);

void FUN_141d0f4b0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t atomicValue1 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg2 + 0x34)->fetch_sub(1) - 1);
    if (atomicValue1 != 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    FUN_141d49b90(value2);
    return;
}
}   // namespace f4m_141d0f4b0

// @f4 0x141d0f4d0
namespace f4m_141d0f4d0 {
struct Pair_141d0f4d0 { uint32_t first; uint32_t second; char pad[0x20]; };

struct Inner_141d0f4d0
{
	virtual void v00(); virtual void v01();
	virtual void Release();                         // +0x10 (slot 2)
	virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09();
	virtual void GetSize(Pair_141d0f4d0* out);      // +0x50 (slot 10)... fixed below
};

struct Outer_141d0f4d0
{
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
	virtual void v5(); virtual void v6();
	virtual void GetInner(Inner_141d0f4d0** out);   // +0x38 (slot 7)
};

void FUN_141d0f4d0(void* unused, Outer_141d0f4d0** holder, uint32_t* a, uint32_t* b)
{
	Outer_141d0f4d0* outer = *holder;
	if (outer) {
		Inner_141d0f4d0* inner;
		outer->GetInner(&inner);
		Pair_141d0f4d0 p;
		inner->GetSize(&p);
		*a = p.first;
		*b = p.second;
		inner->Release();
	}
}
}   // namespace f4m_141d0f4d0

// @f4 0x141d0f530
namespace f4m_141d0f530 {
class BSEventFlag;
namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    class Renderer
    {
    public:
        void GetTextureDimensions(Texture* apTexture, unsigned int& arWidth, unsigned int& arHeight, unsigned int& arMipCount);
    };
}

// src: PC_PDB_2019 0x141d0f530
void BSGraphics::Renderer::GetTextureDimensions(Texture* apTexture, unsigned int& arWidth,
                                               unsigned int& arHeight, unsigned int& arMipCount)
{
    if (apTexture->pSRView) {
        ID3D11Resource* resource;
        apTexture->pSRView->GetResource(&resource);
        D3D11_TEXTURE2D_DESC desc;
        static_cast<ID3D11Texture2D*>(resource)->GetDesc(&desc);
        arWidth = desc.Width;
        arHeight = desc.Height;
        arMipCount = desc.MipLevels;
        resource->Release();
    }
}
}   // namespace f4m_141d0f530

// @f4 0x141d0f5a0
namespace f4m_141d0f5a0 {
// D3D11 type declarations // src: reasoned

struct ID3D11Resource
{
    void **vtable;
};

struct ID3D11ShaderResourceView
{
    void **vtable;
};

struct D3D11_TEXTURE2D_DESC
{
    unsigned int Width;
    unsigned int Height;
    unsigned int MipLevels;
    unsigned int ArraySize;
    unsigned int Format;
    unsigned short Count;
    unsigned short Quality;
    unsigned int Usage;
    unsigned int BindFlags;
    unsigned int CPUAccessFlags;
    unsigned int MiscFlags;
};

struct BSGraphics_Texture // src: PDB 1.10.155
{
    ID3D11ShaderResourceView *pSRView;
};

// BSGraphics::Renderer::GetTextureDimensions // src: PDB 1.10.155
void __fastcall FUN_141d0f5a0(
    void *thisPtr,
    BSGraphics_Texture *apTexture,
    unsigned int *arWidth,
    unsigned int *arHeight,
    unsigned int *arMipCount,
    unsigned int *arArrayCount)
{
    D3D11_TEXTURE2D_DESC desc;
    ID3D11Resource *presource;
    if (apTexture->pSRView != nullptr)
    {
        ((void(__fastcall *)(ID3D11ShaderResourceView *, ID3D11Resource **))apTexture->pSRView->vtable[7])(
            apTexture->pSRView, &presource);
        ((void(__fastcall *)(ID3D11Resource *, D3D11_TEXTURE2D_DESC *))presource->vtable[10])(
            presource, &desc);
        *arWidth = desc.Width;
        *arHeight = desc.Height;
        *arMipCount = desc.MipLevels;
        *arArrayCount = desc.ArraySize;
        ((void(__fastcall *)(ID3D11Resource *))presource->vtable[2])(presource);
    }
}
}   // namespace f4m_141d0f5a0

// @f4 0x141d0f620
namespace f4m_141d0f620 {
class BSEventFlag;
namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData;
    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    enum Format : int { FORMAT_UNKNOWN = 0 };

    class Renderer
    {
    public:
        Format GetTextureFormat(Texture* apTexture);
    };
}

// src: PC_PDB_2019 0x141d0f620
BSGraphics::Format BSGraphics::Renderer::GetTextureFormat(Texture* apTexture)
{
    Format format = FORMAT_UNKNOWN;
    if (apTexture->pSRView) {
        ID3D11Resource* resource;
        apTexture->pSRView->GetResource(&resource);
        D3D11_TEXTURE2D_DESC desc;
        static_cast<ID3D11Texture2D*>(resource)->GetDesc(&desc);
        format = static_cast<Format>(desc.Format);
        resource->Release();

    }
    return format;
}
}   // namespace f4m_141d0f620

// @f4 0x141d0f680
namespace f4m_141d0f680 {
class BSEventFlag;
namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short height, width;
        unsigned char mipCount, format, flags, tileMode;
    };

    struct TextureStreamData
    {
        struct MipRecord { unsigned char data[24]; };
        unsigned char unk00[5];
        unsigned char mipCount;
        unsigned char unk06[2];
        MipRecord mips[1];

        const unsigned int* MipSizes() const
        {
            return reinterpret_cast<const unsigned int*>(mips + mipCount);
        }
    };

    class Texture
    {
    public:
        ID3D11ShaderResourceView* pSRView;
        ID3D11Texture2D* pTexture2D;
        ID3D11UnorderedAccessView* pUAView;
        TextureStreamData* pStreamData;
        BSEventFlag* pRequestEventToWait;
        TextureHeader Header;
        unsigned int PendingRequests, uiRefCount, uiCreationFrame;
        unsigned char uiMinLOD, uiDegradeLevel, usDesiredDegradeLevel, usFlags;
    };

    void GetMipSizes(unsigned int*, const TextureHeader&);
    class Renderer
    {
    public:
        unsigned int GetTextureDataSize(const Texture* apTexture);
    };
}

// src: PC_PDB_2019 0x141d0f680
unsigned int BSGraphics::Renderer::GetTextureDataSize(const Texture* apTexture)
{
    unsigned int total = 0;
    if (apTexture) {
        if (apTexture->pStreamData) {
            const unsigned int* sizes = apTexture->pStreamData->MipSizes();
            for (unsigned int mip = apTexture->uiDegradeLevel; mip < apTexture->pStreamData->mipCount; ++mip)
                total += sizes[mip];
        } else {
            unsigned int uimipsizes[16];
            GetMipSizes(uimipsizes, apTexture->Header);
            for (unsigned int mip = 0; mip < apTexture->Header.mipCount; ++mip)
                total += uimipsizes[mip];
            if (apTexture->pTexture2D) {
                D3D11_TEXTURE2D_DESC desc;
                apTexture->pTexture2D->GetDesc(&desc);
                total *= desc.ArraySize;
            }
        }
    }
    return total;
}
}   // namespace f4m_141d0f680

// @f4 0x141d0f7e0
namespace f4m_141d0f7e0 {
void FUN_141d0f680();

void FUN_141d0f7e0(void)
{
    FUN_141d0f680();
    return;
}
}   // namespace f4m_141d0f7e0

// @f4 0x141d0f7f0
namespace f4m_141d0f7f0 {
// movzx eax, byte ptr [rdx + 0x3c]. // src: reasoned name

unsigned char FUN_141d0f7f0(void* self, void* a2)
{
    return *(unsigned char*)((char*)a2 + 0x3c);
}
}   // namespace f4m_141d0f7f0

// @f4 0x141d0fd70
namespace f4m_141d0fd70 {
// src: PC_PDB_2019 0x141d0fd70
struct D3D11_TEXTURE2D_DESC
{
    unsigned int Width;
    unsigned int Height;
    unsigned int MipLevels;
    unsigned int ArraySize;
    unsigned int Format;
    unsigned int SampleCount;
    unsigned int SampleQuality;
    unsigned int Usage;
    unsigned int BindFlags;
    unsigned int CPUAccessFlags;
    unsigned int MiscFlags;
};

struct ID3D11Texture2DStandIn
{
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetDevice() = 0;
    virtual void GetPrivateData() = 0;
    virtual void SetPrivateData() = 0;
    virtual void SetPrivateDataInterface() = 0;
    virtual void GetType() = 0;
    virtual void SetEvictionPriority() = 0;
    virtual void GetEvictionPriority() = 0;
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* pDesc) = 0;
};

namespace BSGraphics
{
    struct TextureHeader
    {
        unsigned short uiHeight;
        unsigned short uiWidth;
        unsigned char ucMipCount;
        unsigned char ucFormat;
        unsigned short usFlags;
    };

    class Texture
    {
    public:
        void* pTexture00;
        ID3D11Texture2DStandIn* pTexture;
        void* pResource10;
        void* pResource18;
        void* pResource20;
        TextureHeader Header;
    };

    Texture* CreateTextureArrayHelper(D3D11_TEXTURE2D_DESC& arDesc, const TextureHeader& arHeader);

    class Renderer
    {
    public:
        Texture* CreateTextureArrayEmpty(Texture* apTexture, unsigned int auiCount, unsigned int auiMipCount);
    };

    Texture* Renderer::CreateTextureArrayEmpty(Texture* apTexture, unsigned int auiCount, unsigned int auiMipCount)
    {
        if (auiCount)
        {
            D3D11_TEXTURE2D_DESC desc;
            apTexture->pTexture->GetDesc(&desc);
            desc.ArraySize *= auiCount;
            TextureHeader hdr = apTexture->Header;
            desc.MipLevels = auiMipCount;
            hdr.ucMipCount = static_cast<unsigned char>(auiMipCount);
            return CreateTextureArrayHelper(desc, hdr);
        }
        return 0;
    }
}
}   // namespace f4m_141d0fd70

// @f4 0x141d0fdf0
namespace f4m_141d0fdf0 {
struct Arg1;
struct Localm38;
class Type2_8;

struct Member28_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	Type2_8* p8;
	char pad10[0x18];
	Member28_Arg1 k28;
};

struct Localm38
{
	char pad00[0xc];
	unsigned int uc;
	char pad10[0x20];
};

class Type2_8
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
	virtual void V10(void*);
};

unsigned int FUN_141d18f10(void*, void*);

unsigned int FUN_141d0fdf0(void*, Arg1* apArg1, unsigned int auiArg2)
{
	Localm38 kLocalm38;
	if ((unsigned int)auiArg2)
	{
	apArg1->p8->V10(&kLocalm38);
	kLocalm38.uc = kLocalm38.uc * (unsigned int)auiArg2;
	unsigned int r1 = FUN_141d18f10(&kLocalm38, &apArg1->k28);
	return (unsigned int)r1;
	}
	return 0;
}
}   // namespace f4m_141d0fdf0

// @f4 0x141d0fe50
namespace f4m_141d0fe50 {
struct DXGI_SAMPLE_DESC
{
    uint32_t Count;
    uint32_t Quality;
};

struct D3D11_TEXTURE2D_DESC
{
    uint32_t Width;
    uint32_t Height;
    uint32_t MipLevels;
    uint32_t ArraySize;
    uint32_t Format;
    DXGI_SAMPLE_DESC SampleDesc;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
};

namespace BSGraphics
{
    class Texture;

    struct TextureHeader
    {
        uint16_t uiHeight;      // 0
        uint16_t uiWidth;       // 2
        uint8_t uiMipCount;     // 4
        uint8_t uiFormat;       // 5
        uint8_t uiFlags;        // 6
        uint8_t uiTilemode;     // 7
    };

    Texture* CreateTextureArrayHelper(D3D11_TEXTURE2D_DESC& arDesc, const TextureHeader& arHeader);

    class Renderer
    {
    public:
        Texture* CreateTextureArrayEmpty(const TextureHeader& arHeader, unsigned int auiSliceCount, unsigned int auiMipCount);
    };

    // src: PC_PDB_2019 0x141d0fe50
    Texture* Renderer::CreateTextureArrayEmpty(const TextureHeader& arHeader, unsigned int auiSliceCount, unsigned int auiMipCount)
    {
        Texture* result = 0;
        if (auiSliceCount)
        {
            D3D11_TEXTURE2D_DESC desc;
            desc.Width = arHeader.uiWidth;
            desc.Height = arHeader.uiHeight;
            desc.MipLevels = auiMipCount;
            desc.ArraySize = ((arHeader.uiFlags & 1) ? 6 : 1) * auiSliceCount;
            desc.Format = arHeader.uiFormat;
            desc.SampleDesc.Count = 1;
            desc.SampleDesc.Quality = 0;
            desc.Usage = 0;
            desc.BindFlags = 8;
            desc.CPUAccessFlags = 0;
            desc.MiscFlags = (arHeader.uiFlags & 1) << 2;
            result = CreateTextureArrayHelper(desc, arHeader);
        }
        return result;
    }
}
}   // namespace f4m_141d0fe50

// @f4 0x141d0fee0
namespace f4m_141d0fee0 {
struct Arg1;

struct Arg1
{
	char pad00[0x4];
	unsigned char u4;
};

void FUN_141d0fe50(unsigned __int64, Arg1*, unsigned __int64, unsigned int);

void FUN_141d0fee0(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	FUN_141d0fe50(auiArg0, apArg1, auiArg2, apArg1->u4);
}
}   // namespace f4m_141d0fee0

// @f4 0x141d0fef0
namespace f4m_141d0fef0 {
namespace BSTextureStreamer
{
struct ChunkDesc
{
    unsigned char pad0[0x12];
    unsigned short usMipLevel;   // 0x12
    unsigned char pad14[4];
};

struct TextureDescHeader
{
    unsigned char pad0[0xc];
    unsigned char ucDataFileIndex;  // 0x0c
    unsigned char ucChunkCount;     // 0x0d
    unsigned char pad0e[2];

    ChunkDesc* FUN_141caec60();     // QChunkA
};

struct ChunkReadDesc
{
    unsigned int* puiUncompressedSizesA;
    void* pDestinationBase;
    unsigned short usChunkCount;
    unsigned short usDataFileIndex;
    unsigned short usFirstDesiredChunk;
    unsigned short usLastDesiredChunk;
};
}

namespace BSGraphics
{
struct TextureHeader
{
    unsigned char pad0[4];
    unsigned char ucMipCount;
    unsigned char pad5[3];
};

struct Texture
{
    void* pSRView;
    void* pTexture2D;
    void* pUAView;
    void* pStreamData;
    void* pRequestEventToWait;
    TextureHeader Header;
};

void GetChunkSizes(unsigned int* apuiSizes, const BSTextureStreamer::ChunkDesc* apChunks, unsigned int auiCount);

struct Renderer
{
    bool CreateStreamingTextureArraySlice(Texture* apTexture, const BSTextureStreamer::TextureDescHeader& arInDesc, BSTextureStreamer::ChunkReadDesc& arOutDesc, unsigned int auiSlice);
};

// src: PC_PDB_2019 0x141d0fef0
bool Renderer::CreateStreamingTextureArraySlice(Texture* apTexture, const BSTextureStreamer::TextureDescHeader& arInDesc, BSTextureStreamer::ChunkReadDesc& arOutDesc, unsigned int auiSlice)
{
    GetChunkSizes(arOutDesc.puiUncompressedSizesA, const_cast<BSTextureStreamer::TextureDescHeader&>(arInDesc).FUN_141caec60(), arInDesc.ucChunkCount);
    arOutDesc.pDestinationBase = 0;
    arOutDesc.usChunkCount = arInDesc.ucChunkCount;
    arOutDesc.usDataFileIndex = arInDesc.ucDataFileIndex;
    unsigned int last = arInDesc.ucChunkCount - 1;
    unsigned int mips = apTexture->Header.ucMipCount - 1;
    unsigned int level = const_cast<BSTextureStreamer::TextureDescHeader&>(arInDesc).FUN_141caec60()[last].usMipLevel;
    if (level < mips)
        mips = level;
    while (last != 0)
    {
        if (const_cast<BSTextureStreamer::TextureDescHeader&>(arInDesc).FUN_141caec60()[last - 1].usMipLevel < mips)
            break;
        --last;
    }
    arOutDesc.usLastDesiredChunk = (unsigned short)last;
    arOutDesc.usFirstDesiredChunk = 0;
    return true;
}
}
}   // namespace f4m_141d0fef0

// @f4 0x141d0ffc0
namespace f4m_141d0ffc0 {
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* a_section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* a_section);

struct D3D11_TEXTURE2D_DESC
{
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

struct D3D11_BOX;

struct ID3D11Resource
{
    virtual long __stdcall QueryInterface(const void* a_iid, void** a_object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall GetDevice(void** a_device) = 0;
    virtual long __stdcall GetPrivateData(const void* a_guid, uint32_t* a_size, void* a_data) = 0;
    virtual long __stdcall SetPrivateData(const void* a_guid, uint32_t a_size, const void* a_data) = 0;
    virtual long __stdcall SetPrivateDataInterface(const void* a_guid, const void* a_data) = 0;
    virtual void __stdcall GetType(uint32_t* a_type) = 0;
    virtual void __stdcall SetEvictionPriority(uint32_t a_priority) = 0;
    virtual uint32_t __stdcall GetEvictionPriority() = 0;
};

struct ID3D11Texture2D : ID3D11Resource
{
    virtual void __stdcall GetDesc(D3D11_TEXTURE2D_DESC* a_desc) = 0;
};

struct ID3D11DeviceContext
{
    virtual long __stdcall QueryInterface(const void* a_iid, void** a_object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall GetDevice(void** a_device) = 0;
    virtual long __stdcall GetPrivateData(const void* a_guid, uint32_t* a_size, void* a_data) = 0;
    virtual long __stdcall SetPrivateData(const void* a_guid, uint32_t a_size, const void* a_data) = 0;
    virtual long __stdcall SetPrivateDataInterface(const void* a_guid, const void* a_data) = 0;
    virtual void __stdcall VSSetConstantBuffers() = 0;
    virtual void __stdcall PSSetShaderResources() = 0;
    virtual void __stdcall PSSetShader() = 0;
    virtual void __stdcall PSSetSamplers() = 0;
    virtual void __stdcall VSSetShader() = 0;
    virtual void __stdcall DrawIndexed() = 0;
    virtual void __stdcall Draw() = 0;
    virtual void __stdcall Map() = 0;
    virtual void __stdcall Unmap() = 0;
    virtual void __stdcall PSSetConstantBuffers() = 0;
    virtual void __stdcall IASetInputLayout() = 0;
    virtual void __stdcall IASetVertexBuffers() = 0;
    virtual void __stdcall IASetIndexBuffer() = 0;
    virtual void __stdcall DrawIndexedInstanced() = 0;
    virtual void __stdcall DrawInstanced() = 0;
    virtual void __stdcall GSSetConstantBuffers() = 0;
    virtual void __stdcall GSSetShader() = 0;
    virtual void __stdcall IASetPrimitiveTopology() = 0;
    virtual void __stdcall VSSetShaderResources() = 0;
    virtual void __stdcall VSSetSamplers() = 0;
    virtual void __stdcall Begin() = 0;
    virtual void __stdcall End() = 0;
    virtual void __stdcall GetData() = 0;
    virtual void __stdcall SetPredication() = 0;
    virtual void __stdcall GSSetShaderResources() = 0;
    virtual void __stdcall GSSetSamplers() = 0;
    virtual void __stdcall OMSetRenderTargets() = 0;
    virtual void __stdcall OMSetRenderTargetsAndUnorderedAccessViews() = 0;
    virtual void __stdcall OMSetBlendState() = 0;
    virtual void __stdcall OMSetDepthStencilState() = 0;
    virtual void __stdcall SOSetTargets() = 0;
    virtual void __stdcall DrawAuto() = 0;
    virtual void __stdcall DrawIndexedInstancedIndirect() = 0;
    virtual void __stdcall DrawInstancedIndirect() = 0;
    virtual void __stdcall Dispatch() = 0;
    virtual void __stdcall DispatchIndirect() = 0;
    virtual void __stdcall RSSetState() = 0;
    virtual void __stdcall RSSetViewports() = 0;
    virtual void __stdcall RSSetScissorRects() = 0;
    virtual void __stdcall CopySubresourceRegion(ID3D11Resource* a_dst, uint32_t a_dstSubresource, uint32_t a_dstX,
        uint32_t a_dstY, uint32_t a_dstZ, ID3D11Resource* a_src, uint32_t a_srcSubresource, const D3D11_BOX* a_srcBox) = 0;
};

struct RendererThreadContext
{
    ID3D11DeviceContext* context;
};

extern __declspec(thread) RendererThreadContext DAT_146a8cb18;

struct Texture
{
    void* unk00;
    ID3D11Texture2D* texture;
};

struct TextureArrayOwner
{
    uint64_t unk0000;
    uint64_t unk0008;
    uint64_t unk0010;
    uint64_t unk0018;
    uint64_t unk0020;
    uint64_t unk0028;
    uint64_t unk0030;
    uint64_t unk0038;
    uint64_t unk0040;
    uint64_t unk0048;
    uint64_t unk0050;
    uint64_t unk0058;
    uint64_t unk0060;
    uint64_t unk0068;
    uint64_t unk0070;
    uint64_t unk0078;
    uint64_t unk0080;
    uint64_t unk0088;
    uint64_t unk0090;
    uint64_t unk0098;
    uint64_t unk00A0;
    uint64_t unk00A8;
    uint64_t unk00B0;
    uint64_t unk00B8;
    uint64_t unk00C0;
    uint64_t unk00C8;
    uint64_t unk00D0;
    uint64_t unk00D8;
    uint64_t unk00E0;
    uint64_t unk00E8;
    uint64_t unk00F0;
    uint64_t unk00F8;
    uint64_t unk0100;
    uint64_t unk0108;
    uint64_t unk0110;
    uint64_t unk0118;
    uint64_t unk0120;
    uint64_t unk0128;
    uint64_t unk0130;
    uint64_t unk0138;
    uint64_t unk0140;
    uint64_t unk0148;
    uint64_t unk0150;
    uint64_t unk0158;
    uint64_t unk0160;
    uint64_t unk0168;
    uint64_t unk0170;
    uint64_t unk0178;
    uint64_t unk0180;
    uint64_t unk0188;
    uint64_t unk0190;
    uint64_t unk0198;
    uint64_t unk01A0;
    uint64_t unk01A8;
    uint64_t unk01B0;
    uint64_t unk01B8;
    uint64_t unk01C0;
    uint64_t unk01C8;
    uint64_t unk01D0;
    uint64_t unk01D8;
    uint64_t unk01E0;
    uint64_t unk01E8;
    uint64_t unk01F0;
    uint64_t unk01F8;
    uint64_t unk0200;
    uint64_t unk0208;
    uint64_t unk0210;
    uint64_t unk0218;
    uint64_t unk0220;
    uint64_t unk0228;
    uint64_t unk0230;
    uint64_t unk0238;
    uint64_t unk0240;
    uint64_t unk0248;
    uint64_t unk0250;
    uint64_t unk0258;
    uint64_t unk0260;
    uint64_t unk0268;
    uint64_t unk0270;
    uint64_t unk0278;
    uint64_t unk0280;
    uint64_t unk0288;
    uint64_t unk0290;
    uint64_t unk0298;
    uint64_t unk02A0;
    uint64_t unk02A8;
    uint64_t unk02B0;
    uint64_t unk02B8;
    uint64_t unk02C0;
    uint64_t unk02C8;
    uint64_t unk02D0;
    uint64_t unk02D8;
    uint64_t unk02E0;
    uint64_t unk02E8;
    uint64_t unk02F0;
    uint64_t unk02F8;
    uint64_t unk0300;
    uint64_t unk0308;
    uint64_t unk0310;
    uint64_t unk0318;
    uint64_t unk0320;
    uint64_t unk0328;
    uint64_t unk0330;
    uint64_t unk0338;
    uint64_t unk0340;
    uint64_t unk0348;
    uint64_t unk0350;
    uint64_t unk0358;
    uint64_t unk0360;
    uint64_t unk0368;
    uint64_t unk0370;
    uint64_t unk0378;
    uint64_t unk0380;
    uint64_t unk0388;
    uint64_t unk0390;
    uint64_t unk0398;
    uint64_t unk03A0;
    uint64_t unk03A8;
    uint64_t unk03B0;
    uint64_t unk03B8;
    uint64_t unk03C0;
    uint64_t unk03C8;
    uint64_t unk03D0;
    uint64_t unk03D8;
    uint64_t unk03E0;
    uint64_t unk03E8;
    uint64_t unk03F0;
    uint64_t unk03F8;
    uint64_t unk0400;
    uint64_t unk0408;
    uint64_t unk0410;
    uint64_t unk0418;
    uint64_t unk0420;
    uint64_t unk0428;
    uint64_t unk0430;
    uint64_t unk0438;
    uint64_t unk0440;
    uint64_t unk0448;
    uint64_t unk0450;
    uint64_t unk0458;
    uint64_t unk0460;
    uint64_t unk0468;
    uint64_t unk0470;
    uint64_t unk0478;
    uint64_t unk0480;
    uint64_t unk0488;
    uint64_t unk0490;
    uint64_t unk0498;
    uint64_t unk04A0;
    uint64_t unk04A8;
    uint64_t unk04B0;
    uint64_t unk04B8;
    uint64_t unk04C0;
    uint64_t unk04C8;
    uint64_t unk04D0;
    uint64_t unk04D8;
    uint64_t unk04E0;
    uint64_t unk04E8;
    uint64_t unk04F0;
    uint64_t unk04F8;
    uint64_t unk0500;
    uint64_t unk0508;
    uint64_t unk0510;
    uint64_t unk0518;
    uint64_t unk0520;
    uint64_t unk0528;
    uint64_t unk0530;
    uint64_t unk0538;
    uint64_t unk0540;
    uint64_t unk0548;
    uint64_t unk0550;
    uint64_t unk0558;
    uint64_t unk0560;
    uint64_t unk0568;
    uint64_t unk0570;
    uint64_t unk0578;
    uint64_t unk0580;
    uint64_t unk0588;
    uint64_t unk0590;
    uint64_t unk0598;
    uint64_t unk05A0;
    uint64_t unk05A8;
    uint64_t unk05B0;
    uint64_t unk05B8;
    uint64_t unk05C0;
    uint64_t unk05C8;
    uint64_t unk05D0;
    uint64_t unk05D8;
    uint64_t unk05E0;
    uint64_t unk05E8;
    uint64_t unk05F0;
    uint64_t unk05F8;
    uint64_t unk0600;
    uint64_t unk0608;
    uint64_t unk0610;
    uint64_t unk0618;
    uint64_t unk0620;
    uint64_t unk0628;
    uint64_t unk0630;
    uint64_t unk0638;
    uint64_t unk0640;
    uint64_t unk0648;
    uint64_t unk0650;
    uint64_t unk0658;
    uint64_t unk0660;
    uint64_t unk0668;
    uint64_t unk0670;
    uint64_t unk0678;
    uint64_t unk0680;
    uint64_t unk0688;
    uint64_t unk0690;
    uint64_t unk0698;
    uint64_t unk06A0;
    uint64_t unk06A8;
    uint64_t unk06B0;
    uint64_t unk06B8;
    uint64_t unk06C0;
    uint64_t unk06C8;
    uint64_t unk06D0;
    uint64_t unk06D8;
    uint64_t unk06E0;
    uint64_t unk06E8;
    uint64_t unk06F0;
    uint64_t unk06F8;
    uint64_t unk0700;
    uint64_t unk0708;
    uint64_t unk0710;
    uint64_t unk0718;
    uint64_t unk0720;
    uint64_t unk0728;
    uint64_t unk0730;
    uint64_t unk0738;
    uint64_t unk0740;
    uint64_t unk0748;
    uint64_t unk0750;
    uint64_t unk0758;
    uint64_t unk0760;
    uint64_t unk0768;
    uint64_t unk0770;
    uint64_t unk0778;
    uint64_t unk0780;
    uint64_t unk0788;
    uint64_t unk0790;
    uint64_t unk0798;
    uint64_t unk07A0;
    uint64_t unk07A8;
    uint64_t unk07B0;
    uint64_t unk07B8;
    uint64_t unk07C0;
    uint64_t unk07C8;
    uint64_t unk07D0;
    uint64_t unk07D8;
    uint64_t unk07E0;
    uint64_t unk07E8;
    uint64_t unk07F0;
    uint64_t unk07F8;
    uint64_t unk0800;
    uint64_t unk0808;
    uint64_t unk0810;
    uint64_t unk0818;
    uint64_t unk0820;
    uint64_t unk0828;
    uint64_t unk0830;
    uint64_t unk0838;
    uint64_t unk0840;
    uint64_t unk0848;
    uint64_t unk0850;
    uint64_t unk0858;
    uint64_t unk0860;
    uint64_t unk0868;
    uint64_t unk0870;
    uint64_t unk0878;
    uint64_t unk0880;
    uint64_t unk0888;
    uint64_t unk0890;
    uint64_t unk0898;
    uint64_t unk08A0;
    uint64_t unk08A8;
    uint64_t unk08B0;
    uint64_t unk08B8;
    uint64_t unk08C0;
    uint64_t unk08C8;
    uint64_t unk08D0;
    uint64_t unk08D8;
    uint64_t unk08E0;
    uint64_t unk08E8;
    uint64_t unk08F0;
    uint64_t unk08F8;
    uint64_t unk0900;
    uint64_t unk0908;
    uint64_t unk0910;
    uint64_t unk0918;
    uint64_t unk0920;
    uint64_t unk0928;
    uint64_t unk0930;
    uint64_t unk0938;
    uint64_t unk0940;
    uint64_t unk0948;
    uint64_t unk0950;
    uint64_t unk0958;
    uint64_t unk0960;
    uint64_t unk0968;
    uint64_t unk0970;
    uint64_t unk0978;
    uint64_t unk0980;
    uint64_t unk0988;
    uint64_t unk0990;
    uint64_t unk0998;
    uint64_t unk09A0;
    uint64_t unk09A8;
    uint64_t unk09B0;
    uint64_t unk09B8;
    uint64_t unk09C0;
    uint64_t unk09C8;
    uint64_t unk09D0;
    uint64_t unk09D8;
    uint64_t unk09E0;
    uint64_t unk09E8;
    uint64_t unk09F0;
    uint64_t unk09F8;
    uint64_t unk0A00;
    uint64_t unk0A08;
    uint64_t unk0A10;
    uint64_t unk0A18;
    uint64_t unk0A20;
    uint64_t unk0A28;
    uint64_t unk0A30;
    uint64_t unk0A38;
    uint64_t unk0A40;
    uint64_t unk0A48;
    uint64_t unk0A50;
    uint64_t unk0A58;
    uint64_t unk0A60;
    uint64_t unk0A68;
    uint64_t unk0A70;
    uint64_t unk0A78;
    uint64_t unk0A80;
    uint64_t unk0A88;
    uint64_t unk0A90;
    uint64_t unk0A98;
    uint64_t unk0AA0;
    uint64_t unk0AA8;
    uint64_t unk0AB0;
    uint64_t unk0AB8;
    uint64_t unk0AC0;
    uint64_t unk0AC8;
    uint64_t unk0AD0;
    uint64_t unk0AD8;
    uint64_t unk0AE0;
    uint64_t unk0AE8;
    uint64_t unk0AF0;
    uint64_t unk0AF8;
    uint64_t unk0B00;
    uint64_t unk0B08;
    uint64_t unk0B10;
    uint64_t unk0B18;
    uint64_t unk0B20;
    uint64_t unk0B28;
    uint64_t unk0B30;
    uint64_t unk0B38;
    uint64_t unk0B40;
    uint64_t unk0B48;
    uint64_t unk0B50;
    uint64_t unk0B58;
    uint64_t unk0B60;
    uint64_t unk0B68;
    uint64_t unk0B70;
    uint64_t unk0B78;
    uint64_t unk0B80;
    uint64_t unk0B88;
    uint64_t unk0B90;
    uint64_t unk0B98;
    uint64_t unk0BA0;
    uint64_t unk0BA8;
    uint64_t unk0BB0;
    uint64_t unk0BB8;
    uint64_t unk0BC0;
    uint64_t unk0BC8;
    uint64_t unk0BD0;
    uint64_t unk0BD8;
    uint64_t unk0BE0;
    uint64_t unk0BE8;
    uint64_t unk0BF0;
    uint64_t unk0BF8;
    uint64_t unk0C00;
    uint64_t unk0C08;
    uint64_t unk0C10;
    uint64_t unk0C18;
    uint64_t unk0C20;
    uint64_t unk0C28;
    uint64_t unk0C30;
    uint64_t unk0C38;
    uint64_t unk0C40;
    uint64_t unk0C48;
    uint64_t unk0C50;
    uint64_t unk0C58;
    uint64_t unk0C60;
    uint64_t unk0C68;
    uint64_t unk0C70;
    uint64_t unk0C78;
    uint64_t unk0C80;
    uint64_t unk0C88;
    uint64_t unk0C90;
    uint64_t unk0C98;
    uint64_t unk0CA0;
    uint64_t unk0CA8;
    uint64_t unk0CB0;
    uint64_t unk0CB8;
    uint64_t unk0CC0;
    uint64_t unk0CC8;
    uint64_t unk0CD0;
    uint64_t unk0CD8;
    uint64_t unk0CE0;
    uint64_t unk0CE8;
    uint64_t unk0CF0;
    uint64_t unk0CF8;
    uint64_t unk0D00;
    uint64_t unk0D08;
    uint64_t unk0D10;
    uint64_t unk0D18;
    uint64_t unk0D20;
    uint64_t unk0D28;
    uint64_t unk0D30;
    uint64_t unk0D38;
    uint64_t unk0D40;
    uint64_t unk0D48;
    uint64_t unk0D50;
    uint64_t unk0D58;
    uint64_t unk0D60;
    uint64_t unk0D68;
    uint64_t unk0D70;
    uint64_t unk0D78;
    uint64_t unk0D80;
    uint64_t unk0D88;
    uint64_t unk0D90;
    uint64_t unk0D98;
    uint64_t unk0DA0;
    uint64_t unk0DA8;
    uint64_t unk0DB0;
    uint64_t unk0DB8;
    uint64_t unk0DC0;
    uint64_t unk0DC8;
    uint64_t unk0DD0;
    uint64_t unk0DD8;
    uint64_t unk0DE0;
    uint64_t unk0DE8;
    uint64_t unk0DF0;
    uint64_t unk0DF8;
    uint64_t unk0E00;
    uint64_t unk0E08;
    uint64_t unk0E10;
    uint64_t unk0E18;
    uint64_t unk0E20;
    uint64_t unk0E28;
    uint64_t unk0E30;
    uint64_t unk0E38;
    uint64_t unk0E40;
    uint64_t unk0E48;
    uint64_t unk0E50;
    uint64_t unk0E58;
    uint64_t unk0E60;
    uint64_t unk0E68;
    uint64_t unk0E70;
    uint64_t unk0E78;
    uint64_t unk0E80;
    uint64_t unk0E88;
    uint64_t unk0E90;
    uint64_t unk0E98;
    uint64_t unk0EA0;
    uint64_t unk0EA8;
    uint64_t unk0EB0;
    uint64_t unk0EB8;
    uint64_t unk0EC0;
    uint64_t unk0EC8;
    uint64_t unk0ED0;
    uint64_t unk0ED8;
    uint64_t unk0EE0;
    uint64_t unk0EE8;
    uint64_t unk0EF0;
    uint64_t unk0EF8;
    uint64_t unk0F00;
    uint64_t unk0F08;
    uint64_t unk0F10;
    uint64_t unk0F18;
    uint64_t unk0F20;
    uint64_t unk0F28;
    uint64_t unk0F30;
    uint64_t unk0F38;
    uint64_t unk0F40;
    uint64_t unk0F48;
    uint64_t unk0F50;
    uint64_t unk0F58;
    uint64_t unk0F60;
    uint64_t unk0F68;
    uint64_t unk0F70;
    uint64_t unk0F78;
    uint64_t unk0F80;
    uint64_t unk0F88;
    uint64_t unk0F90;
    uint64_t unk0F98;
    uint64_t unk0FA0;
    uint64_t unk0FA8;
    uint64_t unk0FB0;
    uint64_t unk0FB8;
    uint64_t unk0FC0;
    uint64_t unk0FC8;
    uint64_t unk0FD0;
    uint64_t unk0FD8;
    uint64_t unk0FE0;
    uint64_t unk0FE8;
    uint64_t unk0FF0;
    uint64_t unk0FF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    uint64_t unk1B70;
    uint64_t unk1B78;
    uint64_t unk1B80;
    uint64_t unk1B88;
    uint64_t unk1B90;
    uint64_t unk1B98;
    uint64_t unk1BA0;
    uint64_t unk1BA8;
    uint64_t unk1BB0;
    uint64_t unk1BB8;
    uint64_t unk1BC0;
    uint64_t unk1BC8;
    uint64_t unk1BD0;
    uint64_t unk1BD8;
    uint64_t unk1BE0;
    uint64_t unk1BE8;
    uint64_t unk1BF0;
    uint64_t unk1BF8;
    uint64_t unk1C00;
    uint64_t unk1C08;
    uint64_t unk1C10;
    uint64_t unk1C18;
    uint64_t unk1C20;
    uint64_t unk1C28;
    uint64_t unk1C30;
    uint64_t unk1C38;
    uint64_t unk1C40;
    uint64_t unk1C48;
    uint64_t unk1C50;
    uint64_t unk1C58;
    uint64_t unk1C60;
    uint64_t unk1C68;
    uint64_t unk1C70;
    uint64_t unk1C78;
    uint64_t unk1C80;
    uint64_t unk1C88;
    uint64_t unk1C90;
    uint64_t unk1C98;
    uint64_t unk1CA0;
    uint64_t unk1CA8;
    uint64_t unk1CB0;
    uint64_t unk1CB8;
    uint64_t unk1CC0;
    uint64_t unk1CC8;
    uint64_t unk1CD0;
    uint64_t unk1CD8;
    uint64_t unk1CE0;
    uint64_t unk1CE8;
    uint64_t unk1CF0;
    uint64_t unk1CF8;
    uint64_t unk1D00;
    uint64_t unk1D08;
    uint64_t unk1D10;
    uint64_t unk1D18;
    uint64_t unk1D20;
    uint64_t unk1D28;
    uint64_t unk1D30;
    uint64_t unk1D38;
    uint64_t unk1D40;
    uint64_t unk1D48;
    uint64_t unk1D50;
    uint64_t unk1D58;
    uint64_t unk1D60;
    uint64_t unk1D68;
    uint64_t unk1D70;
    uint64_t unk1D78;
    uint64_t unk1D80;
    uint64_t unk1D88;
    uint64_t unk1D90;
    uint64_t unk1D98;
    uint64_t unk1DA0;
    uint64_t unk1DA8;
    uint64_t unk1DB0;
    uint64_t unk1DB8;
    uint64_t unk1DC0;
    uint64_t unk1DC8;
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    uint64_t unk1DE0;
    uint64_t unk1DE8;
    uint64_t unk1DF0;
    uint64_t unk1DF8;
    uint64_t unk1E00;
    uint64_t unk1E08;
    uint64_t unk1E10;
    uint64_t unk1E18;
    uint64_t unk1E20;
    uint64_t unk1E28;
    uint64_t unk1E30;
    uint64_t unk1E38;
    uint64_t unk1E40;
    uint64_t unk1E48;
    uint64_t unk1E50;
    uint64_t unk1E58;
    uint64_t unk1E60;
    uint64_t unk1E68;
    uint64_t unk1E70;
    uint64_t unk1E78;
    uint64_t unk1E80;
    uint64_t unk1E88;
    uint64_t unk1E90;
    uint64_t unk1E98;
    uint64_t unk1EA0;
    uint64_t unk1EA8;
    uint64_t unk1EB0;
    uint64_t unk1EB8;
    uint64_t unk1EC0;
    uint64_t unk1EC8;
    uint64_t unk1ED0;
    uint64_t unk1ED8;
    uint64_t unk1EE0;
    uint64_t unk1EE8;
    uint64_t unk1EF0;
    uint64_t unk1EF8;
    uint64_t unk1F00;
    uint64_t unk1F08;
    uint64_t unk1F10;
    uint64_t unk1F18;
    uint64_t unk1F20;
    uint64_t unk1F28;
    uint64_t unk1F30;
    uint64_t unk1F38;
    uint64_t unk1F40;
    uint64_t unk1F48;
    uint64_t unk1F50;
    uint64_t unk1F58;
    uint64_t unk1F60;
    uint64_t unk1F68;
    uint64_t unk1F70;
    uint64_t unk1F78;
    uint64_t unk1F80;
    uint64_t unk1F88;
    uint64_t unk1F90;
    uint64_t unk1F98;
    uint64_t unk1FA0;
    uint64_t unk1FA8;
    uint64_t unk1FB0;
    uint64_t unk1FB8;
    uint64_t unk1FC0;
    uint64_t unk1FC8;
    uint64_t unk1FD0;
    uint64_t unk1FD8;
    uint64_t unk1FE0;
    uint64_t unk1FE8;
    uint64_t unk1FF0;
    uint64_t unk1FF8;
    uint64_t unk2000;
    uint64_t unk2008;
    uint64_t unk2010;
    uint64_t unk2018;
    uint64_t unk2020;
    uint64_t unk2028;
    uint64_t unk2030;
    uint64_t unk2038;
    uint64_t unk2040;
    uint64_t unk2048;
    uint64_t unk2050;
    uint64_t unk2058;
    uint64_t unk2060;
    uint64_t unk2068;
    uint64_t unk2070;
    uint64_t unk2078;
    uint64_t unk2080;
    uint64_t unk2088;
    uint64_t unk2090;
    uint64_t unk2098;
    uint64_t unk20A0;
    uint64_t unk20A8;
    uint64_t unk20B0;
    uint64_t unk20B8;
    uint64_t unk20C0;
    uint64_t unk20C8;
    uint64_t unk20D0;
    uint64_t unk20D8;
    uint64_t unk20E0;
    uint64_t unk20E8;
    uint64_t unk20F0;
    uint64_t unk20F8;
    uint64_t unk2100;
    uint64_t unk2108;
    uint64_t unk2110;
    uint64_t unk2118;
    uint64_t unk2120;
    uint64_t unk2128;
    uint64_t unk2130;
    uint64_t unk2138;
    uint64_t unk2140;
    uint64_t unk2148;
    uint64_t unk2150;
    uint64_t unk2158;
    uint64_t unk2160;
    uint64_t unk2168;
    uint64_t unk2170;
    uint64_t unk2178;
    uint64_t unk2180;
    uint64_t unk2188;
    uint64_t unk2190;
    uint64_t unk2198;
    uint64_t unk21A0;
    uint64_t unk21A8;
    uint64_t unk21B0;
    uint64_t unk21B8;
    uint64_t unk21C0;
    uint64_t unk21C8;
    uint64_t unk21D0;
    uint64_t unk21D8;
    uint64_t unk21E0;
    uint64_t unk21E8;
    uint64_t unk21F0;
    uint64_t unk21F8;
    uint64_t unk2200;
    uint64_t unk2208;
    uint64_t unk2210;
    uint64_t unk2218;
    uint64_t unk2220;
    uint64_t unk2228;
    uint64_t unk2230;
    uint64_t unk2238;
    uint64_t unk2240;
    uint64_t unk2248;
    uint64_t unk2250;
    uint64_t unk2258;
    uint64_t unk2260;
    uint64_t unk2268;
    uint64_t unk2270;
    uint64_t unk2278;
    uint64_t unk2280;
    uint64_t unk2288;
    uint64_t unk2290;
    uint64_t unk2298;
    uint64_t unk22A0;
    uint64_t unk22A8;
    uint64_t unk22B0;
    uint64_t unk22B8;
    uint64_t unk22C0;
    uint64_t unk22C8;
    uint64_t unk22D0;
    uint64_t unk22D8;
    uint64_t unk22E0;
    uint64_t unk22E8;
    uint64_t unk22F0;
    uint64_t unk22F8;
    uint64_t unk2300;
    uint64_t unk2308;
    uint64_t unk2310;
    uint64_t unk2318;
    uint64_t unk2320;
    uint64_t unk2328;
    uint64_t unk2330;
    uint64_t unk2338;
    uint64_t unk2340;
    uint64_t unk2348;
    uint64_t unk2350;
    uint64_t unk2358;
    uint64_t unk2360;
    uint64_t unk2368;
    uint64_t unk2370;
    uint64_t unk2378;
    uint64_t unk2380;
    uint64_t unk2388;
    uint64_t unk2390;
    uint64_t unk2398;
    uint64_t unk23A0;
    uint64_t unk23A8;
    uint64_t unk23B0;
    uint64_t unk23B8;
    uint64_t unk23C0;
    uint64_t unk23C8;
    uint64_t unk23D0;
    uint64_t unk23D8;
    uint64_t unk23E0;
    uint64_t unk23E8;
    uint64_t unk23F0;
    uint64_t unk23F8;
    uint64_t unk2400;
    uint64_t unk2408;
    uint64_t unk2410;
    uint64_t unk2418;
    uint64_t unk2420;
    uint64_t unk2428;
    uint64_t unk2430;
    uint64_t unk2438;
    uint64_t unk2440;
    uint64_t unk2448;
    uint64_t unk2450;
    uint64_t unk2458;
    uint64_t unk2460;
    uint64_t unk2468;
    uint64_t unk2470;
    uint64_t unk2478;
    uint64_t unk2480;
    uint64_t unk2488;
    uint64_t unk2490;
    uint64_t unk2498;
    uint64_t unk24A0;
    uint64_t unk24A8;
    uint64_t unk24B0;
    uint64_t unk24B8;
    uint64_t unk24C0;
    uint64_t unk24C8;
    uint64_t unk24D0;
    uint64_t unk24D8;
    uint64_t unk24E0;
    uint64_t unk24E8;
    uint64_t unk24F0;
    uint64_t unk24F8;
    uint64_t unk2500;
    uint64_t unk2508;
    uint64_t unk2510;
    uint64_t unk2518;
    uint64_t unk2520;
    uint64_t unk2528;
    uint64_t unk2530;
    uint64_t unk2538;
    uint64_t unk2540;
    uint64_t unk2548;
    uint64_t unk2550;
    uint64_t unk2558;
    uint64_t unk2560;
    uint64_t unk2568;
    uint64_t unk2570;
    uint64_t unk2578;
    uint64_t unk2580;
    uint64_t unk2588;
    _RTL_CRITICAL_SECTION textureLock;

    void FUN_141d0ffc0(Texture* a_source, Texture* a_destination, uint32_t a_slice);
};

void TextureArrayOwner::FUN_141d0ffc0(Texture* a_source, Texture* a_destination, uint32_t a_slice)
{
    ID3D11Texture2D* destination = a_destination->texture;
    ID3D11Texture2D* source = a_source->texture;

    D3D11_TEXTURE2D_DESC desc;
    destination->GetDesc(&desc);

    uint32_t count = desc.MipLevels;
    uint32_t subresource = count * a_slice;
    if (desc.MiscFlags & 4) {
        count *= 6;
    }

    EnterCriticalSection(&textureLock);
    for (uint32_t i = 0; i < count; ++i) {
        DAT_146a8cb18.context->CopySubresourceRegion(destination, subresource, 0, 0, 0, source, i, 0);
        ++subresource;
    }
    LeaveCriticalSection(&textureLock);
}
}   // namespace f4m_141d0ffc0
