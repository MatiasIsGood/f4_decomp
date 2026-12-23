// src/f4staging/f4blk_142320000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14232f4d0
namespace f4m_14232f4d0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Primitive.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14232f4d0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
class AtomicValueBase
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
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class SysAllocBase
{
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
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
     void    Release() const;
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
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline Ptr(C *pobj);
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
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
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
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
    template <typename T>
    class Matrix4x4;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(UInt32 raw32)                                                ;
};
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
};
}}
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class TextureManager;
class ThreadCommandQueue
{
};
}}
namespace Scaleform { namespace Render {
typedef Size<UInt32> ImageSize;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
public:
    virtual Texture*        GetTexture(TextureManager* pmanager);
};
enum WrapMode
{
    Wrap_Repeat  = 0x00,
    Wrap_Clamp   = 0x01,
    Wrap_Mask    = 0x01,
    Wrap_Count   = 2
};
enum SampleMode
{
    Sample_Point = 0x00,
    Sample_Linear= 0x02,
    Sample_Mask  = 0x02,
    Sample_Count = 2,
    Sample_Shift = 1
};
struct ImageFillMode
{
    UByte Fill;
    ImageFillMode() : Fill(Wrap_Repeat|Sample_Point) { }
};
}}
namespace Scaleform { namespace Render {
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
};
}}
namespace Scaleform { namespace Render {
struct AttributeType
{
};
struct VertexElement
{
};
struct VertexFormat
{
};
struct VertexXY16i
{
    static VertexFormat  DAT_143872f80;
};
struct VertexXY16iCF32
{
    static VertexFormat  DAT_143872f80;
};
}}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
    };
    List<ContextNode>   ActiveContextSet;
    ThreadCommandQueue* pRTCommandQueue;
    class ServiceCommand : public ThreadCommand
    {
        RenderNotify* pNotify;
    };
    ServiceCommand ServiceCommandInstance;
    virtual void    ServiceQueues();
};
class Context
{
public:
    typedef ContextImpl::RenderNotify   RenderNotify;
};
}}}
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
    friend struct DICommand;
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class VertexOutput;
class MeshBase;
class MeshCacheItem;
class FillData;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
    UPInt       StagingBufferSize;
    UPInt       StagingBufferOffset;
    UPInt       StagingBufferIndexOffset;
    unsigned    PinCount;
    unsigned    VertexCount;
    unsigned    IndexCount;
    virtual ~MeshStagingNode() ;
};
struct Scale9GridData : public RefCountBase<Scale9GridData, Stat_Default_Mem>
{
};
struct StrokeGenerator;
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
    virtual void    AddRef() ;
    virtual void    Release() ;
    virtual bool    GetData(MeshBase *mesh, VertexOutput* out,
        unsigned meshGenFlags) = 0;
    virtual void    OnEvict(MeshBase *mesh) ;
    virtual RectF   GetIdentityBounds() const;
    virtual RectF   GetBounds(const Matrix2F& m) const;
    virtual RectF   GetCorrectBounds(const Matrix2F& m, float morphRatio, StrokeGenerator* gen, const ToleranceParams* tol) const;
    virtual bool    HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                 StrokeGenerator* gen, const ToleranceParams* tol) const;
    virtual unsigned    GetLayerCount() const ;
    virtual unsigned    GetFillCount(unsigned layer, unsigned meshGenFlags) const;
    virtual void        GetFillData(FillData* data, unsigned layer,
        unsigned fillIndex, unsigned meshGenFlags);
    virtual void        GetFillMatrix(MeshBase *mesh, Matrix2F* matrix, unsigned layer,
        unsigned fillIndex, unsigned meshGenFlags);
    virtual bool IsValid() const ;
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
    Renderer2DImpl* pRenderer2D;
    Ptr<MeshProvider>   pProvider;
    Ptr<Scale9GridData> pScale9Grid;
    Matrix2F    ViewMatrix;
    float       MorphRatio;
    unsigned    Layer;
    unsigned    MGFlags;
