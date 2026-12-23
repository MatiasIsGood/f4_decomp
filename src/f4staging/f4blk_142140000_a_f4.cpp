// src/f4staging/f4blk_142140000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <d3d11.h>

// @f4 0x14214a4d0
namespace f4m_14214a4d0 {
// src: PC_PDB_2019 0x14214a4d0 (function name; parameter names size and needsStencil; local name prtView)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: the reference count with non-virtual AddRef and Release, both kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class RefCountVImpl: the same count with virtual AddRef and Release at slots 0x008 and 0x010)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        virtual void AddRef();
        virtual void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; a pointer or another Ptr is taken with a reference, a reference
    // as it is). Written after the Scaleform GFx 4.3 source.
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        ~Ptr() { if (pObject) pObject->Release(); }

        const Ptr<T>& operator=(T* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }
        const Ptr<T>& operator=(T& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }
        T*& GetRawRef() { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template Size: only the copy constructor and the setter it calls are used here)
        template <class T>
        class Size
        {
        public:
            Size(const Size<T>& sz) { SetSize(sz.Width, sz.Height); }

            void SetSize(T w, T h) { Width = w; Height = h; }

            T Width;
            T Height;
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (class Texture: the image size sits at +0x30)
        class Texture
        {
        public:
            virtual ~Texture();

            ImageSize GetSize() const { return ImgSize; }

            unsigned char unknown008[0x28];
            ImageSize ImgSize;                      // +0x30
        };

        class DepthStencilBuffer;

        // src: PDB 1.10.155 (class RenderBuffer: a RefCountVImpl with the render target data pointer)
        class RenderBuffer : public RefCountVImpl
        {
        public:
            // src: PDB 1.10.155 (class RenderBuffer::RenderTargetData: a polymorphic record, the buffer at +0x8, the depth stencil buffer at +0x10)
            class RenderTargetData
            {
            public:
                virtual ~RenderTargetData();

                RenderBuffer* pBuffer;                          // +0x8
                Ptr<DepthStencilBuffer> pDepthStencilBuffer;    // +0x10
                unsigned __int64 CacheID;                       // +0x18
            };

            RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }

            unsigned char unknown010[0x10];
            RenderTargetData* pRenderTargetData;    // +0x20
        };

        // src: PDB 1.10.155 (class RenderTarget: GetTexture is virtual slot 3)
        class RenderTarget : public RenderBuffer
        {
        public:
            virtual Texture* GetTexture() const;
        };

        // src: PDB 1.10.155 (class DepthStencilSurface: the surface views of the renderer sit in its derived class)
        class DepthStencilSurface
        {
        public:
            unsigned char unknown000[0x40];
        };

        // src: PDB 1.10.155 (class DepthStencilBuffer: GetSurface is virtual slot 3)
        class DepthStencilBuffer : public RenderBuffer
        {
        public:
            virtual DepthStencilSurface* GetSurface() const;
        };

