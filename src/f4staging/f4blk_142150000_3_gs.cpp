// src/f4staging/f4blk_142150000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <type_traits>

// @f4 0x142153120
namespace f4m_142153120 {
namespace Scaleform {
namespace Render {
namespace D3D1x {
class HAL {
    unsigned char renderState[0x38688];
    ID3D11Device* pDevice;
    unsigned char shaderState[0x4d8];
    ID3D11Buffer* pConstantBuffers[8];

public:
    bool createConstantBuffers();
};

// src: PC_PDB_2019 0x142153120
bool HAL::createConstantBuffers() {
    // CreateBuffer stores its owned references directly in the slots used by teardown.
    memset(pConstantBuffers, 0, sizeof(pConstantBuffers));
    D3D11_BUFFER_DESC desc = {};
    for (unsigned index = 0; index < 8; ++index) {
        desc.ByteWidth = 0x40c0;
        desc.Usage = D3D11_USAGE_DYNAMIC;
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        if (FAILED(pDevice->CreateBuffer(&desc, nullptr, &pConstantBuffers[index])))
            return false;
    }
    return true;
}
}
}
}
}   // namespace f4m_142153120

// @f4 0x142153200
namespace f4m_142153200 {
namespace Scaleform
{
template <class T>
class Ptr
{
public:
    Ptr() : pObject(nullptr) {}
    explicit Ptr(T* object) : pObject(object) {}
    void Release()
    {
        if (pObject)
            pObject->Release();
    }

    void Pick(T* object)
    {
        Release();
        pObject = object;
    }

    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }
    T*& GetRawRef() { return pObject; }

private:
    T* pObject;
};

struct AllocInfo
{
    unsigned StatId;
};

// src: reasoned name for the allocation category shared by both buffers.
enum { StatRender_RenderBuffer_Mem = 72 };

struct MemoryHeap;
struct MemoryHeapVTable
{
    typedef void (*Slot)(MemoryHeap*);
    Slot precedingMethods[14];
    void* (*AllocAutoHeap)(MemoryHeap*, const void*, size_t, const AllocInfo*);
};

struct MemoryHeap
{
    const MemoryHeapVTable* Methods;
};

extern "C" MemoryHeap* DAT_146577eb0;

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();
    RefCountImplCore() : RefCount(1) {}

private:
    volatile int RefCount;
};

namespace Render
{
template <class T>
struct Size
{
    T Width;
    T Height;

    Size() {}
    Size(T width, T height) : Width(width), Height(height) {}

    Size& operator=(const Size& other)
    {
        Width = other.Width;
        Height = other.Height;
        return *this;
    }
};

struct RenderBufferManager;
class TextureManager;

enum RenderBufferType
{
    RBuffer_Default = 1,
    RBuffer_DepthStencil = 5
};

class RenderBuffer;
struct RenderBufferVTable
{
    void* (*DeletingDestructor)(RenderBuffer*, unsigned);
    void (*AddRef)(RenderBuffer*);
    void (*Release)(RenderBuffer*);
};

// src: reasoned identification of the RenderBuffer, RenderTarget, and DepthStencilBuffer tables.
extern "C" const RenderBufferVTable DAT_142ebb990;
extern "C" const RenderBufferVTable DAT_142ebb9a8;
extern "C" const RenderBufferVTable DAT_142ebb9d8;

class RenderBuffer : public RefCountImplCore
{
public:
    virtual ~RenderBuffer();
    virtual void AddRef();

    virtual void Release();

protected:
    RenderBuffer(const RenderBufferVTable& methods, RenderBufferType type, RenderBufferManager* manager,
                 const Size<unsigned long>& size)
    {
        SetMethods(methods);
        Type = type;
        pManager = manager;
        pData = nullptr;
        BufferSize = Size<unsigned long>(size.Width, size.Height);
    }

    RenderBuffer(RenderBufferType type, unsigned long width, unsigned long height)
        : Type(type), pManager(nullptr), pData(nullptr), BufferSize(width, height)
    {
    }

    void SetMethods(const RenderBufferVTable& methods)
    {
        // These constructors install the external class tables on the refcount base.
        const RenderBufferVTable* table = &methods;
        memcpy(static_cast<RefCountImplCore*>(this), &table, sizeof(table));
    }

