// src/f4staging/f4blk_142140000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142146430
namespace f4m_142146430 {
// Scaleform::Render::D3D1x::FenceWrapper vftable
extern const void* const DAT_142ebbbe0[];

struct IUnknown
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

enum D3D11_QUERY
{
    D3D11_QUERY_EVENT = 0
};

struct D3D11_QUERY_DESC
{
    D3D11_QUERY Query;
    unsigned int MiscFlags;
};

struct ID3D11Query : public IUnknown
{
};

struct ID3D11Device : public IUnknown
{
    virtual void __stdcall CreateBuffer() = 0;
    virtual void __stdcall CreateTexture1D() = 0;
    virtual void __stdcall CreateTexture2D() = 0;
    virtual void __stdcall CreateTexture3D() = 0;
    virtual void __stdcall CreateShaderResourceView() = 0;
    virtual void __stdcall CreateUnorderedAccessView() = 0;
    virtual void __stdcall CreateRenderTargetView() = 0;
    virtual void __stdcall CreateDepthStencilView() = 0;
    virtual void __stdcall CreateInputLayout() = 0;
    virtual void __stdcall CreateVertexShader() = 0;
    virtual void __stdcall CreateGeometryShader() = 0;
    virtual void __stdcall CreateGeometryShaderWithStreamOutput() = 0;
    virtual void __stdcall CreatePixelShader() = 0;
    virtual void __stdcall CreateHullShader() = 0;
    virtual void __stdcall CreateDomainShader() = 0;
    virtual void __stdcall CreateComputeShader() = 0;
    virtual void __stdcall CreateClassLinkage() = 0;
    virtual void __stdcall CreateBlendState() = 0;
    virtual void __stdcall CreateDepthStencilState() = 0;
    virtual void __stdcall CreateRasterizerState() = 0;
    virtual void __stdcall CreateSamplerState() = 0;
    virtual long __stdcall CreateQuery(const D3D11_QUERY_DESC* pQueryDesc, ID3D11Query** ppQuery) = 0;
};

struct ID3D11DeviceContext : public IUnknown
{
};

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        C** GetRawRef() { return &pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        // the list node is declared first (constructed first) but laid out after the
        // polymorphic RefCountBase subobject
        class FenceWrapper : public ListNode<FenceWrapper>, public RefCountBase<FenceWrapper, 2>
        {
        public:
            FenceWrapper() : ListNode<FenceWrapper>() {}
        };

        namespace D3D1x
        {
            // The game's D3D1x::FenceWrapper vftable (DAT_142ebbbe0) has no symbol-map name,
            // so the ctor stores it by hand.
            class __declspec(novtable) FenceWrapper : public Render::FenceWrapper
            {
            public:
                FenceWrapper(ID3D11Device* pdevice, ID3D11DeviceContext* pdeviceCtx);

                Ptr<ID3D11DeviceContext> pDeviceContext;
                Ptr<ID3D11Query> pQuery;
            };

            // src: PC_PDB_2019 0x142146430
            FenceWrapper::FenceWrapper(ID3D11Device* pdevice, ID3D11DeviceContext* pdeviceCtx)
                : pDeviceContext((*reinterpret_cast<const void* const**>(this) = DAT_142ebbbe0, (ID3D11DeviceContext*)0))
            {
                D3D11_QUERY_DESC desc;
                memset(&desc, 0, sizeof(desc));
                desc.Query = D3D11_QUERY_EVENT;
                pdevice->CreateQuery(&desc, pQuery.GetRawRef());
                pDeviceContext = pdeviceCtx;
            }
        }
    }
}
}   // namespace f4m_142146430

// @f4 0x142146e10
namespace f4m_142146e10 {
struct ID3D11Device;
struct ID3D11DeviceContext;

// Scaleform::Render::D3D1x::RenderSync vftable
extern const void* const DAT_142ebbc10[];
// vftables of D3D1x::FenceWrapperList and its base
extern const void* const DAT_142ebba58[];
extern const void* const DAT_142ebbbe8[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }

        C* pObject;
    };

    template <class T, int PageSize, int SID>
    class ListAllocLH
    {
    public:
        struct Page;

        ListAllocLH() : pFirstPage(0), pLastPage(0), NumElementsInPage(PageSize), pFirstEmptySlot(0), pHeapAddr(this) {}

        Page* pFirstPage;
        Page* pLastPage;
        unsigned NumElementsInPage;
        T* pFirstEmptySlot;
        const void* pHeapAddr;
    };

    template <class T, int PageSize, int SID>
    class ListAllocLH_POD
    {
    public:
        struct Page;

        ListAllocLH_POD() : pFirstPage(0), pLastPage(0), NumElementsInPage(PageSize), pFirstEmptySlot(0), pHeapAddr(this) {}

        Page* pFirstPage;
        Page* pLastPage;
        unsigned NumElementsInPage;
        T* pFirstEmptySlot;
        const void* pHeapAddr;
    };

    namespace Render
    {
        class FenceFrame;
        class FenceImpl;
        class Fence;

        // (its own vftable store is dead here: the D3D1x ctor overwrites it)
        class __declspec(novtable) RenderSync : public RefCountBase<RenderSync, 2>
        {
        public:
            RenderSync() : NextFenceID(0), OutstandingFrames(0), WithinFrame(false) {}

            List<FenceFrame, FenceFrame> FenceFrames;
            ListAllocLH<FenceFrame, 127, 2> FenceFrameAlloc;
            ListAllocLH_POD<FenceImpl, 127, 2> FenceImplAlloc;
            ListAllocLH<Fence, 127, 2> FenceAlloc;
            unsigned __int64 NextFenceID;
            unsigned int OutstandingFrames;
            bool WithinFrame;
        };

    }

    namespace Render
    {
        namespace D3D1x
        {
            class FenceWrapper : public RefCountBase<FenceWrapper, 2>, public ListNode<FenceWrapper>
            {
            public:
                void AddRef();
            };

            // Stand-in for the query list's base class: its vftable (DAT_142ebba58) has no
            // symbol-map name, so it is stored by hand.
            class FenceWrapperListBase
            {
            public:
                FenceWrapperListBase() { vfptr = DAT_142ebba58; }

                const void* const* vfptr;
            };

            class FenceWrapperList : public FenceWrapperListBase
            {
            public:
                FenceWrapperList() : unkD8((vfptr = DAT_142ebbbe8, 4)) {}

                List<FenceWrapper, FenceWrapper> Wrappers;
                unsigned int unkD8;
                Ptr<FenceWrapper> unkE0;
                Ptr<FenceWrapper> unkE8;
            };

            // The game's D3D1x::RenderSync vftable (DAT_142ebbc10) has no symbol-map name,
            // so the ctor stores it by hand instead of letting the compiler bind ??_7RenderSync.
            class __declspec(novtable) RenderSync : public Render::RenderSync
            {
            public:
                RenderSync();

                Ptr<FenceWrapper> pNextEndFrameFence;
                Ptr<ID3D11Device> pDevice;
                Ptr<ID3D11DeviceContext> pDeviceContext;
                FenceWrapperList QueryList;
            };

            // src: PC_PDB_2019 0x142146e10
            RenderSync::RenderSync() : pNextEndFrameFence((*reinterpret_cast<const void* const**>(this) = DAT_142ebbc10, (FenceWrapper*)0))
            {
            }
        }
    }
}
}   // namespace f4m_142146e10
