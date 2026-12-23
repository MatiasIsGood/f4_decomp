// src/f4staging/f4blk_142040000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"

// @f4 0x14204d440
namespace f4m_14204d440 {
namespace Scaleform {
class MemoryHeap
{
    void** virtualTable;
public:
    void* Alloc(size_t size,const void* info) {typedef void* (__fastcall* Allocate)(MemoryHeap*,size_t,const void*);return reinterpret_cast<Allocate>(virtualTable[10])(this,size,info);}
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;
namespace Scaleform {
class RefCountVImpl
{
    unsigned int RefCount;
public:
    virtual ~RefCountVImpl();
    void Release();
    static void* operator new(size_t size) throw() {return DAT_146577eb0->Alloc(size,0);}
};
template<class T> class Ptr
{
    T* pObject;
public:
    Ptr() : pObject(0) {}
    T* GetPtr() const {return pObject;}
    void Pick(T* next) {if(pObject)pObject->Release();pObject=next;}
};
namespace Render {
class ThreadCommandQueue;
class TextureManager;
class RenderTarget;
struct MeshCacheParams
{
    unsigned __int64 MemReserve,MemLimit,MemGranularity,LRUTailSize,StagingBufferSize,VBLockEvictSizeLimit;
    unsigned int MaxBatchInstances,InstancingThreshold,NoBatchVerticesSizeThreshold,MaxVerticesSizeInBatch,MaxIndicesInBatch;
    MeshCacheParams() : MemReserve(0x300000),MemLimit(0x1000000),MemGranularity(0x300000),LRUTailSize(0xa00000),StagingBufferSize(0x200000),VBLockEvictSizeLimit(0x40000),MaxBatchInstances(24),InstancingThreshold(5),NoBatchVerticesSizeThreshold(0x2000),MaxVerticesSizeInBatch(0x4000),MaxIndicesInBatch(0x1800) {}
};
class HAL : public RefCountVImpl {};
namespace D3D1x {class HAL : public Render::HAL {unsigned char halLayout[232368-16];public:HAL(ThreadCommandQueue*,const MeshCacheParams&);};}
class Renderer2D : public RefCountVImpl {void* rendererImpl;public:Renderer2D(HAL*);};
}}
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern void FUN_141b10d00(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator {ConstructedHeapAllocator() {FUN_141b10fd0(this);}};
struct ConstructedArrayBase : BSTArrayBase {ConstructedArrayBase() {FUN_141b10d00(this);}};
struct EventSinkArray : ConstructedHeapAllocator,ConstructedArrayBase {};
struct ConstructedSpinLock : BSSpinLock {ConstructedSpinLock() {owningThread=0;lockCount=0;}};
struct SFRendererInitializedEvent;
template<class T> class BSTEventSource
{
    ConstructedSpinLock mLock;
    EventSinkArray pSinksA,pPendingRegistersA,pPendingUnregistersA;
    unsigned char cNotifying;
public:
    BSTEventSource() : mLock(ConstructedSpinLock()),cNotifying(0) {}
};
class BSScaleformRenderer : public BSTEventSource<SFRendererInitializedEvent>
{
    Scaleform::Ptr<Scaleform::Render::Renderer2D> spRenderer;
    Scaleform::Ptr<Scaleform::Render::HAL> spRenderConfig;
    Scaleform::Ptr<Scaleform::Render::TextureManager> spTextureManager;
    Scaleform::Render::RenderTarget* pRenderTargets[100];
    bool bInitialized;
public:
    BSScaleformRenderer();
};
// src: PC_PDB_2019 0x14204d440
BSScaleformRenderer::BSScaleformRenderer() : bInitialized(false)
{
    spRenderConfig.Pick(new Scaleform::Render::D3D1x::HAL(0,Scaleform::Render::MeshCacheParams()));
    spRenderer.Pick(new Scaleform::Render::Renderer2D(spRenderConfig.GetPtr()));
}
}   // namespace f4m_14204d440

// @f4 0x14204d630
namespace f4m_14204d630 {
// src: PC_PDB_2019 0x14204d630 (function name, the locals halParams, renderparam and initedEvent)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset; virtual slots without a name are named by their vtable offset)

// COM interface (the platform's): the two reference-counting slots after QueryInterface.
struct ID3D11View
{
    virtual long unknown000(const void* riid, void** ppv) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11Device;
struct ID3D11DeviceContext;

namespace Scaleform
{
    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        unsigned StatId;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Alloc are named by their vtable offset)
    class MemoryHeap
    {
    public:
        virtual void unknown000() = 0;
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the two-argument form comes first so that it takes the later slot
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (class Memory: the global-heap accessor)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return DAT_146577eb0; }
    };