    void* operator new(size_t size, const void* owner) throw()
    {
        const AllocInfo info = {StatRender_RenderBuffer_Mem};
        MemoryHeap* heap = DAT_146577eb0;
        return heap->Methods->AllocAutoHeap(heap, owner, size, &info);
    }

    void operator delete(void* object);
    void operator delete(void* object, const void* owner);

    RenderBufferType Type;
    RenderBufferManager* pManager;
    class RenderTargetData* pData;
    Size<unsigned long> BufferSize;
};

struct ViewRect
{
    int x1;
    int y1;
    int x2;
    int y2;

    void SetSize(unsigned long width, unsigned long height)
    {
        x2 = width;
        y2 = height;
        x1 = y1 = 0;
    }

    int Width() const { return x2 - x1; }
    int Height() const { return y2 - y1; }
};

class RenderTarget : public RenderBuffer
{
public:
    RenderTarget(RenderBufferManager* manager, RenderBufferType type, const Size<unsigned long>& size)
        : RenderBuffer(DAT_142ebb990, type, manager, size)
    {
        SetMethods(DAT_142ebb9a8);
        Rect.SetSize(size.Width, size.Height);
    }

    const Size<unsigned long> GetSize() const
    {
        Size<unsigned long> size;
        size.Height = Rect.Height();
        size.Width = Rect.Width();
        return size;
    }

    using RenderBuffer::operator new;
    using RenderBuffer::operator delete;
    ViewRect Rect;
};

class DepthStencilBuffer : public RenderBuffer
{
public:
    DepthStencilBuffer(unsigned long width, unsigned long height)
        : RenderBuffer(RBuffer_DepthStencil, width, height)
    {
        SetMethods(DAT_142ebb9d8);
    }

    using RenderBuffer::operator new;
    using RenderBuffer::operator delete;
};

static_assert(sizeof(RenderTarget) == 0x40, "RenderTarget layout");
static_assert(sizeof(DepthStencilBuffer) == 0x30, "DepthStencilBuffer layout");

// src: reasoned name for the default RGBA texture format.
enum ImageFormat { Image_R8G8B8A8 = 1 };

struct RenderBufferManager
{
    virtual ~RenderBufferManager();
    virtual bool Initialize(TextureManager*, ImageFormat, const Size<unsigned long>&);
};

namespace D3D1x
{
class TextureManager;

class RenderTargetData
{
public:
    static void UpdateData(RenderBuffer*, ID3D11View*, DepthStencilBuffer*, ID3D11View*);
};

class HAL;
struct HALVTable
{
    typedef void (*Slot)(HAL*);
    Slot precedingMethods[20];
    RenderTarget* (*GetRenderTarget)(HAL*);
    Slot renderTargetMethods[2];
    bool (*SetRenderTarget)(HAL*, RenderTarget*, bool);
};

class HAL
{
public:
    virtual bool createDefaultRenderBuffer();

private:
    std::aligned_storage<0x98, 8>::type RenderHALState;
    Ptr<RenderBufferManager> pRenderBufferManager;
    std::aligned_storage<0x385e0, 8>::type ShaderHALState;
    ID3D11Device* pDevice;
    ID3D11DeviceContext* pDeviceContext;
    Ptr<ID3D11RenderTargetView> pRenderTargetView;
    Ptr<ID3D11DepthStencilView> pDepthStencilView;
    std::aligned_storage<544, 8>::type Cache;
    std::aligned_storage<240, 8>::type RSync;
    Ptr<D3D1x::TextureManager> pTextureManager;

