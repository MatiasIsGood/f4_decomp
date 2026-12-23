// src/f4staging/f4blk_1422d0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1422da6b0
namespace f4m_1422da6b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).
// src: PC_PDB_2019 0x1422da6b0
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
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
class Lock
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
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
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
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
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
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
};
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
namespace Scaleform {
template <class T>
inline T*  Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual bool    CanAcquire();
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
    };
    HandlerArray*      pHandlers;
};
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
};
class WaitCondition
{
};
class Event : public Waitable, public AcquireInterface
{
};
typedef void* ThreadId;
}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
}}
namespace Scaleform { namespace Render {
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
};
class Palette
{
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
    enum ImageType
    {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_GradientImage,
        Type_TextureImage,
        Type_SubImage,
        Type_DrawableImage,
        Type_Other
    };
    virtual ImageType       GetImageType() const  ;
    virtual ImageFormat     GetFormat() const   = 0;
    virtual ImageSize       GetSize() const     = 0;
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
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RTHandle
{
    friend class Context;
    struct HandleData : public RefCountBase<HandleData, StatRender_Context_Mem>,
                        public ListNode<HandleData>
    {
    };
};
class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
};
typedef List2<Entry, EntryListAccessor> EntryList;
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
struct EntryPage : public EntryPageBase
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};
class Context
{
public:
    void    SetDIChangesRequired() { DIChangesRequired = true; }
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    bool            NextCaptureCalledInFrame;
    bool   CaptureCalled;
    volatile bool   DIChangesRequired;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
public:
    Context*            GetControlContext() const { return pControlContext; }
protected:
    Context*     RContext;
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    void        Histogram(Rect<SInt32>* rect, unsigned colors[4][256]);
protected:
    template<class C>
    void addCommand(const C& cmd);
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
    Ptr<DrawableImageContext>   pContext;
};
}}
namespace Scaleform { namespace Render {
enum DICommandType
{
    DICommandType_Map,
    DICommandType_Unmap,
    DICommandType_CreateTexture,
    DICommandType_Clear,
    DICommandType_ApplyFilter,
    DICommandType_Draw,
    DICommandType_CopyChannel,
    DICommandType_CopyPixels,
    DICommandType_ColorTransform,
    DICommandType_Compare,
    DICommandType_FillRect,
    DICommandType_FloodFill,
    DICommandType_GetColorBoundsRect,
    DICommandType_GetPixel32,
    DICommandType_GetPixels,
    DICommandType_Histogram,
    DICommandType_HitTest,
    DICommandType_Merge,
    DICommandType_Noise,
    DICommandType_PaletteMap,
    DICommandType_PerlinNoise,
    DICommandType_PixelDissolve,
    DICommandType_SetPixel32,
    DICommandType_SetPixels,
    DICommandType_Scroll,
    DICommandType_Threshold,
    DICommandType_Count
};
struct DICommand
{
    friend class DICommandSet;
    enum RenderCaps
    {
        RC_CPU           = 0x01,
        RC_GPU           = 0x02,
        RC_GPUPreference = 0x04,
        RC_GPU_NoRT      = 0x08,
        RC_CPU_Return    = 0x10,
        RC_CPU_NoModify  = 0x20,
    };
    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    bool             ExecuteSWOnAddCommand(DrawableImage* i) const;
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
    DICommandImpl(DrawableImage* image) : B(image) { }
};
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
    enum { BufferSize = 512 - 16 };
};
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        typedef char assertion_failed___FILE___298[2*!!(sizeof(C) < DIQueuePage::BufferSize)-1] ;;
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            Construct(buffer, src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src)
    {
        return AddCommand_NTS(src);
    }
    void ExecuteCommandsAndWait();
protected:
    void*           allocCommandFromPage(unsigned size, Lock* locked);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
struct DICommand_Histogram : public DICommandImpl<DICommand_Histogram>
{
    Rect<SInt32>        SourceRect;
    mutable unsigned*   Result;
    DICommand_Histogram(DrawableImage* image, Rect<SInt32> srcRect, unsigned* result)
        : DICommandImpl<DICommand_Histogram>(image), SourceRect(srcRect), Result(result)
    {
    }
    virtual DICommandType GetType() const ;
    virtual unsigned GetCPUCaps() const ;
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    if (cmd.ExecuteSWOnAddCommand(this))
        return;
    pQueue->AddCommand(cmd);
    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}
void DrawableImage::Histogram(Rect<SInt32>* rect, unsigned colors[4][256])
{
    for ( unsigned i = 0; i <4; ++i )
        memset(colors[i], 0, sizeof(colors[i]));
    Rect<SInt32> hrect;
    if ( rect )
        hrect = *rect;
    else
        hrect = Rect<SInt32>(GetSize());
    DICommand_Histogram cmd(this, hrect, (unsigned*)colors);
    addCommand(cmd);
}
}}
}   // namespace f4m_1422da6b0