    // src: PDB 1.10.155 (class template NewOverrideBase: the class allocation operators, only the plain forms are used)
    template <int StatId>
    class NewOverrideBase
    {
    public:
        static void* operator new(size_t size) { return Memory::GetGlobalHeap()->Alloc(size, 0); }
        static void operator delete(void* p) { Memory::GetGlobalHeap()->Free(p); }
    };

    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: non-virtual AddRef and Release, kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class RefCountVImpl: AddRef and Release as virtual slots 1 and 2)
    class RefCountVImpl
    {
    public:
        RefCountVImpl() : RefCount(1) {}
        virtual ~RefCountVImpl();
        virtual void AddRef();
        virtual void Release();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    public:
        RefCountBaseStatImpl() {}

        void* operator new(size_t size) { return Memory::GetGlobalHeap()->Alloc(size, 0); }
        void operator delete(void* p) { Memory::GetGlobalHeap()->Free(p); }
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    public:
        RefCountBase() {}
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer)
    template <class ObjT>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(ObjT* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        // the old object is released after the new one is held
        void SetPtr(ObjT* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
        }

        const Ptr<ObjT>& operator=(ObjT* psrc)
        {
            SetPtr(psrc);
            return *this;
        }

        const Ptr<ObjT>& operator=(ObjT& src)
        {
            if (pObject)
                pObject->Release();
            pObject = &src;
            return *this;
        }

        operator ObjT*() const { return pObject; }
        ObjT* operator->() const { return pObject; }

        ObjT* pObject;
    };

    namespace Render
    {
        class ThreadCommandQueue;
        class TextureCache;
        class Renderer2D;

        // src: PDB 1.10.155 (class)
        class RenderBufferManager : public RefCountImpl
        {
        };

        // src: PDB 1.10.155 (class: the second base of the texture manager)
        class ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync();
            virtual void unknown008() = 0;
            virtual void unknown010() = 0;
        };

        // src: PDB 1.10.155 (class: reference-counted base, an image-update base, then the members this function does not touch, named by offset)
        class TextureManager : public RefCountBase<TextureManager, 72>, public ImageUpdateSync
        {
        public:
            virtual ~TextureManager();
            virtual void unknown008();
            virtual void unknown010();

            unsigned char unknown018[0x98];
        };

        // src: PDB 1.10.155 (struct)
        struct HALInitParams
        {
            HALInitParams(void* mmanager, unsigned long halConfigFlags, void* renderThreadId)
                : pMemoryManager(mmanager), ConfigFlags(halConfigFlags), RenderThreadId(renderThreadId), RenderQueueSize(0x100)
            {
            }

            void* pMemoryManager;                                       // +0x0
            unsigned int ConfigFlags;                                   // +0x8
            void* RenderThreadId;                                       // +0x10
            Ptr<TextureManager> pTextureManager;                        // +0x18
            Ptr<RenderBufferManager> pRenderBufferManager;              // +0x20
            unsigned int RenderQueueSize;                               // +0x28
        };

        // src: PDB 1.10.155 (class: the render buffer, with its own reference-counting slots)
        class RenderBuffer;
        class DepthStencilBuffer;

        class RenderBuffer : public RefCountVImpl, public NewOverrideBase<72>
        {
        public:
            // src: PDB 1.10.155 (class: the target's per-buffer data)
            class RenderTargetData : public NewOverrideBase<72>
            {
            public:
                RenderTargetData(RenderBuffer* buffer, DepthStencilBuffer* pdsb) : pBuffer(buffer), pDepthStencilBuffer(pdsb), CacheID(0) {}
                virtual ~RenderTargetData() {}

                RenderBuffer* pBuffer;                                  // +0x8
                Ptr<DepthStencilBuffer> pDepthStencilBuffer;            // +0x10
                unsigned long long CacheID;                             // +0x18
            };

            RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }
            void SetRenderTargetData(RenderTargetData* data) { pRenderTargetData = data; }