    const HALVTable* GetMethods() const { return *reinterpret_cast<const HALVTable* const*>(this); }
};

// src: PC_PDB_2019 0x142153200
bool HAL::createDefaultRenderBuffer()
{
    Size<unsigned long> rtSize;
    if (GetMethods()->GetRenderTarget(this))
    {
        rtSize = GetMethods()->GetRenderTarget(this)->GetSize();
    }
    else
    {
        Ptr<ID3D11RenderTargetView> prtView;
        Ptr<ID3D11DepthStencilView> pdsView;
        Ptr<ID3D11Resource> prenderTarget;
        Ptr<ID3D11Resource> pdepthStencilTarget;

        pDeviceContext->OMGetRenderTargets(1, &prtView.GetRawRef(), &pdsView.GetRawRef());
        prtView->GetResource(&prenderTarget.GetRawRef());
        D3D11_TEXTURE2D_DESC rtDesc;
        static_cast<ID3D11Texture2D*>(prenderTarget.GetPtr())->GetDesc(&rtDesc);
        rtSize = Size<unsigned long>(rtDesc.Width, rtDesc.Height);
        Ptr<DepthStencilBuffer> depthStencil;
        Ptr<RenderTarget> renderTarget(new (this) RenderTarget(nullptr, RBuffer_Default, rtSize));

        if (pdsView.GetPtr())
        {
            prtView->GetResource(&pdepthStencilTarget.GetRawRef());
            D3D11_TEXTURE2D_DESC dsDesc;
            static_cast<ID3D11Texture2D*>(pdepthStencilTarget.GetPtr())->GetDesc(&dsDesc);
            const unsigned long width = dsDesc.Width;
            const unsigned long height = dsDesc.Height;
            depthStencil.Pick(new (this) DepthStencilBuffer(width, height));
        }

        RenderTargetData::UpdateData(renderTarget.GetPtr(), prtView.GetPtr(), depthStencil.GetPtr(),
                                     pdsView.GetPtr());
        if (!GetMethods()->SetRenderTarget(this, renderTarget.GetPtr(), true))
        {
            depthStencil.Release();
            renderTarget.Release();
            pdepthStencilTarget.Release();
            prenderTarget.Release();
            pdsView.Release();
            prtView.Release();
            return false;
        }
        depthStencil.Release();
        renderTarget.Release();
        pdepthStencilTarget.Release();
        prenderTarget.Release();
        pdsView.Release();
        prtView.Release();
    }
    return pRenderBufferManager->Initialize(reinterpret_cast<Render::TextureManager*>(pTextureManager.GetPtr()),
                                            Image_R8G8B8A8, rtSize);
}
}
}
}
}   // namespace f4m_142153200

// @f4 0x1421534f0
namespace f4m_1421534f0 {
typedef int BOOL;
typedef long HRESULT;
typedef unsigned char UINT8;

enum D3D11_DEPTH_WRITE_MASK
{
    D3D11_DEPTH_WRITE_MASK_ZERO = 0,
    D3D11_DEPTH_WRITE_MASK_ALL = 1
};

enum D3D11_COMPARISON_FUNC
{
    D3D11_COMPARISON_NEVER = 1
};

enum D3D11_STENCIL_OP
{
    D3D11_STENCIL_OP_KEEP = 1
};

struct D3D11_DEPTH_STENCILOP_DESC
{
    D3D11_STENCIL_OP StencilFailOp;
    D3D11_STENCIL_OP StencilDepthFailOp;
    D3D11_STENCIL_OP StencilPassOp;
    D3D11_COMPARISON_FUNC StencilFunc;
};

struct D3D11_DEPTH_STENCIL_DESC
{
    BOOL DepthEnable;
    D3D11_DEPTH_WRITE_MASK DepthWriteMask;
    D3D11_COMPARISON_FUNC DepthFunc;
    BOOL StencilEnable;
    UINT8 StencilReadMask;
    UINT8 StencilWriteMask;
    D3D11_DEPTH_STENCILOP_DESC FrontFace;
    D3D11_DEPTH_STENCILOP_DESC BackFace;
};

struct ID3D11DepthStencilState;

struct ID3D11Device
{
    virtual HRESULT __stdcall QueryInterface();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual HRESULT __stdcall CreateBuffer();
    virtual HRESULT __stdcall CreateTexture1D();
    virtual HRESULT __stdcall CreateTexture2D();
    virtual HRESULT __stdcall CreateTexture3D();
    virtual HRESULT __stdcall CreateShaderResourceView();
    virtual HRESULT __stdcall CreateUnorderedAccessView();
    virtual HRESULT __stdcall CreateRenderTargetView();
    virtual HRESULT __stdcall CreateDepthStencilView();
    virtual HRESULT __stdcall CreateInputLayout();
    virtual HRESULT __stdcall CreateVertexShader();
    virtual HRESULT __stdcall CreateGeometryShader();
    virtual HRESULT __stdcall CreateGeometryShaderWithStreamOutput();
    virtual HRESULT __stdcall CreatePixelShader();
    virtual HRESULT __stdcall CreateHullShader();
    virtual HRESULT __stdcall CreateDomainShader();
    virtual HRESULT __stdcall CreateComputeShader();
    virtual HRESULT __stdcall CreateClassLinkage();
    virtual HRESULT __stdcall CreateBlendState();
    virtual HRESULT __stdcall CreateDepthStencilState(const D3D11_DEPTH_STENCIL_DESC* pDepthStencilDesc, ID3D11DepthStencilState** ppDepthStencilState);
};

namespace Scaleform
{
    namespace Render
    {
        enum DepthStencilFunction
        {
            DepthStencilFunction_Ignore
        };

