// src/f4staging/f4blk_1423f0000_e_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423fe9a0
namespace f4m_1423fe9a0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_SW.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423fe9a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(UInt32 raw32)                                                ;
    inline UInt32          ToColor32       () const                 { return Raw; }
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
};
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    template<class S>
    inline operator Size<S>() const            { return Size<S>((S)Width, (S)Height); }
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline const Point<T>   operator - (const Point<T> &pt) const { return Point<T>(x-pt.x, y-pt.y); }
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(const Size<T> &sz)                         { SetRect(sz); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Size<T> &sz)                       { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
    inline Rect<T>& Offset(T x, T y)              { x1+=x; x2+=x; y1+=y; y2+=y; return *this; }
    inline Rect<T>& Offset(const Point<T> &pt)    { return Offset(pt.x, pt.y); }
    inline bool Intersects(const Rect<T> &r) const;
    inline bool IntersectRect(Rect<T> *pdest, const Rect<T> &r) const;
    inline const Rect<T>    operator +  ( const Point<T> &pt) const   { return Rect<T>(*this).Offset(pt); }
};
template <class T>
inline bool    Rect<T>::Intersects(const Rect<T> &r) const
{
    if ( (y2>=r.y1)&&(r.y2>=y1) )
        if ( (r.x2>=x1)&&(x2>=r.x1) )
            return 1;
    return 0;
}
template <class T>
inline bool    Rect<T>::IntersectRect(Rect<T> *pdest, const Rect<T> &r) const
{
    if (!Intersects(r)) return 0;
    pdest->x1 = (x1>r.x1) ? x1   : r.x1;
    pdest->x2 = (x2>r.x2) ? r.x2 : x2;
    pdest->y1 = (y1>r.y1) ? y1   : r.y1;
    pdest->y2 = (y2>r.y2) ? r.y2 : y2;
    return 1;
}
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class HAL;
class Renderer2D;
}}
namespace Scaleform { namespace Render {
class DepthStencilBuffer;
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
    ImageSize   GetSize() const
    {
        return ImageSize(Width, Height);
    }
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
public:
    void            GetPlane(unsigned index, ImagePlane* pplane) const;
    ImageSize       GetSize() const             { return pPlanes[0].GetSize(); }
};
struct ImageSwizzlerContext;
class ImageSwizzler
{
public:
    virtual ~ImageSwizzler() ;
    virtual void Initialize(ImageSwizzlerContext&) ;
    virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned y);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, Color c);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, UInt32 c);
    virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx,unsigned x);
};
struct ImageSwizzlerContext
{
    ImageSwizzlerContext(ImageSwizzler& swizzler, ImageData *d) :
        Swizzler(swizzler), pCurrentScanline(0), pImage(d), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
    {
        Swizzler.Initialize(*this);
    }
    ImageSwizzler&  Swizzler;
    UByte *         pCurrentScanline;
    ImageData *     pImage;
    unsigned        CachedBlockY;
    const int *     CachedBlockLine;
    ImagePlane *    pPlane;
    void CacheScanline(unsigned y)                  { Swizzler.CacheScanline(*this, y); }
    void SetPixelInScanline(unsigned x, UInt32 c)   { Swizzler.SetPixelInScanline(*this, x, c); }
    Color GetPixelInScanline(unsigned x)            { return Swizzler.GetPixelInScanline(*this, x); }
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class DepthStencilSurface : public RefCountBase<DepthStencilSurface, StatRender_TextureManager_Mem>, public ListNode<DepthStencilSurface>
{
};
class ImageUpdateSync
{
};
class MemoryManager ;
class TextureManager : public RefCountBase<TextureManager, StatRender_TextureManager_Mem>,
                       public ImageUpdateSync
{
public:
    virtual Texture*        CreateTexture(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size,
                                          unsigned use, ImageBase* pimage = 0,
                                          MemoryManager* mmanager = 0) = 0;
    virtual unsigned        GetTextureFormatSupport() const ;
    virtual unsigned        GetTextureUseCaps(ImageFormat format) = 0;
    virtual bool            IsNonPow2Supported(ImageFormat, UInt16) ;
    virtual DepthStencilSurface* CreateDepthStencilSurface(const ImageSize& size,
                                                           MemoryManager* manager = 0) = 0;
    virtual DepthStencilBuffer* CreateDSBuffer(const ImageSize& size,
                                               MemoryManager* manager = 0);
    virtual bool             CanCreateTextureCurrentThread() const ;
    virtual void             ProcessQueues();
    virtual void             BeginFrame();
    virtual void             EndFrame();
    virtual void             BeginScene()    ;
    virtual void             EndScene()      ;
    virtual ImageFormat      GetDrawableImageFormat() const ;
    virtual bool             IsDrawableImageFormat(ImageFormat format) const ;
    virtual ImageSwizzler&   GetImageSwizzler() const;
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class ContextCaptureNotify;
}
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
}}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    bool                    IsTransparent() const  { return Transparent; }
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
};
}}
namespace Scaleform { namespace Render {
struct DICommandContext
{
    Renderer2D*     pR2D;
    Render::HAL*    pHAL;
};
struct DICommand
{
protected:
    Ptr<DrawableImage> pImage;
};
struct DICommand_SourceRect : public DICommand
{
    Ptr<DrawableImage>  pSource;
    Rect<SInt32>        SourceRect;
    Point<SInt32>       DestPoint;
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
};
struct DICommand_Scroll : public DICommand_SourceRectImpl<DICommand_Scroll>
{
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src = 0) const;
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class RenderQueueItem
{
public:
    class Interface
    {
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
};
class ComplexMesh : public MeshBase
{
};
class MaskPrimitive : public RefCountBase<MaskPrimitive, StatRender_RenderPipeline_Mem>,
                      public RenderQueueItem::Interface
{
};
class CacheablePrimitive : public RefCountBase<CacheablePrimitive, StatRender_RenderPipeline_Mem>,
                           public RenderQueueItem::Interface
{
};
class FilterPrimitive : public CacheablePrimitive
{
};
class BlendPrimitive : public CacheablePrimitive
{
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
}}
namespace Scaleform { namespace Render {
enum EventType
{
    Event_InitHAL,
    Event_Frame,
    Event_Scene,
    Event_BeginScene,
    Event_Display,
    Event_Clear,
    Event_Mask,
    Event_PopMask,
    Event_MaskClear,
    Event_DrawPrimitive,
    Event_DrawComplex,
    Event_RenderTarget,
    Event_Filter,
    Event_ApplyBlend,
    Event_ApplyDepthStencil,
    Event_DrawableImage,
    Event_DICxform,
    Event_DICompare,
    Event_DICopyPixels,
    Event_DIMerge,
    Event_DIPaletteMap,
    Event_DIThreshold,
    Event_DICopyback,
    Event_Count
};
class RenderEvent
{
};
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
    Display_Prepass =   0x0001,
    Display_Final   =   0x0002,
    Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
public:
    struct Stats
    {
    };
protected:
    virtual bool initHAL(const HALInitParams& params);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool        IsInitialized() const ;
    virtual bool        BeginFrame();
    virtual void        EndFrame();
    virtual void        FinishFrame();
    virtual void        Flush();
    virtual bool        BeginScene();
    virtual bool        EndScene();
    virtual void        beginDisplay(BeginDisplayData* data);
    virtual void        endDisplay();
    virtual void        SetUserMatrix(const Matrix& m) ;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
    virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
    virtual Matrix2F    GetOrientationMatrix() const ;
    virtual void        updateViewport() = 0;
    virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
    virtual RenderBufferManager* GetRenderBufferManager() const ;
    virtual RenderTarget* GetDefaultRenderTarget();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
    virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
    virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
    virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
    virtual void    PopRenderTarget(unsigned flags = 0) = 0;
    virtual bool    createDefaultRenderBuffer() = 0;
    virtual void    destroyRenderBuffers();
    virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
    virtual bool        IsPrepassRequired() const ;
    virtual void        SetDisplayPass(DisplayPass pass) ;
    virtual DisplayPass GetDisplayPass() const ;
    virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void        Draw(const RenderQueueItem& item);
    virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                                               PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
    virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                                                   const StrideArray<HMatrix> &matrices) = 0;
    virtual void        PushMask_BeginSubmit(MaskPrimitive* primitive);
    virtual void        EndMaskSubmit();
    virtual void        PopMask();
    virtual void          PushBlendMode(BlendPrimitive* prim);
    virtual void          PopBlendMode();
    virtual void          applyBlendModeEnable(bool enabled);
protected:
    virtual void          applyBlendModeImpl(BlendMode mode, bool sourceAc = false, bool forceAc = false) = 0;
    virtual void          applyBlendModeEnableImpl(bool enabled) ;
    virtual bool          shouldRenderTargetBlend(const BlendPrimitive*) const ;
public:
    enum RasterModeType
    {
        RasterMode_Solid,
        RasterMode_Wireframe,
        RasterMode_Point,
        RasterMode_Count,
        RasterMode_Default = RasterMode_Solid
    };
    virtual bool IsRasterModeSupported(RasterModeType mode) const   ;
public:
    virtual void        PrepareCacheable(CacheablePrimitive*, bool unprepare);
    struct FilterStackEntry;
    virtual void        PushFilters(FilterPrimitive*);
    virtual void        PopFilters();
    virtual void        drawUncachedFilter(const FilterStackEntry&)  ;
    virtual void        drawCachedFilter(FilterPrimitive*)           ;
    virtual unsigned    DrawableCommandGetFlags(const DICommand* pcmd) const;
    virtual void        DrawableCxform( Texture** tex, const Matrix2F* texgen, const Cxform* cx);
    virtual void        DrawableCompare( Texture** tex, const Matrix2F* texgen);
    virtual void        DrawableCopyChannel( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableMerge( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableCopyPixels( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            bool mergeAlpha, bool destAlpha );
    virtual void        DrawablePaletteMap( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            unsigned channelMask, const UInt32* values);
    virtual void        DrawableCopyback( Render::Texture* tex, const Matrix2F& mvp, const Matrix2F& texgen, unsigned flagMask = 0xFFFFFFFF );
    virtual void        GetStats(Stats* pstats, bool clear = true);
    virtual RenderEvent& GetEvent(EventType);
    virtual TextureManager*           GetTextureManager() const = 0;
};
}}
namespace Scaleform { namespace Render {
void DICommand_Scroll::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
{
	const ImageData& src = *psrc[0];
	ImagePlane d, s;
	dest.GetPlane(0, &d);
	src.GetPlane(0, &s);
	Point<SInt32> delta = DestPoint - SourceRect.TopLeft();
	Rect<SInt32> srcImageRect(src.GetSize());
	Rect<SInt32> dstImageRect(dest.GetSize());
	Rect<SInt32> srcClippedRect, dstClippedRect;
	if (!srcImageRect.IntersectRect(&srcClippedRect, SourceRect))
		return;
	if (!(srcClippedRect + delta).IntersectRect(&dstClippedRect, dstImageRect))
		return;
	ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(),&dest);
	ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(),&(*psrc[0]));
	SInt32 x, y;
	for (y = dstClippedRect.y2 - 1; y >= dstClippedRect.y1; y--)
	{
		dstSwiz.CacheScanline(y);
		srcSwiz.CacheScanline(y - delta.y);
		for (x = dstClippedRect.x2 - 1; x >= dstClippedRect.x1; x--)
		{
			Color sCol = srcSwiz.GetPixelInScanline(x - delta.x);
			if (!pSource->IsTransparent() || !pImage->IsTransparent())
				sCol.SetAlpha(255);
			dstSwiz.SetPixelInScanline(x, sCol.ToColor32());
		}
	}
}
}}
}   // namespace f4m_1423fe9a0