            int Type;                                                   // +0x10
            void* pManager;                                             // +0x18
            RenderTargetData* pRenderTargetData;                        // +0x20
            unsigned long BufferSize[2];                                // +0x28
        };

        class DepthStencilBuffer : public RenderBuffer
        {
        };

        class RenderTarget : public RenderBuffer
        {
        public:
            int ViewRect[4];                                            // +0x30
        };

        // src: PDB 1.10.155 (class: the renderer; only the slots up to the default render target are named)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
            virtual ~HAL();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual RenderTarget* GetDefaultRenderTarget();
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class: the Direct3D 10/11 texture manager)
            class TextureManager : public Render::TextureManager
            {
            public:
                TextureManager(ID3D11Device* pdevice, ID3D11DeviceContext* pcontext, void* renderThreadId, ThreadCommandQueue* pcommandQueue, TextureCache* pcache);
                virtual ~TextureManager();

                ID3D11Device* pDevice;                                  // +0xb0
                ID3D11DeviceContext* pDeviceContext;                    // +0xb8
                unsigned char unknown0c0[0x168];
            };

            // src: PDB 1.10.155 (struct)
            struct HALInitParams : public Render::HALInitParams
            {
                HALInitParams(ID3D11Device* device, ID3D11DeviceContext* pD3DContext, unsigned long halConfigFlags, void* renderThreadId)
                    : Render::HALInitParams(0, halConfigFlags, renderThreadId), pD3DDevice(device), pD3DContext(pD3DContext)
                {
                }

                void SetTextureManager(TextureManager* manager) { pTextureManager = manager; }

                ID3D11Device* pD3DDevice;                               // +0x30
                ID3D11DeviceContext* pD3DContext;                       // +0x38
            };

            // src: PDB 1.10.155 (class: the Direct3D renderer; the slots between the default render target and InitHAL are named by offset)
            class HAL : public Render::HAL
            {
            public:
                virtual void unknown0a8();
                virtual void unknown0b0();
                virtual void unknown0b8();
                virtual void unknown0c0();
                virtual void unknown0c8();
                virtual void unknown0d0();
                virtual void unknown0d8();
                virtual void unknown0e0();
                virtual void unknown0e8();
                virtual void unknown0f0();
                virtual void unknown0f8();
                virtual void unknown100();
                virtual void unknown108();
                virtual void unknown110();
                virtual void unknown118();
                virtual void unknown120();
                virtual void unknown128();
                virtual void unknown130();
                virtual void unknown138();
                virtual void unknown140();
                virtual void unknown148();
                virtual void unknown150();
                virtual void unknown158();
                virtual void unknown160();
                virtual void unknown168();
                virtual void unknown170();
                virtual void unknown178();
                virtual void unknown180();
                virtual void unknown188();
                virtual void unknown190();
                virtual void unknown198();
                virtual void unknown1a0();
                virtual void unknown1a8();
                virtual void unknown1b0();
                virtual void unknown1b8();
                virtual void unknown1c0();
                virtual void unknown1c8();
                virtual void unknown1d0();
                virtual void unknown1d8();
                virtual void unknown1e0();
                virtual void unknown1e8();
                virtual void unknown1f0();
                virtual void unknown1f8();
                virtual void unknown200();
                virtual void unknown208();
                virtual void unknown210();
                virtual void unknown218();
                virtual void unknown220();
                virtual void unknown228();
                virtual void unknown230();
                virtual void unknown238();
                virtual void unknown240();
                virtual void unknown248();
                virtual void unknown250();
                virtual void unknown258();
                virtual void unknown260();
                virtual void unknown268();
                virtual void unknown270();
                virtual void unknown278();
                virtual void unknown280();
                virtual void unknown288();
                virtual void unknown290();
                virtual void unknown298();
                virtual void unknown2a0();
                virtual void unknown2a8();
                virtual void unknown2b0();
                virtual void unknown2b8();
                virtual void unknown2c0();
                virtual void unknown2c8();
                virtual void unknown2d0();
                virtual void unknown2d8();
                virtual void unknown2e0();
                virtual void unknown2e8();
                virtual void unknown2f0();
                virtual void unknown2f8();
                virtual bool InitHAL(const HALInitParams& halParams);
            };

