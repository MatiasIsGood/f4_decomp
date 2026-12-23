// src/f4staging/f4blk_1422d0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <new>
#include <string.h>

// @f4 0x1422db250
namespace f4m_1422db250 {
namespace Scaleform
{
class Lock;
template <class T>
class Ptr
{
public:
    Ptr(T* ptr)
    {
        if (ptr)
            ptr->AddRef();
        pObject = ptr;
    }

    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

namespace Render
{
class DrawableImage;
class DICommandQueue;
class ImageBase;
class DrawableImageContext;
class RenderTarget;
class Fence;
class Texture;
class ImageUpdateSync;
class Palette;

enum ImageFormat { Image_None };
template <class T>
struct Size
{
    T Width;
    T Height;
};

// src: PC_PDB_2019 0x14213acf0
struct ImagePlane
{
    unsigned long Width;
    unsigned long Height;
    size_t Pitch;
    size_t DataSize;
    unsigned char* pData;
};

class ImageData
{
    ImageFormat Format;
    unsigned int Use;
    unsigned int Flags;
    unsigned int LevelCount;
    ImagePlane* pPlanes;
    Palette* pPalette;
    ImagePlane Plane0;
};

class Image
{
public:
    virtual ~Image();
    virtual void AddRef() throw();
    virtual void Release() throw();

private:
    unsigned int RefCount;
    Texture* pTexture;
    ImageUpdateSync* pUpdateSync;
    ImageBase* pImageSource;
};

namespace ContextImpl
{
class Context
{
public:
    std::aligned_storage<0x93, 1>::type CaptureState;
    bool DrawableImageChanges;
};
}

class DrawableImageContext
{
public:
    std::aligned_storage<0x148, 8>::type CaptureState;
    ContextImpl::Context* pControlContext;
};

class DICommandQueue
{
    friend class DrawableImage;

public:
    void ExecuteCommandsAndWait() throw();

protected:
    void* allocCommandFromPage(unsigned int size, Lock* lock) throw();

private:
    std::aligned_storage<0x70, 8>::type QueueState;
    Lock* QueueLockStorage;
};

class DrawableImage : public Image
{
public:
    void PerlinNoise(float frequencyX, float frequencyY, unsigned int numOctaves,
                     unsigned int randomSeed, bool stitch, bool fractal,
                     unsigned int channelMask, bool grayScale, float* offsets,
                     unsigned int offsetCount);

private:
    DrawableImage* pPrev;
    DrawableImage* pNext;
    ImageFormat Format;
    Size<unsigned long> ISize;
    volatile unsigned int DrawableImageState;
    bool Transparent;
    Ptr<DICommandQueue> pQueue;
    ImageData MappedData;
    Ptr<DrawableImage> pCPUModifiedNext;
    Ptr<DrawableImage> pGPUModifiedNext;
    Ptr<ImageBase> pDelegateImage;
    Ptr<DrawableImageContext> pContext;
    Ptr<RenderTarget> pRT;
    Ptr<Fence> pFence;
};

enum DICommandType { DICommandType_None };

struct DICommand;
struct DICommandVTable
{
    void* (*Destroy)(DICommand*, unsigned int);
    DICommandType (*GetType)(const DICommand*);
    unsigned int (*GetSize)(const DICommand*);
    unsigned int (*GetCPUCaps)(const DICommand*);
};

extern "C" const DICommandVTable DAT_142ee6ad0;
extern "C" const DICommandVTable DAT_142ee77f0;

struct DICommand
{
    DICommand(DrawableImage* image) : pVTable(&DAT_142ee6ad0), pImage(image) {}
    bool ExecuteSWOnAddCommand(DrawableImage* image) const throw();

    ~DICommand()
    {
        pVTable = &DAT_142ee6ad0;
    }