        // src: PDB 1.10.155 (class RenderBufferManager: the slots 0x08 to 0x30 are not used here)
        class RenderBufferManager : public RefCountBase<RenderBufferManager, 72>
        {
        public:
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size) = 0;
            virtual DepthStencilBuffer* CreateDepthStencilBuffer(const ImageSize& size, bool temporary) = 0;
        };

        namespace D3D1x
        {
            class ShaderManager;
            class ShaderInterface;

            // src: PDB 1.10.155 (class Texture of the renderer: the hardware texture descriptors)
            class Texture : public Render::Texture
            {
            public:
                // src: PDB 1.10.155 (struct Texture::HWTextureDesc)
                struct HWTextureDesc
                {
                    ImageSize Size;
                    ID3D11Texture2D* pTexture;              // +0x8
                    ID3D11ShaderResourceView* pView;        // +0x10
                    ID3D11Texture2D* pStagingTexture;       // +0x18
                };

                unsigned char unknown038[0x20];
                HWTextureDesc* pTextures;                   // +0x58
                HWTextureDesc Texture0;                     // +0x60
            };

            // src: PDB 1.10.155 (class DepthStencilSurface of the renderer: the depth stencil view)
            class DepthStencilSurface : public Render::DepthStencilSurface
            {
            public:
                ID3D11DepthStencilView* pDepthStencilSurfaceView;       // +0x40
            };

            // src: PDB 1.10.155 (class RenderTargetData of the renderer: the two views)
            class RenderTargetData : public RenderBuffer::RenderTargetData
            {
            public:
                static void UpdateData(RenderBuffer* prt, ID3D11View* prtView, DepthStencilBuffer* pdsb, ID3D11View* pdsView);

                ID3D11View* pRenderSurface;                 // +0x20
                ID3D11View* pDSSurface;                     // +0x28
            };
        }

        // src: PDB 1.10.155 (class HAL: the render buffer manager sits at +0xa0; the slots are named by their offset except CreateTempRenderTarget)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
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
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;

            unsigned char gap010[0x90];
            Ptr<RenderBufferManager> pRenderBufferManager;      // +0xa0
        };

        // src: PDB 1.10.155 (class template ShaderHAL: the shader state fills the space up to the renderer's members)
        template <class SManagerT, class SInterfaceT>
        class ShaderHAL : public HAL
        {
        public:
            unsigned char gap0a8[0x385e0];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class HAL of the renderer: the device sits at +0x38688)
            class HAL : public ShaderHAL<ShaderManager, ShaderInterface>
            {
            public:
                virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil);

                ID3D11Device* pDevice;                      // +0x38688
            };

            // src: PC_PDB_2019 0x14214a4d0
            RenderTarget* HAL::CreateTempRenderTarget(const ImageSize& size, bool needsStencil)
            {
                RenderTarget* renderTarget = pRenderBufferManager->CreateTempRenderTarget(size);
                if (!renderTarget)
                    return 0;

                RenderTargetData* targetData = static_cast<RenderTargetData*>(renderTarget->GetRenderTargetData());
                if (targetData && (!needsStencil || targetData->pDepthStencilBuffer))
                    return renderTarget;

                Texture* texture = static_cast<Texture*>(renderTarget->GetTexture());

                Ptr<ID3D11RenderTargetView> prtView;
                ID3D11DepthStencilView* depthView = 0;
                if (FAILED(pDevice->CreateRenderTargetView(texture->pTextures[0].pTexture, 0, &prtView.GetRawRef())))
                    return 0;

                Ptr<DepthStencilBuffer> depthBuffer = 0;
                if (needsStencil)
                {
                    depthBuffer = *pRenderBufferManager->CreateDepthStencilBuffer(texture->GetSize(), true);
                    if (depthBuffer)
                    {
                        DepthStencilSurface* depthSurface = static_cast<DepthStencilSurface*>(depthBuffer->GetSurface());
                        if (depthSurface)
                            depthView = depthSurface->pDepthStencilSurfaceView;
                    }
                }

                RenderTargetData::UpdateData(renderTarget, prtView, depthBuffer, depthView);
                return renderTarget;
            }
        }
    }
}
}   // namespace f4m_14214a4d0