            // src: PDB 1.10.155 (class)
            class RenderTargetData : public RenderBuffer::RenderTargetData
            {
            public:
                static void UpdateData(RenderBuffer* buffer, ID3D11View* prt, DepthStencilBuffer* pdsb, ID3D11View* pdss)
                {
                    if (buffer)
                    {
                        RenderTargetData* existing = static_cast<RenderTargetData*>(buffer->GetRenderTargetData());
                        if (!existing)
                        {
                            existing = new RenderTargetData(buffer, prt, pdsb, pdss);
                            buffer->SetRenderTargetData(existing);
                        }
                        else
                        {
                            if (prt)
                                prt->AddRef();
                            if (pdss)
                                pdss->AddRef();
                            if (existing->pRenderSurface)
                                existing->pRenderSurface->Release();
                            if (existing->pDSSurface)
                                existing->pDSSurface->Release();
                            existing->pDepthStencilBuffer = pdsb;
                            existing->pDSSurface = pdss;
                            existing->pRenderSurface = prt;
                        }
                    }
                }

                virtual ~RenderTargetData()
                {
                    if (pRenderSurface)
                        pRenderSurface->Release();
                    if (pDSSurface)
                        pDSSurface->Release();
                }

                ID3D11View* pRenderSurface;                             // +0x20
                ID3D11View* pDSSurface;                                 // +0x28

            private:
                RenderTargetData(RenderBuffer* buffer, ID3D11View* prt, DepthStencilBuffer* pdsb, ID3D11View* pdss)
                    : RenderBuffer::RenderTargetData(buffer, pdsb), pRenderSurface(prt), pDSSurface(pdss)
                {
                    if (pRenderSurface)
                        pRenderSurface->AddRef();
                    if (pDSSurface)
                        pDSSurface->AddRef();
                }
            };
        }
    }
}

// src: PDB 1.10.155 (the game's texture manager over the Direct3D one: the file-local class, its two vtable pointers are set by the constructor)
namespace
{
    class BSScaleformTextureManager : public Scaleform::Render::D3D1x::TextureManager
    {
    public:
        BSScaleformTextureManager(ID3D11Device* pdevice, ID3D11DeviceContext* pcontext, void* renderThreadId, Scaleform::Render::ThreadCommandQueue* pcommandQueue)
            : Scaleform::Render::D3D1x::TextureManager(pdevice, pcontext, renderThreadId, pcommandQueue, 0)
        {
        }

        virtual ~BSScaleformTextureManager();
    };
}

// src: PDB 1.10.155 (struct)
struct SFRendererInitializedEvent
{
};

// src: PDB 1.10.155 (class template BSTEventSource: the lock, the three sink arrays named by offset, and the notifying flag)
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);                                      // 0x14204ee40

    BSSpinLock mLock;                                                   // +0x0
    unsigned char unknown008[0x48];
    unsigned char cNotifying;                                           // +0x50
};

namespace BSGraphics
{
    // src: PDB 1.10.155 (struct)
    struct ScaleformRendererParameters
    {
        ID3D11Device* pD3DDevice;                                       // +0x0
        ID3D11DeviceContext* pDeviceContext;                            // +0x8
    };

    // src: PDB 1.10.155 (class Renderer: only the Scaleform accessor is used)
    class Renderer
    {
    public:
        void GetScaleformRendererParameters(ScaleformRendererParameters& aRendererParameters);   // 0x141d139f0
    };
}

// The graphics renderer's one instance in .data has no name in the shared map.
extern BSGraphics::Renderer DAT_1461e0900;

// src: PDB 1.10.155 (Scaleform::Render::Renderer2D::GetHAL): out of line and without a name in the shared map
Scaleform::Render::HAL* FUN_1421422d0(Scaleform::Render::Renderer2D* prenderer);

// src: PDB 1.10.155 (class)
class BSScaleformRenderer : public BSTEventSource<SFRendererInitializedEvent>
{
public:
    void Initialize();