public:
    MeshProvider*   GetProvider() const { return pProvider; }
    Renderer2DImpl* GetRenderer()     const { return pRenderer2D; }
    float           GetMorphRatio()   const { return MorphRatio; }
    unsigned        GetLayer()        const { return Layer; }
    unsigned        GetMeshGenFlags() const { return MGFlags; }
};
enum FillMergeFlags
{
    FillMerge_None   = 0x00,
    FillMerge_EAlpha = 0x01,
    FillMerge_Weight = 0x02,
    FillMerge_EAlpha_Weight = FillMerge_EAlpha|FillMerge_Weight
};
enum PrimitiveFillType
{
    PrimFill_None,
    PrimFill_Mask,
    PrimFill_SolidColor,
    PrimFill_VColor,
    PrimFill_VColor_EAlpha,
    PrimFill_Texture,
    PrimFill_Texture_EAlpha,
    PrimFill_Texture_VColor,
    PrimFill_Texture_VColor_EAlpha,
    PrimFill_2Texture,
    PrimFill_2Texture_EAlpha,
    PrimFill_UVTexture,
    PrimFill_UVTextureAlpha_VColor,
    PrimFill_UVTextureDFAlpha_VColor,
    PrimFill_Type_Count
};
struct PrimitiveFillData
{
    PrimitiveFillType Type;
    Color             SolidColor;
    ImageFillMode     FillModes[2];
    Ptr<Texture>      Textures[2];
    const VertexFormat* pFormat;
    PrimitiveFillData(PrimitiveFillType type, const VertexFormat* format);
};
enum FillType
{
    Fill_None,
    Fill_Mask,
    Fill_SolidColor,
    Fill_VColor,
    Fill_Image,
    Fill_Gradient,
    Fill_VColor_TestKey
};
class FillData
{
public:
    FillData(FillType type = Fill_VColor);
public:
    FillType            Type;
    union
    {
        UInt32          Color;
        GradientData*   pGradient;
        Image*          pImage;
    };
    PrimitiveFillType   PrimFill;
    ImageFillMode       FillMode;
    const VertexFormat* pVFormat;
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
protected:
    const PrimitiveFillData Data;
public:
    const VertexFormat* GetVertexFormat() const             { return Data.pFormat; }
};
class PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, StatRender_TreeCache_Mem>
{
public:
    PrimitiveFill* CreateFill(const PrimitiveFillData& initdata);
    PrimitiveFill* CreateMergedFill(unsigned mergeFlags, const VertexFormat* vformat,
                                    const FillData* fd0, const FillData* fd1,
                                    Ptr<Image>* gradientImg0, Ptr<Image>* gradientImg1,
                                    TextureManager* mng, float morphRatio);
private:
    Image*  createGradientImage(GradientData* data, float morphRatio);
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
    friend class PrimitiveBatch;
};
class ComplexMesh : public MeshBase
{
    struct UpdateNode : public ListNode<UpdateNode>
    {
    } UpdateListNode;
public:
    struct FillRecord
    {
        Ptr<PrimitiveFill>  pFill;
        const VertexFormat* pFormats[2];
        unsigned            IndexOffset;
        UPInt               VertexByteOffset;
        unsigned            VertexCount;
        unsigned            FillMatrixIndex[2];
        unsigned            MergeFlags;
    };
private:
    void updateFillMatrixCache(const Matrix2F& vertexMatrix);
    bool updateFills();
    PrimitiveFillManager* pFillManager;
    MeshCacheItem*      pCacheMeshItem;
    bool                AllocTooBig;
    Matrix2F            VertexMatrix;
    ArrayLH<FillRecord> FillRecords;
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
enum HALNotifyType
{
    HAL_Initialize,
    HAL_Shutdown,
    HAL_PrepareForReset,
    HAL_RestoreAfterReset,
    HAL_FinalPassBegin,
};
class HALNotify : public ListNode<HALNotify>
{
public:
    virtual void OnHALEvent(HALNotifyType type) = 0;
};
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
class Renderer2DImpl : public NewOverrideBase<StatRender_Mem>,
                       public Context::RenderNotify, public HALNotify
{
    Ptr<HAL>                pHal;
public:
    HAL*                    GetHAL()        const { return pHal; }
};
}}
namespace Scaleform { namespace Render {
PrimitiveFillType GetMergedFillType(FillType ft0, FillType ft1, unsigned mergeFlags);
// @f4-second-body 0x14232c8f0
PrimitiveFill* PrimitiveFillManager::CreateMergedFill(
    unsigned mergeFlags, const VertexFormat* vformat,
    const FillData* fd0, const FillData* fd1,
    Ptr<Image>* gradientImg0, Ptr<Image>* gradientImg1, TextureManager* textureManager,
    float morphRatio)
{
    bool merge = (mergeFlags & FillMerge_Weight) != 0;
    (merge);
    FillType ft0  = fd0->Type;
    FillType ft1  = fd1->Type;
    Image*   img0 = fd0->pImage;
    Image*   img1 = fd1->pImage;
    if (ft0 == Fill_Gradient)
    {
        *gradientImg0 = *createGradientImage(fd0->pGradient, morphRatio);
        img0 = *gradientImg0;
        ft0 = Fill_Image;
    }
    if (ft1 == Fill_Gradient)
    {
        *gradientImg1 = *createGradientImage(fd1->pGradient, morphRatio);
        img1 = *gradientImg1;
        ft1 = Fill_Image;
    }
    if (ft0 == Fill_VColor_TestKey)
        ft0 = Fill_VColor;
    if (ft1 == Fill_VColor_TestKey)
        ft1 = Fill_VColor;
    PrimitiveFillType mergedFillType = GetMergedFillType(ft0, ft1, mergeFlags);
    PrimitiveFillData data(mergedFillType, vformat);
    switch(mergedFillType)
    {
        case PrimFill_Mask:
            break;
        case PrimFill_SolidColor:
            data.SolidColor = fd0->Color;
            break;
        case PrimFill_VColor:
        case PrimFill_VColor_EAlpha:
            if (fd0->Type== Fill_VColor_TestKey)
            {
                data.SolidColor = fd0->Color;
            }
            break;
        case PrimFill_2Texture:
        case PrimFill_2Texture_EAlpha:
            data.Textures[1] = img1->GetTexture(textureManager);
            data.FillModes[1]= fd1->FillMode;
        case PrimFill_Texture:
        case PrimFill_Texture_VColor:
        case PrimFill_Texture_EAlpha:
        case PrimFill_Texture_VColor_EAlpha:
            data.Textures[0] = img0->GetTexture(textureManager);
            data.FillModes[0]= fd0->FillMode;
            break;
        default:
            ((void)0);
            return 0;
    }
    return CreateFill(data);
}
FillData::FillData(FillType type)
:   Type(type),
    Color(0),
    PrimFill(PrimFill_VColor_EAlpha),
    FillMode(),
    pVFormat(&VertexXY16iCF32::DAT_143872f80)
{
    if (type != Fill_VColor)
    {
        if (type == Fill_Mask)
        {
            PrimFill = PrimFill_Mask;
            pVFormat = &VertexXY16i::DAT_143872f80;
        }
        else
        {
        }
    }
}
bool ComplexMesh::updateFills()
{
    if (!GetProvider()->IsValid())
        return false;
    TextureManager* textureManager = GetRenderer()->GetHAL()->GetTextureManager();
    for (unsigned i = 0; i < FillRecords.GetSize(); i++)
    {
        FillRecord& fr  = FillRecords[i];
        if (fr.pFill)
        {
            FillData    fd[2];
            Ptr<Image>  gi[2];
            GetProvider()->GetFillData(&fd[0], GetLayer(), fr.FillMatrixIndex[0], GetMeshGenFlags());
            GetProvider()->GetFillData(&fd[1], GetLayer(), fr.FillMatrixIndex[1], GetMeshGenFlags());
            Ptr<PrimitiveFill> mergedFill = *pFillManager->CreateMergedFill(fr.MergeFlags,
                fr.pFill->GetVertexFormat(),
                &fd[0], &fd[1],
                &gi[0], &gi[1], textureManager, GetMorphRatio());
            if (!mergedFill)
            {
                continue;
            }
            fr.pFill = mergedFill;
        }
    }
    updateFillMatrixCache(VertexMatrix);
    return true;
}
}}
}   // namespace f4m_14232f4d0