        enum StencilOp
        {
            StencilOp_Ignore
        };

        struct HALDepthStencilDescriptor
        {
            BOOL DepthTestEnable;
            BOOL DepthWriteEnable;
            BOOL StencilEnable;
            BOOL unk0C;
            DepthStencilFunction DepthFunction;
            DepthStencilFunction StencilFunction;
            StencilOp StencilPassOp;
            StencilOp StencilFailOp;
            StencilOp StencilZFailOp;
        };
    }
}

// Scaleform::Render::HAL::DepthStencilDescriptors
extern const Scaleform::Render::HALDepthStencilDescriptor DAT_143872b80[];
// DepthStencilFunctionToD3D1x
extern const D3D11_COMPARISON_FUNC DAT_142ebc2e8[];
// StencilOpToD3D1x
extern const D3D11_STENCIL_OP DAT_142ebc310[];

namespace Scaleform
{
    namespace Render
    {
        namespace D3D1x
        {
            class HAL
            {
            public:
                enum
                {
                    DepthStencil_Count = 8
                };

                bool createDepthStencilStates();

                char pad0[0x38688];
                ID3D11Device* pDevice;
                char pad38690[0x38b10 - 0x38690];
                ID3D11DepthStencilState* DepthStencilStates[DepthStencil_Count];
            };

            // src: PC_PDB_2019 0x1421534f0
            bool HAL::createDepthStencilStates()
            {
                memset(DepthStencilStates, 0, sizeof(DepthStencilStates));
                for (unsigned state = 0; state < DepthStencil_Count; ++state)
                {
                    D3D11_DEPTH_STENCIL_DESC desc;
                    memset(&desc, 0, sizeof desc);
                    const HALDepthStencilDescriptor& halDesc = DAT_143872b80[state];
                    desc.StencilEnable = halDesc.StencilEnable ? 1 : 0;
                    desc.DepthEnable = (halDesc.DepthTestEnable || halDesc.DepthWriteEnable) ? 1 : 0;
                    desc.DepthWriteMask = halDesc.DepthWriteEnable ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
                    desc.DepthFunc = DAT_142ebc2e8[halDesc.DepthFunction];
                    desc.StencilReadMask = 0xFF;
                    desc.StencilWriteMask = 0xFF;
                    desc.FrontFace.StencilFunc = DAT_142ebc2e8[halDesc.StencilFunction];
                    desc.FrontFace.StencilPassOp = DAT_142ebc310[halDesc.StencilPassOp];
                    desc.FrontFace.StencilFailOp = DAT_142ebc310[halDesc.StencilFailOp];
                    desc.FrontFace.StencilDepthFailOp = DAT_142ebc310[halDesc.StencilZFailOp];
                    desc.BackFace = desc.FrontFace;
                    if (pDevice->CreateDepthStencilState(&desc, &DepthStencilStates[state]) < 0)
                        return false;
                }
                return true;
            }
        }
    }
}
}   // namespace f4m_1421534f0

// @f4 0x142153670
namespace f4m_142153670 {
// src: PC_PDB_2019 0x142153670
namespace Scaleform {
namespace Render {
namespace D3D1x {

class HAL {
public:
    char pad0[0x38688];
    ID3D11Device* pDevice;
    char pad1[0x38b50 - 0x38690];
    ID3D11RasterizerState* RasterStates[3];

    bool createRasterStates();
};

bool HAL::createRasterStates() {
    memset(RasterStates, 0, sizeof(RasterStates));

    for (unsigned int i = 0; i < 3; ++i) {
        D3D11_RASTERIZER_DESC rsdesc;
        memset(&rsdesc, 0, sizeof(rsdesc));
        rsdesc.CullMode = D3D11_CULL_NONE;
        rsdesc.DepthClipEnable = TRUE;
        rsdesc.FillMode = D3D11_FILL_SOLID;

        switch (i) {
        case 1:
            rsdesc.FillMode = D3D11_FILL_WIREFRAME;
            break;
        }

        if (FAILED(pDevice->CreateRasterizerState(&rsdesc, &RasterStates[i])))
            return false;
    }
    return true;
}

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142153670