    Scaleform::Ptr<Scaleform::Render::Renderer2D> spRenderer;           // +0x58
    Scaleform::Ptr<Scaleform::Render::HAL> spRenderConfig;              // +0x60
    Scaleform::Ptr<Scaleform::Render::TextureManager> spTextureManager; // +0x68
    Scaleform::Render::RenderTarget* pRenderTargets[100];               // +0x70
    bool bInitialized;                                                  // +0x390
};

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_UI_SCALEFORM_RENDERER = 0x45
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x14204d630
void BSScaleformRenderer::Initialize()
{
    if (!bInitialized)
    {
        AutoMemContext memContext(MC_UI_SCALEFORM_RENDERER, false, __FILE__, __LINE__);
        {
            memset(pRenderTargets, 0, sizeof(pRenderTargets));

            BSGraphics::ScaleformRendererParameters renderparam;
            DAT_1461e0900.GetScaleformRendererParameters(renderparam);

            Scaleform::Render::D3D1x::HALInitParams halParams(renderparam.pD3DDevice, renderparam.pDeviceContext, 0, 0);

            BSScaleformTextureManager* ptextureManager = new BSScaleformTextureManager(renderparam.pD3DDevice, renderparam.pDeviceContext, 0, 0);
            spTextureManager = *ptextureManager;
            halParams.SetTextureManager(ptextureManager);

            static_cast<Scaleform::Render::D3D1x::HAL*>(spRenderConfig.pObject)->InitHAL(halParams);

            Scaleform::Render::RenderTarget* prenderTarget = FUN_1421422d0(spRenderer)->GetDefaultRenderTarget();
            if (prenderTarget)
                Scaleform::Render::D3D1x::RenderTargetData::UpdateData(prenderTarget, 0, 0, 0);

            bInitialized = true;
            SFRendererInitializedEvent initedEvent;
            Notify(initedEvent);
        }
    }
}
}   // namespace f4m_14204d630

// @f4 0x14204d890
namespace f4m_14204d890 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct MemoryScope_14204d890
{
    explicit MemoryScope_14204d890(uint32_t value) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~MemoryScope_14204d890() throw() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class Target_14204d890
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Run();     // 0x28
};

struct Owner_14204d890
{
    char pad00[0x60];
    Target_14204d890* target;   // 0x60

    void FUN_14204d890();
};

void Owner_14204d890::FUN_14204d890()
{
    MemoryScope_14204d890 scope(0x45);
    target->Run();
}
}   // namespace f4m_14204d890

// @f4 0x14204d9c0
namespace f4m_14204d9c0 {
extern unsigned DAT_1467347b4;                 // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int DAT_146a8c9c0;    // thread-local render marker

// BSGraphics::CheckCurrentThread  // src: PDB 1.10.155
extern void FUN_141d1ebb0();

// Scaleform::Render::ContextImpl::RTHandle::GetRenderEntry  // src: PDB 1.10.155
extern void* FUN_14213fad0(void* apHandle);

// Scaleform::Render::ContextImpl::RTHandle::NextCapture  // src: PDB 1.10.155
extern bool FUN_142140110(void* apHandle, void* apNotify);

// Scaleform::Render::Renderer2D::Display  // src: PDB 1.10.155
extern void FUN_142142230(void* apRenderer, void* apEntry);

// Scaleform::Render::Renderer2D::GetContextNotify  // src: PDB 1.10.155
extern void* FUN_142142290(void* apRenderer);

struct BSScaleformRenderer
{
    char pad[0x58];
    void* pRenderer; // Scaleform::Ptr<Render::Renderer2D>::pObject  // src: PDB 1.10.155

    // BSScaleformRenderer::DisplayMovie  // src: PDB 1.10.155
    bool DisplayMovie(void* apDisplayHandle, bool abRenderMenu);
};

// Saves and marks the thread-local render state for the current scope.
struct RenderMarkerGuard
{
    int saved;
    RenderMarkerGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 69; }
    ~RenderMarkerGuard() { DAT_146a8c9c0 = saved; }
};

// BSScaleformRenderer::DisplayMovie  // src: PDB 1.10.155
bool BSScaleformRenderer::DisplayMovie(void* apDisplayHandle, bool abRenderMenu)
{
    RenderMarkerGuard guard;

    FUN_141d1ebb0();

    void* contextNotify = FUN_142142290(pRenderer);
    bool captured = FUN_142140110(apDisplayHandle, contextNotify);

    if (captured && abRenderMenu)
    {
        void* renderer = pRenderer;
        void* renderEntry = FUN_14213fad0(apDisplayHandle);
        FUN_142142230(renderer, renderEntry);
    }

    return captured;
}
}   // namespace f4m_14204d9c0