// @f4 0x1422da850
namespace f4m_1422da850 {
extern "C" {
extern void* DAT_142ee6ad0[];
bool __fastcall FUN_1423f5a40(const void* cmd, void* img);
void* __fastcall FUN_1423f5ec0(void* queue, size_t size, void* queueField);
void __fastcall FUN_1423f4fe0(void* queue);
extern void* DAT_142ee7530[];
void __fastcall FUN_1422d49c0(void* dst, const void* src);
}

struct Size_1422da850 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422da850 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422da850 GetSize() const = 0;
};

struct Rect_1422da850 {
    int32_t v[4];
    __forceinline Rect_1422da850() {}
    __forceinline Rect_1422da850(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422da850(const Size_1422da850& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422da850(const Rect_1422da850& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
    __forceinline Rect_1422da850& operator=(const Rect_1422da850& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); return *this; }
};

struct Point_1422da850 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422da850() {}
    __forceinline Point_1422da850(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422da850(const Point_1422da850& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422da850 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422da850 {
    uint8_t pad00[0x148];
    ContextNotify_1422da850* notify;
};

struct DrawableImage_1422da850 : public RefCounted_1422da850 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422da850* pContext;
};

struct Ptr_1422da850 {
    RefCounted_1422da850* p;
    __forceinline Ptr_1422da850(RefCounted_1422da850* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422da850(const Ptr_1422da850& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422da850() {
        if (p) p->Release();
    }
};

struct DICommand_1422da850 {
    void** vtable;
    Ptr_1422da850 pImage;
    __forceinline DICommand_1422da850(DrawableImage_1422da850* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422da850(const DICommand_1422da850& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422da850() { vtable = DAT_142ee6ad0; }
};

struct DICommand_HitTestBase_1422da850 : public DICommand_1422da850 {
    __forceinline DICommand_HitTestBase_1422da850(DrawableImage_1422da850* img) : DICommand_1422da850(img) {
        vtable = DAT_142ee7530;
    }
};

struct DICommand_HitTest_1422da850 : public DICommand_HitTestBase_1422da850 {
    Ptr_1422da850 pSecondImage;
    Rect_1422da850 SecondArea;
    Point_1422da850 FirstPoint;
    Point_1422da850 SecondPoint;
    uint32_t FirstAlpha;
    uint32_t SecondAlpha;
    bool* pResult;

    __forceinline DICommand_HitTest_1422da850(DrawableImage_1422da850* img, const Point_1422da850& p1,
                                          const Rect_1422da850& secondRect, uint32_t a1, bool* pRes)
        : DICommand_HitTestBase_1422da850(img),
          pSecondImage(0),
          SecondArea(secondRect),
          FirstPoint(p1),
          SecondPoint(),
          FirstAlpha(a1),
          SecondAlpha(0),
          pResult(pRes) {}
};

// Queues or executes a HitTest drawable image command against a rectangle and alpha threshold.
// src: PC_PDB_2019 0x1422da850
bool HitTest_1422da850(DrawableImage_1422da850* self, const Point_1422da850& firstPt, Rect_1422da850& secondRect, uint32_t firstAlpha) {
    bool result;
    DICommand_HitTest_1422da850 cmd(self, firstPt, secondRect, firstAlpha, &result);
    if (self->pContext && self->pContext->notify) {
        self->pContext->notify->flag93 = 1;
    }
    if (!FUN_1423f5a40(&cmd, self)) {
        void* mem = FUN_1423f5ec0(self->pCmdQueue, sizeof(DICommand_HitTest_1422da850), self->pCmdQueue + 0x70);
        if (mem) {
            FUN_1422d49c0(mem, &cmd);
        }
        typedef uint8_t (__fastcall *GetCapsFn)(const void*);
        if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
            FUN_1423f4fe0(self->pCmdQueue);
        }
    }
    return result;
}
}   // namespace f4m_1422da850

// @f4 0x1422da9b0
namespace f4m_1422da9b0 {
extern "C" {
extern void* DAT_142ee6ad0[];
bool __fastcall FUN_1423f5a40(const void* cmd, void* img);
void* __fastcall FUN_1423f5ec0(void* queue, size_t size, void* queueField);
void __fastcall FUN_1423f4fe0(void* queue);
extern void* DAT_142ee7530[];
void __fastcall FUN_1422d49c0(void* dst, const void* src);
}

struct Size_1422da9b0 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422da9b0 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422da9b0 GetSize() const = 0;
};

struct Rect_1422da9b0 {
    int32_t v[4];
    __forceinline Rect_1422da9b0() {}
    __forceinline Rect_1422da9b0(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422da9b0(const Size_1422da9b0& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422da9b0(const Rect_1422da9b0& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
    __forceinline Rect_1422da9b0& operator=(const Rect_1422da9b0& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); return *this; }
};

struct Point_1422da9b0 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422da9b0() : x(0), y(0) {}
    __forceinline Point_1422da9b0(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422da9b0(const Point_1422da9b0& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422da9b0 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422da9b0 {
    uint8_t pad00[0x148];
    ContextNotify_1422da9b0* notify;
};

struct DrawableImage_1422da9b0 : public RefCounted_1422da9b0 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422da9b0* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!FUN_1423f5a40(&cmd, this)) {
            void* mem = FUN_1423f5ec0(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                FUN_1423f4fe0(pCmdQueue);
            }
        }
    }
};

struct Ptr_1422da9b0 {
    RefCounted_1422da9b0* p;
    __forceinline Ptr_1422da9b0(RefCounted_1422da9b0* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422da9b0(const Ptr_1422da9b0& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422da9b0() {
        if (p) p->Release();
    }
};

struct DICommand_1422da9b0 {
    void** vtable;
    Ptr_1422da9b0 pImage;
    __forceinline DICommand_1422da9b0(DrawableImage_1422da9b0* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422da9b0(const DICommand_1422da9b0& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422da9b0() { vtable = DAT_142ee6ad0; }
};

struct DICommand_HitTestBase_1422da9b0 : public DICommand_1422da9b0 {
    __forceinline DICommand_HitTestBase_1422da9b0(DrawableImage_1422da9b0* img) : DICommand_1422da9b0(img) {
        vtable = DAT_142ee7530;
    }
};

struct DICommand_HitTest_1422da9b0 : public DICommand_HitTestBase_1422da9b0 {
    Ptr_1422da9b0 pSecondImage;
    Rect_1422da9b0 RectPad;
    Point_1422da9b0 FirstPoint;
    Point_1422da9b0 SecondPoint;
    uint32_t FirstAlpha;
    uint32_t SecondAlpha;
    bool* pResult;

    __forceinline DICommand_HitTest_1422da9b0(DrawableImage_1422da9b0* img, RefCounted_1422da9b0* secondImg,
                                        const Point_1422da9b0& p1, const Point_1422da9b0& p2,
                                        uint32_t a1, uint32_t a2, bool* pRes)
        : DICommand_HitTestBase_1422da9b0(img),
          pSecondImage(secondImg),
          RectPad(0, 0, 0, 0),
          FirstPoint(p1), SecondPoint(p2),
          FirstAlpha(a1), SecondAlpha(a2), pResult(pRes) {}
};

// Queues or executes a HitTest drawable image command against another image and returns the hit result.
// src: PC_PDB_2019 0x1422da9b0
bool HitTest_1422da9b0(DrawableImage_1422da9b0* self, RefCounted_1422da9b0* secondImg,
                 const Point_1422da9b0& firstPt, const Point_1422da9b0& secondPt,
                 uint32_t firstAlpha, uint32_t secondAlpha) {
    bool result;
    DICommand_HitTest_1422da9b0 cmd(self, secondImg, firstPt, secondPt, firstAlpha, secondAlpha, &result);
    if (self->pContext && self->pContext->notify) {
        self->pContext->notify->flag93 = 1;
    }
    if (!FUN_1423f5a40(&cmd, self)) {
        void* mem = FUN_1423f5ec0(self->pCmdQueue, sizeof(DICommand_HitTest_1422da9b0), self->pCmdQueue + 0x70);
        if (mem) {
            FUN_1422d49c0(mem, &cmd);
        }
        typedef uint8_t (__fastcall *GetCapsFn)(const void*);
        if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
            FUN_1423f4fe0(self->pCmdQueue);
        }
    }
    return result;
}
}   // namespace f4m_1422da9b0

// @f4 0x1422dad40
namespace f4m_1422dad40 {
extern "C" {
extern void* DAT_142ee6ad0[];
extern void* DAT_142ee6c60[];
extern void* DAT_142ee75e0[];
bool __fastcall FUN_1423f5a40(const void* cmd, void* img);
void* __fastcall FUN_1423f5ec0(void* queue, size_t size, void* queueField);
void __fastcall FUN_1423f4fe0(void* queue);

}

struct Size_1422dad40 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422dad40 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422dad40 GetSize() const = 0;
};

struct Rect_1422dad40 {
    int32_t v[4];
    __forceinline Rect_1422dad40() {}
    __forceinline Rect_1422dad40(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422dad40(const Size_1422dad40& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422dad40(const Rect_1422dad40& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};

struct Point_1422dad40 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422dad40(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422dad40(const Point_1422dad40& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422dad40 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422dad40 {
    uint8_t pad00[0x148];
    ContextNotify_1422dad40* notify;
};

struct DrawableImage_1422dad40 : public RefCounted_1422dad40 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422dad40* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!FUN_1423f5a40(&cmd, this)) {
            void* mem = FUN_1423f5ec0(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                FUN_1423f4fe0(pCmdQueue);
            }
        }
    }

    // Queues or executes a Merge drawable image command blending channel multipliers from a source image.
    // src: PC_PDB_2019 0x1422dad40
    void Merge(DrawableImage_1422dad40* src, const Rect_1422dad40& srcRect, const Point_1422dad40& dstPt, uint32_t rmul, uint32_t gmul, uint32_t bmul, uint32_t amul);
};

struct Ptr_1422dad40 {
    DrawableImage_1422dad40* p;
    __forceinline Ptr_1422dad40(DrawableImage_1422dad40* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422dad40(const Ptr_1422dad40& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422dad40() {
        if (p) p->Release();
    }
};

struct DICommand_1422dad40 {
    void** vtable;
    Ptr_1422dad40 pImage;
    __forceinline DICommand_1422dad40(DrawableImage_1422dad40* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422dad40(const DICommand_1422dad40& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422dad40() { vtable = DAT_142ee6ad0; }
};

struct DICommand_SourceRectBase_1422dad40 : public DICommand_1422dad40 {
    __forceinline DICommand_SourceRectBase_1422dad40(DrawableImage_1422dad40* img) : DICommand_1422dad40(img) {
        vtable = DAT_142ee6c60;
    }
    __forceinline DICommand_SourceRectBase_1422dad40(const DICommand_SourceRectBase_1422dad40& o) : DICommand_1422dad40(o) {
        vtable = DAT_142ee6c60;
    }
};

struct DICommand_SourceRect_1422dad40 : public DICommand_SourceRectBase_1422dad40 {
    Ptr_1422dad40 pSource;
    Rect_1422dad40 SourceRect;
    Point_1422dad40 DestPoint;
    __forceinline DICommand_SourceRect_1422dad40(DrawableImage_1422dad40* img, DrawableImage_1422dad40* src,
                                           const Rect_1422dad40& r, const Point_1422dad40& pt)
        : DICommand_SourceRectBase_1422dad40(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect_1422dad40(const DICommand_SourceRect_1422dad40& o)
        : DICommand_SourceRectBase_1422dad40(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase_1422dad40 : public DICommand_SourceRect_1422dad40 {
    __forceinline DICommand_DerivedBase_1422dad40(DrawableImage_1422dad40* img, DrawableImage_1422dad40* src,
                                            const Rect_1422dad40& r, const Point_1422dad40& pt)
        : DICommand_SourceRect_1422dad40(img, src, r, pt) {
        vtable = DAT_142ee75e0;
    }
    __forceinline DICommand_DerivedBase_1422dad40(const DICommand_DerivedBase_1422dad40& o)
        : DICommand_SourceRect_1422dad40(o) {
        vtable = DAT_142ee75e0;
    }
};

struct DICommand_Merge_1422dad40 : public DICommand_DerivedBase_1422dad40 {
    uint32_t RedMultiplier;
    uint32_t GreenMultiplier;
    uint32_t BlueMultiplier;
    uint32_t AlphaMultiplier;

    __forceinline DICommand_Merge_1422dad40(DrawableImage_1422dad40* img, DrawableImage_1422dad40* src,
                                      const Rect_1422dad40& r, const Point_1422dad40& pt,
                                      uint32_t rm, uint32_t gm, uint32_t bm, uint32_t am)
        : DICommand_DerivedBase_1422dad40(img, src, r, pt),
          RedMultiplier(rm), GreenMultiplier(gm), BlueMultiplier(bm), AlphaMultiplier(am) {}
    __forceinline DICommand_Merge_1422dad40(const DICommand_Merge_1422dad40& o)
        : DICommand_DerivedBase_1422dad40(o),
          RedMultiplier(o.RedMultiplier), GreenMultiplier(o.GreenMultiplier),
          BlueMultiplier(o.BlueMultiplier), AlphaMultiplier(o.AlphaMultiplier) {}
};

void DrawableImage_1422dad40::Merge(DrawableImage_1422dad40* src, const Rect_1422dad40& srcRect, const Point_1422dad40& dstPt,
                              uint32_t rmul, uint32_t gmul, uint32_t bmul, uint32_t amul) {
    addCommand(DICommand_Merge_1422dad40(this, src, srcRect, dstPt, rmul, gmul, bmul, amul));
}
}   // namespace f4m_1422dad40