// @f4 0x14214a660
namespace f4m_14214a660 {
extern "C" void FUN_14210ead0(void*);

namespace Scaleform {
class RefCountImplCore {
public:
    ~RefCountImplCore() { FUN_14210ead0(this); }

protected:
    void* vftable;
    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

class RefCountVImpl {
public:
    void AddRef();
    void Release();

protected:
    void* vftable;
    volatile int RefCount;
};

template <class Base, int Stat> class RefCountBaseStatImpl : public Base {};
template <class T, int Stat> class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> {};
template <class T, int Stat> class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat> {};

template <class T> class Ptr {
public:
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }

protected:
    T* pObject;
};

namespace Render {
class HAL;
class RenderBufferManager;

enum { Stat_Default_Mem = 2, StatRender_Mem = 65 };
enum RenderBufferType : int;
enum StereoDisplay : int;

template <class T> struct Rect {
    T x1, y1, x2, y2;
};

template <class T> struct Size {
    T Width, Height;
};

class Viewport {
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;
};

class RenderBuffer {
    class RenderTargetData;

public:
    virtual ~RenderBuffer();
    virtual void AddRef();
    virtual void Release();

private:
    volatile int RefCount;
    const RenderBufferType Type;
    RenderBufferManager* pManager;
    RenderTargetData* pRenderTargetData;
    Size<unsigned> BufferSize;
};

class RenderTarget : public RenderBuffer {
    Rect<int> ViewRect;
};

struct StereoParams {
    float DisplayWidthCm;
    float DisplayDiagInches;
    float Distortion;
    float EyeSeparationCm;
};

template <class T> class Matrix2x4 {
    __declspec(align(16)) T M[2][4];
};

template <class T> class Matrix3x4 {
    __declspec(align(16)) T M[3][4];
};

template <class T> class Matrix4x4 {
    __declspec(align(16)) T M[4][4];
};

typedef Matrix2x4<float> Matrix2F;
typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;

class StereoImplBase : public RefCountBaseV<StereoImplBase, Stat_Default_Mem> {
protected:
    StereoParams S3DParams;
};

class MatrixState : public RefCountBase<MatrixState, StatRender_Mem> {
public:
    Matrix2F View2D;
    Matrix3F View3D;
    Matrix4F Proj3D;
    mutable Matrix4F Proj3DLeft, Proj3DRight;
    Matrix2F User, User3D, Orient2D;
    Matrix4F Orient3D;
    Rect<int> ViewRectOriginal;
    mutable Rect<int> ViewRect;
    mutable Matrix2F UserView;
    mutable Matrix4F UVPO, ViewRectCompensated3D;
    mutable bool UVPOChanged;
    bool OrientationSet;
    StereoDisplay S3DDisplay;
    Ptr<StereoImplBase> S3DImpl;
    HAL* pHAL;

protected:
    Matrix2F FullViewportMVP;
};

class HAL {
public:
    struct RenderTargetEntry {
        Ptr<RenderTarget> pRenderTarget;
        MatrixState OldMatrixState;
        Rect<int> OldViewRect;
        Viewport OldViewport;
        unsigned PushFlags;
        bool StencilChecked;
        bool StencilAvailable;
        bool MultiBitStencil;
        bool DepthBufferAvailable;
    };
};

}

template <class T> struct ConstructorMov {
    static void Destruct(T* value);
};

// src: PC_PDB_2019 0x14214a660
template <>
void ConstructorMov<Render::HAL::RenderTargetEntry>::Destruct(Render::HAL::RenderTargetEntry* value) {
    value->~RenderTargetEntry();
}
}
}   // namespace f4m_14214a660

// @f4 0x14214a6b0
namespace f4m_14214a6b0 {
// src: PC_PDB_2019 0x14214a6b0
// Scaleform ConstructorMov<Render::HAL::BlendStackEntry>::DestructArray: destroys count blend-stack entries, last
// first (each drops its two render targets and its primitive).

namespace Scaleform
{
namespace Render
{
class Primitive
{
public:
    void FUN_14210ec90();   // drops a reference (not bound to its name)
};

class RenderTarget
{
public:
    virtual void v00();
    virtual void v08();
    virtual void Release();
};

template <class C>
class PtrPrim
{
public:
    ~PtrPrim()
    {
        if (pObject)
            pObject->FUN_14210ec90();
    }

    C* pObject;
};

template <class C>
class PtrTarget
{
public:
    ~PtrTarget()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

class HAL
{
public:
    struct BlendStackEntry
    {
        PtrPrim<Primitive> pPrimitive;
        PtrTarget<RenderTarget> pRT;
        PtrTarget<RenderTarget> pLayerRT;
        void* pUnused;
    };
};
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <>
void ConstructorMov<Render::HAL::BlendStackEntry>::DestructArray(Render::HAL::BlendStackEntry* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~BlendStackEntry();
}
}
}   // namespace f4m_14214a6b0

// @f4 0x14214a710
namespace f4m_14214a710 {
// src: PC_PDB_2019 0x14214a710
// Scaleform ConstructorMov<Render::HAL::FilterStackEntry>::DestructArray: destroys count filter-stack entries (render
// target, then primitive), last first.

namespace Scaleform
{
namespace Render
{
class Primitive
{
public:
    void FUN_14210ec90();   // drops a reference (not bound to its name)
};

class RenderTarget
{
public:
    virtual void v00();
    virtual void v08();
    virtual void Release();
};

class HAL
{
public:
    struct FilterStackEntry
    {
        struct PrimRef
        {
            ~PrimRef()
            {
                if (p)
                    p->FUN_14210ec90();
            }
            Primitive* p;
        };
        struct TargetRef
        {
            ~TargetRef()
            {
                if (p)
                    p->Release();
            }
            RenderTarget* p;
        };