    enum { CPUCaps_Synchronous = 0x10 };
    const DICommandVTable* pVTable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_PerlinNoise : DICommand
{
    DICommand_PerlinNoise(DrawableImage* image, float frequencyX, float frequencyY,
                          unsigned int numOctaves, unsigned int randomSeed, bool stitch,
                          bool fractal, unsigned int channelMask, bool grayScale,
                          float* offsets, unsigned int offsetCount)
        : DICommand(image)
    {
        pVTable = &DAT_142ee77f0;
        FrequencyX = frequencyX;
        FrequencyY = frequencyY;
        NumOctaves = numOctaves;
        RandomSeed = randomSeed;
        Stitch = stitch;
        Fractal = fractal;
        ChannelMask = channelMask;
        GrayScale = grayScale;
        OffsetCount = offsetCount < MaxOffsets ? offsetCount : MaxOffsets;
        if (offsetCount)
            memcpy(Offsets, offsets, sizeof(*offsets) * offsetCount);
    }

    enum { MaxOffsets = 16 };
    float FrequencyX;
    float FrequencyY;
    unsigned int NumOctaves;
    unsigned int RandomSeed;
    bool Stitch;
    bool Fractal;
    unsigned int ChannelMask;
    bool GrayScale;
    float Offsets[MaxOffsets * 2];
    unsigned int OffsetCount;
};

extern "C" void FUN_1422d50f0(void* storage, const DICommand_PerlinNoise& command);

// src: PC_PDB_2019 0x1422db250
void DrawableImage::PerlinNoise(float frequencyX, float frequencyY, unsigned int numOctaves,
                                unsigned int randomSeed, bool stitch, bool fractal,
                                unsigned int channelMask, bool grayScale, float* offsets,
                                unsigned int offsetCount)
{
    DICommand_PerlinNoise command(this, frequencyX, frequencyY, numOctaves, randomSeed, stitch,
                                  fractal, channelMask, grayScale, offsets, offsetCount);
    DrawableImageContext* context = pContext.GetPtr();
    if (context)
    {
        ContextImpl::Context* controlContext = context->pControlContext;
        if (controlContext)
            controlContext->DrawableImageChanges = true;
    }

    if (!command.ExecuteSWOnAddCommand(this))
    {
        DICommandQueue* queue = pQueue.GetPtr();
        void* storage = queue->allocCommandFromPage(sizeof(command),
                                                    reinterpret_cast<Lock*>(&queue->QueueLockStorage));
        if (storage)
            FUN_1422d50f0(storage, command);
        const DICommand& queuedCommand = command;
        if (queuedCommand.pVTable->GetCPUCaps(&queuedCommand) & DICommand::CPUCaps_Synchronous)
            pQueue->ExecuteCommandsAndWait();
    }
}
}
}
}   // namespace f4m_1422db250

// @f4 0x1422dba10
namespace f4m_1422dba10 {
extern "C" {
extern void* DAT_142ee6ad0[];
extern void* DAT_142ee6c60[];
extern void* DAT_142ee7a80[];
bool __fastcall FUN_1423f5a40(const void* cmd, void* img);
void* __fastcall FUN_1423f5ec0(void* queue, size_t size, void* queueField);
void __fastcall FUN_1423f4fe0(void* queue);

}

struct Size_1422dba10 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422dba10 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422dba10 GetSize() const = 0;
};

struct Rect_1422dba10 {
    int32_t v[4];
    __forceinline Rect_1422dba10() {}
    __forceinline Rect_1422dba10(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422dba10(const Size_1422dba10& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422dba10(const Rect_1422dba10& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};

struct Point_1422dba10 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422dba10(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422dba10(const Point_1422dba10& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422dba10 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422dba10 {
    uint8_t pad00[0x148];
    ContextNotify_1422dba10* notify;
};

struct DrawableImage_1422dba10 : public RefCounted_1422dba10 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422dba10* pContext;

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

    // Queues or executes a Scroll drawable image command offsetting image pixels by (x, y).
    // src: PC_PDB_2019 0x1422dba10
    void Scroll(int32_t x, int32_t y);
};

struct Ptr_1422dba10 {
    DrawableImage_1422dba10* p;
    __forceinline Ptr_1422dba10(DrawableImage_1422dba10* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422dba10(const Ptr_1422dba10& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422dba10() {
        if (p) p->Release();
    }
};

struct DICommand_1422dba10 {
    void** vtable;
    Ptr_1422dba10 pImage;
    __forceinline DICommand_1422dba10(DrawableImage_1422dba10* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422dba10(const DICommand_1422dba10& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422dba10() { vtable = DAT_142ee6ad0; }
};

struct DICommand_SourceRectBase_1422dba10 : public DICommand_1422dba10 {
    __forceinline DICommand_SourceRectBase_1422dba10(DrawableImage_1422dba10* img) : DICommand_1422dba10(img) {
        vtable = DAT_142ee6c60;
    }
    __forceinline DICommand_SourceRectBase_1422dba10(const DICommand_SourceRectBase_1422dba10& o) : DICommand_1422dba10(o) {
        vtable = DAT_142ee6c60;
    }
};

struct DICommand_SourceRect_1422dba10 : public DICommand_SourceRectBase_1422dba10 {
    Ptr_1422dba10 pSource;
    Rect_1422dba10 SourceRect;
    Point_1422dba10 DestPoint;
    __forceinline DICommand_SourceRect_1422dba10(DrawableImage_1422dba10* img, DrawableImage_1422dba10* src,
                                           const Rect_1422dba10& r, const Point_1422dba10& pt)
        : DICommand_SourceRectBase_1422dba10(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect_1422dba10(const DICommand_SourceRect_1422dba10& o)
        : DICommand_SourceRectBase_1422dba10(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase_1422dba10 : public DICommand_SourceRect_1422dba10 {
    __forceinline DICommand_DerivedBase_1422dba10(DrawableImage_1422dba10* img, DrawableImage_1422dba10* src,
                                            const Rect_1422dba10& r, const Point_1422dba10& pt)
        : DICommand_SourceRect_1422dba10(img, src, r, pt) {
        vtable = DAT_142ee7a80;
    }
    __forceinline DICommand_DerivedBase_1422dba10(const DICommand_DerivedBase_1422dba10& o)
        : DICommand_SourceRect_1422dba10(o) {
        vtable = DAT_142ee7a80;
    }
};

struct DICommand_Scroll_1422dba10 : public DICommand_DerivedBase_1422dba10 {
    int32_t X;
    int32_t Y;

    __forceinline DICommand_Scroll_1422dba10(DrawableImage_1422dba10* img, int32_t x, int32_t y)
        : DICommand_DerivedBase_1422dba10(img, img, Rect_1422dba10(0, 0, (int32_t)img->GetSize().Width, (int32_t)img->GetSize().Height), Point_1422dba10(x, y)),
          X(x), Y(y) {}
    __forceinline DICommand_Scroll_1422dba10(const DICommand_Scroll_1422dba10& o)
        : DICommand_DerivedBase_1422dba10(o), X(o.X), Y(o.Y) {}
};

void DrawableImage_1422dba10::Scroll(int32_t x, int32_t y) {
    addCommand(DICommand_Scroll_1422dba10(this, x, y));
}
}   // namespace f4m_1422dba10

// @f4 0x1422dbec0
namespace f4m_1422dbec0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).
// src: PC_PDB_2019 0x1422dbec0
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
template<class T>
class AtomicInt : public AtomicValueBase<T>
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
    inline bool Intersects(const Rect<T> &r) const;
    inline bool IntersectRect(Rect<T> *pdest, const Rect<T> &r) const;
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
    UByte       Flags;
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
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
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
class DIPixelProvider;
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    bool        SetPixels(const Rect<SInt32>& destRect, DIPixelProvider& provider);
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
struct DICommand_SourceRect : public DICommand
{
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
};
struct DICommand_SetPixels : public DICommandImpl<DICommand_SetPixels>
{
    Rect<SInt32>        DestRect;
    DIPixelProvider&    Provider;
    mutable bool*       Result;
    DICommand_SetPixels(DrawableImage* image, Rect<SInt32> destRect, DIPixelProvider& provider, bool* result)
        : DICommandImpl<DICommand_SetPixels>(image), DestRect(destRect), Provider(provider), Result(result)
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
bool DrawableImage::SetPixels(const Rect<SInt32>& inputRect, DIPixelProvider& provider)
{
    Rect<SInt32> destRect;
    if (!Rect<SInt32>(Size<SInt32>(ISize.Width, ISize.Height)).IntersectRect(&destRect, inputRect))
        return false;
    bool result;
    DICommand_SetPixels cmd(this, destRect, provider, &result);
    addCommand(cmd);
    return result;
}
}}
}   // namespace f4m_1422dbec0