// @f4 0x1423fee10
namespace f4m_1423fee10 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_SW.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423fee10
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(UInt32 raw32)                                                ;
    inline UInt32          ToColor32       () const                 { return Raw; }
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
};
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    template<class S>
    inline operator Size<S>() const            { return Size<S>((S)Width, (S)Height); }
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
    inline const Point<T>   operator - (const Point<T> &pt) const { return Point<T>(x-pt.x, y-pt.y); }
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(const Size<T> &sz)                         { SetRect(sz); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Size<T> &sz)                       { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
    inline Rect<T>& Offset(T x, T y)              { x1+=x; x2+=x; y1+=y; y2+=y; return *this; }
    inline Rect<T>& Offset(const Point<T> &pt)    { return Offset(pt.x, pt.y); }
    inline bool Intersects(const Rect<T> &r) const;
    inline bool IntersectRect(Rect<T> *pdest, const Rect<T> &r) const;
    inline const Rect<T>    operator +  ( const Point<T> &pt) const   { return Rect<T>(*this).Offset(pt); }
};
template <class T>
inline bool    Rect<T>::Intersects(const Rect<T> &r) const
{
    if ( (y2>=r.y1)&&(r.y2>=y1) )
        if ( (r.x2>=x1)&&(x2>=r.x1) )
            return 1;
    return 0;
}
template <class T>
inline bool    Rect<T>::IntersectRect(Rect<T> *pdest, const Rect<T> &r) const
{
    if (!Intersects(r)) return 0;
    pdest->x1 = (x1>r.x1) ? x1   : r.x1;
    pdest->x2 = (x2>r.x2) ? r.x2 : x2;
    pdest->y1 = (y1>r.y1) ? y1   : r.y1;
    pdest->y2 = (y2>r.y2) ? r.y2 : y2;
    return 1;
}
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class HAL;
class Renderer2D;
}}
namespace Scaleform { namespace Render {
class DepthStencilBuffer;
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
    ImageSize   GetSize() const
    {
        return ImageSize(Width, Height);
    }
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
public:
    void            GetPlane(unsigned index, ImagePlane* pplane) const;
    ImageSize       GetSize() const             { return pPlanes[0].GetSize(); }
};
struct ImageSwizzlerContext;
class ImageSwizzler
{
public:
    virtual ~ImageSwizzler() ;
    virtual void Initialize(ImageSwizzlerContext&) ;
    virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned y);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, Color c);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, UInt32 c);
    virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx,unsigned x);
};
struct ImageSwizzlerContext
{
    ImageSwizzlerContext(ImageSwizzler& swizzler, ImageData *d) :
        Swizzler(swizzler), pCurrentScanline(0), pImage(d), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
    {
        Swizzler.Initialize(*this);
    }
    ImageSwizzler&  Swizzler;
    UByte *         pCurrentScanline;
    ImageData *     pImage;
    unsigned        CachedBlockY;
    const int *     CachedBlockLine;
    ImagePlane *    pPlane;
    void CacheScanline(unsigned y)                  { Swizzler.CacheScanline(*this, y); }
    void SetPixelInScanline(unsigned x, UInt32 c)   { Swizzler.SetPixelInScanline(*this, x, c); }
    Color GetPixelInScanline(unsigned x)            { return Swizzler.GetPixelInScanline(*this, x); }
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class DepthStencilSurface : public RefCountBase<DepthStencilSurface, StatRender_TextureManager_Mem>, public ListNode<DepthStencilSurface>
{
};
class ImageUpdateSync
{
};
class MemoryManager ;
class TextureManager : public RefCountBase<TextureManager, StatRender_TextureManager_Mem>,
                       public ImageUpdateSync
{
public:
    virtual Texture*        CreateTexture(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size,
                                          unsigned use, ImageBase* pimage = 0,
                                          MemoryManager* mmanager = 0) = 0;
    virtual unsigned        GetTextureFormatSupport() const ;
    virtual unsigned        GetTextureUseCaps(ImageFormat format) = 0;
    virtual bool            IsNonPow2Supported(ImageFormat, UInt16) ;
    virtual DepthStencilSurface* CreateDepthStencilSurface(const ImageSize& size,
                                                           MemoryManager* manager = 0) = 0;
    virtual DepthStencilBuffer* CreateDSBuffer(const ImageSize& size,
                                               MemoryManager* manager = 0);
    virtual bool             CanCreateTextureCurrentThread() const ;
    virtual void             ProcessQueues();
    virtual void             BeginFrame();
    virtual void             EndFrame();
    virtual void             BeginScene()    ;
    virtual void             EndScene()      ;
    virtual ImageFormat      GetDrawableImageFormat() const ;
    virtual bool             IsDrawableImageFormat(ImageFormat format) const ;
    virtual ImageSwizzler&   GetImageSwizzler() const;
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class ContextCaptureNotify;
}
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
}}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    bool                    IsTransparent() const  { return Transparent; }
    enum OperationType
    {
        Operator_LT,
        Operator_LE,
        Operator_GT,
        Operator_GE,
        Operator_EQ,
        Operator_NE
    };
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
};
}}
namespace Scaleform { namespace Render {
struct DICommandContext
{
    Renderer2D*     pR2D;
    Render::HAL*    pHAL;
};
struct DICommand
{
protected:
    Ptr<DrawableImage> pImage;
};
struct DICommand_SourceRect : public DICommand
{
    Ptr<DrawableImage>  pSource;
    Rect<SInt32>        SourceRect;
    Point<SInt32>       DestPoint;
    bool CalculateDestClippedRect( const ImageData &src, const ImageData &dest, const Rect<SInt32>& srcRect,
        Rect<SInt32> &dstClippedRect, Point<SInt32> &delta ) const
    {
        return CalculateDestClippedRect(src.GetSize(), dest.GetSize(), srcRect, dstClippedRect, delta);
    }
    bool CalculateDestClippedRect( const ImageSize &src, const ImageSize &dest, const Rect<SInt32>& srcRect,
        Rect<SInt32> &dstClippedRect, Point<SInt32> &delta ) const;
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
};
struct DICommand_Threshold : public DICommand_SourceRectImpl<DICommand_Threshold>
{
    DrawableImage::OperationType Operation;
    unsigned      Threshold;
    unsigned      ThresholdColor;
    unsigned      Mask;
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src = 0) const;
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class RenderQueueItem
{
public:
    class Interface
    {
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
};
class ComplexMesh : public MeshBase
{
};
class MaskPrimitive : public RefCountBase<MaskPrimitive, StatRender_RenderPipeline_Mem>,
                      public RenderQueueItem::Interface
{
};
class CacheablePrimitive : public RefCountBase<CacheablePrimitive, StatRender_RenderPipeline_Mem>,
                           public RenderQueueItem::Interface
{
};
class FilterPrimitive : public CacheablePrimitive
{
};
class BlendPrimitive : public CacheablePrimitive
{
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
}}
namespace Scaleform { namespace Render {
enum EventType
{
    Event_InitHAL,
    Event_Frame,
    Event_Scene,
    Event_BeginScene,
    Event_Display,
    Event_Clear,
    Event_Mask,
    Event_PopMask,
    Event_MaskClear,
    Event_DrawPrimitive,
    Event_DrawComplex,
    Event_RenderTarget,
    Event_Filter,
    Event_ApplyBlend,
    Event_ApplyDepthStencil,
    Event_DrawableImage,
    Event_DICxform,
    Event_DICompare,
    Event_DICopyPixels,
    Event_DIMerge,
    Event_DIPaletteMap,
    Event_DIThreshold,
    Event_DICopyback,
    Event_Count
};
class RenderEvent
{
};
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
    Display_Prepass =   0x0001,
    Display_Final   =   0x0002,
    Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
public:
    struct Stats
    {
    };
protected:
    virtual bool initHAL(const HALInitParams& params);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool        IsInitialized() const ;
    virtual bool        BeginFrame();
    virtual void        EndFrame();
    virtual void        FinishFrame();
    virtual void        Flush();
    virtual bool        BeginScene();
    virtual bool        EndScene();
    virtual void        beginDisplay(BeginDisplayData* data);
    virtual void        endDisplay();
    virtual void        SetUserMatrix(const Matrix& m) ;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
    virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
    virtual Matrix2F    GetOrientationMatrix() const ;
    virtual void        updateViewport() = 0;
    virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
    virtual RenderBufferManager* GetRenderBufferManager() const ;
    virtual RenderTarget* GetDefaultRenderTarget();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
    virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
    virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
    virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
    virtual void    PopRenderTarget(unsigned flags = 0) = 0;
    virtual bool    createDefaultRenderBuffer() = 0;
    virtual void    destroyRenderBuffers();
    virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
    virtual bool        IsPrepassRequired() const ;
    virtual void        SetDisplayPass(DisplayPass pass) ;
    virtual DisplayPass GetDisplayPass() const ;
    virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void        Draw(const RenderQueueItem& item);
    virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                                               PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
    virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                                                   const StrideArray<HMatrix> &matrices) = 0;
    virtual void        PushMask_BeginSubmit(MaskPrimitive* primitive);
    virtual void        EndMaskSubmit();
    virtual void        PopMask();
    virtual void          PushBlendMode(BlendPrimitive* prim);
    virtual void          PopBlendMode();
    virtual void          applyBlendModeEnable(bool enabled);
protected:
    virtual void          applyBlendModeImpl(BlendMode mode, bool sourceAc = false, bool forceAc = false) = 0;
    virtual void          applyBlendModeEnableImpl(bool enabled) ;
    virtual bool          shouldRenderTargetBlend(const BlendPrimitive*) const ;
public:
    enum RasterModeType
    {
        RasterMode_Solid,
        RasterMode_Wireframe,
        RasterMode_Point,
        RasterMode_Count,
        RasterMode_Default = RasterMode_Solid
    };
    virtual bool IsRasterModeSupported(RasterModeType mode) const   ;
public:
    virtual void        PrepareCacheable(CacheablePrimitive*, bool unprepare);
    struct FilterStackEntry;
    virtual void        PushFilters(FilterPrimitive*);
    virtual void        PopFilters();
    virtual void        drawUncachedFilter(const FilterStackEntry&)  ;
    virtual void        drawCachedFilter(FilterPrimitive*)           ;
    virtual unsigned    DrawableCommandGetFlags(const DICommand* pcmd) const;
    virtual void        DrawableCxform( Texture** tex, const Matrix2F* texgen, const Cxform* cx);
    virtual void        DrawableCompare( Texture** tex, const Matrix2F* texgen);
    virtual void        DrawableCopyChannel( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableMerge( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableCopyPixels( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            bool mergeAlpha, bool destAlpha );
    virtual void        DrawablePaletteMap( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            unsigned channelMask, const UInt32* values);
    virtual void        DrawableCopyback( Render::Texture* tex, const Matrix2F& mvp, const Matrix2F& texgen, unsigned flagMask = 0xFFFFFFFF );
    virtual void        GetStats(Stats* pstats, bool clear = true);
    virtual RenderEvent& GetEvent(EventType);
    virtual TextureManager*           GetTextureManager() const = 0;
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x1423fb700
bool DICommand_SourceRect::CalculateDestClippedRect( const ImageSize &srcSize, const ImageSize &destSize, const Rect<SInt32>& srcRect,
                                                            Rect<SInt32>& dstClippedRect, Point<SInt32>& delta ) const
{
    delta = DestPoint - srcRect.TopLeft();
    Rect<SInt32> srcImageRect(srcSize);
    Rect<SInt32> dstImageRect(destSize);
    Rect<SInt32> srcClippedRect;
    if (!srcImageRect.IntersectRect(&srcClippedRect, srcRect))
        return false;
    if (!(srcClippedRect + delta).IntersectRect(&dstClippedRect, dstImageRect))
        return false;
    return true;
}
void DICommand_Threshold::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
{
	const ImageData& src = *psrc[0];
	ImagePlane d, s;
	dest.GetPlane(0, &d);
	src.GetPlane(0, &s);
	Point<SInt32> delta;
	Rect<SInt32> dstClippedRect;
	if(!CalculateDestClippedRect(src, dest, SourceRect, dstClippedRect, delta))
	{
		return;
	}
	ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
	ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[0]));
	SInt32 x, y;
	for (y = dstClippedRect.y1; y < dstClippedRect.y2; y++)
	{
		dstSwiz.CacheScanline(y);
		srcSwiz.CacheScanline(y - delta.y);
		for (x = dstClippedRect.x1; x < dstClippedRect.x2; x++)
		{
			Color sCol = srcSwiz.GetPixelInScanline(x - delta.x);
			UInt32 rVal = Threshold & Mask;
			UInt32 lVal = sCol.ToColor32() & Mask;
			bool compareSuccess = false;
			switch(Operation)
			{
			case DrawableImage::Operator_EQ:
				compareSuccess = (lVal == rVal);
				break;
			case DrawableImage::Operator_GE:
				compareSuccess = (lVal >= rVal);
				break;
			case DrawableImage::Operator_GT:
				compareSuccess = (lVal > rVal);
				break;
			case DrawableImage::Operator_LE:
				compareSuccess = (lVal <= rVal);
				break;
			case DrawableImage::Operator_LT:
				compareSuccess = (lVal < rVal);
				break;
			case DrawableImage::Operator_NE:
				compareSuccess = (lVal != rVal);
				break;
			}
			if (!pSource->IsTransparent())
				sCol.SetAlpha(255);
			UInt32 outColor = compareSuccess ? ThresholdColor : sCol.ToColor32();
			if (!pImage->IsTransparent())
                outColor |= (UInt32)255 << 24;
			dstSwiz.SetPixelInScanline(x, outColor);
		}
	}
}
}}
}   // namespace f4m_1423fee10