        PrimRef pPrimitive;
        TargetRef pRenderTarget;
    };
};
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<Render::HAL::FilterStackEntry>::DestructArray(Render::HAL::FilterStackEntry* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~FilterStackEntry();
}
}
}   // namespace f4m_14214a710

// @f4 0x14214a7c0
namespace f4m_14214a7c0 {
namespace Scaleform
{
	class RefCountVImpl
	{
	public:
		void Release();
	};

	class RefCountImplCore
	{
	public:
		virtual ~RefCountImplCore();

		uint32_t RefCount;  // 08
	};

	template <class C> class Ptr
	{
	public:
		~Ptr()
		{
			if (pObject)
				pObject->Release();
		}
		C* pObject;
	};

	namespace Render
	{
		class RenderTarget
		{
		public:
			virtual void v00();
			virtual void v08();
			virtual void Release();
		};

		namespace HAL
		{
			struct RenderTargetEntry
			{
				Ptr<RenderTarget>  pRenderTarget;  // 000
				uint64_t           unk008;         // 008
				struct Data
				{
					RefCountImplCore   core;       // 000
					uint64_t unk010;
					uint64_t unk018;
					uint64_t unk020;
					uint64_t unk028;
					uint64_t unk030;
					uint64_t unk038;
					uint64_t unk040;
					uint64_t unk048;
					uint64_t unk050;
					uint64_t unk058;
					uint64_t unk060;
					uint64_t unk068;
					uint64_t unk070;
					uint64_t unk078;
					uint64_t unk080;
					uint64_t unk088;
					uint64_t unk090;
					uint64_t unk098;
					uint64_t unk0A0;
					uint64_t unk0A8;
					uint64_t unk0B0;
					uint64_t unk0B8;
					uint64_t unk0C0;
					uint64_t unk0C8;
					uint64_t unk0D0;
					uint64_t unk0D8;
					uint64_t unk0E0;
					uint64_t unk0E8;
					uint64_t unk0F0;
					uint64_t unk0F8;
					uint64_t unk100;
					uint64_t unk108;
					uint64_t unk110;
					uint64_t unk118;
					uint64_t unk120;
					uint64_t unk128;
					uint64_t unk130;
					uint64_t unk138;
					uint64_t unk140;
					uint64_t unk148;
					uint64_t unk150;
					uint64_t unk158;
					uint64_t unk160;
					uint64_t unk168;
					uint64_t unk170;
					uint64_t unk178;
					uint64_t unk180;
					uint64_t unk188;
					uint64_t unk190;
					uint64_t unk198;
					uint64_t unk1A0;
					uint64_t unk1A8;
					uint64_t unk1B0;
					uint64_t unk1B8;
					uint64_t unk1C0;
					uint64_t unk1C8;
					uint64_t unk1D0;
					uint64_t unk1D8;
					uint64_t unk1E0;
					uint64_t unk1E8;
					uint64_t unk1F0;
					uint64_t unk1F8;
					uint64_t unk200;
					uint64_t unk208;
					uint64_t unk210;
					uint64_t unk218;
					uint64_t unk220;
					uint64_t unk228;
					uint64_t unk230;
					uint64_t unk238;
					uint64_t unk240;
					uint64_t unk248;
					uint64_t unk250;
					uint64_t unk258;
					uint64_t unk260;
					uint64_t unk268;
					uint64_t unk270;
					uint64_t unk278;
					uint64_t unk280;
					Ptr<RefCountVImpl> pResource;  // 288
				};
				Data               data;           // 010
				uint64_t unk2A0;
				uint64_t unk2A8;
				uint64_t unk2B0;
				uint64_t unk2B8;
				uint64_t unk2C0;
				uint64_t unk2C8;
				uint64_t unk2D0;
				uint64_t unk2D8;
				uint64_t unk2E0;
				uint64_t unk2E8;
				uint64_t unk2F0;
				uint64_t unk2F8;
				uint64_t unk300;
				uint64_t unk308;
			};
		}
	}

	template <class T>
	struct ConstructorMov
	{
		static void DestructArray(T* p, size_t count);
	};

	// src: PC_PDB_2019 0x14214a7c0
	template <>
	void ConstructorMov<Render::HAL::RenderTargetEntry>::DestructArray(Render::HAL::RenderTargetEntry* p, size_t count)
	{
		p += count - 1;
		for (size_t i = 0; i < count; ++i, --p)
			p->~RenderTargetEntry();
	}
}
}   // namespace f4m_14214a7c0
