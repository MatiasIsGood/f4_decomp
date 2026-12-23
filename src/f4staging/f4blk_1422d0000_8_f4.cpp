// src/f4staging/f4blk_1422d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1422d8400
namespace f4m_1422d8400 {
extern "C" {
extern void* DAT_142ee6ad0[];
extern void* DAT_142ee6c60[];
extern void* DAT_142ee70c0[];
bool __fastcall FUN_1423f5a40(const void* cmd, void* img);
void* __fastcall FUN_1423f5ec0(void* queue, size_t size, void* queueField);
void __fastcall FUN_1423f4fe0(void* queue);

}

struct Size_1422d8400 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422d8400 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422d8400 GetSize() const = 0;
};

struct Rect_1422d8400 {
    int32_t v[4];
    __forceinline Rect_1422d8400() {}
    __forceinline Rect_1422d8400(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422d8400(const Size_1422d8400& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422d8400(const Rect_1422d8400& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};

struct Point_1422d8400 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422d8400(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422d8400(const Point_1422d8400& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422d8400 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422d8400 {
    uint8_t pad00[0x148];
    ContextNotify_1422d8400* notify;
};

struct DrawableImage_1422d8400 : public RefCounted_1422d8400 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422d8400* pContext;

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

    // Queues or executes a Compare drawable image command comparing two source drawable images.
    // src: PC_PDB_2019 0x1422d8400
    void Compare(DrawableImage_1422d8400* src0, DrawableImage_1422d8400* src1);
};

struct Ptr_1422d8400 {
    DrawableImage_1422d8400* p;
    __forceinline Ptr_1422d8400(DrawableImage_1422d8400* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422d8400(const Ptr_1422d8400& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422d8400() {
        if (p) p->Release();
    }
};

struct DICommand_1422d8400 {
    void** vtable;
    Ptr_1422d8400 pImage;
    __forceinline DICommand_1422d8400(DrawableImage_1422d8400* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422d8400(const DICommand_1422d8400& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422d8400() { vtable = DAT_142ee6ad0; }
};

struct DICommand_SourceRectBase_1422d8400 : public DICommand_1422d8400 {
    __forceinline DICommand_SourceRectBase_1422d8400(DrawableImage_1422d8400* img) : DICommand_1422d8400(img) {
        vtable = DAT_142ee6c60;
    }
    __forceinline DICommand_SourceRectBase_1422d8400(const DICommand_SourceRectBase_1422d8400& o) : DICommand_1422d8400(o) {
        vtable = DAT_142ee6c60;
    }
};

struct DICommand_SourceRect_1422d8400 : public DICommand_SourceRectBase_1422d8400 {
    Ptr_1422d8400 pSource;
    Rect_1422d8400 SourceRect;
    Point_1422d8400 DestPoint;
    __forceinline DICommand_SourceRect_1422d8400(DrawableImage_1422d8400* img, DrawableImage_1422d8400* src,
                                           const Rect_1422d8400& r, const Point_1422d8400& pt)
        : DICommand_SourceRectBase_1422d8400(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect_1422d8400(const DICommand_SourceRect_1422d8400& o)
        : DICommand_SourceRectBase_1422d8400(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase_1422d8400 : public DICommand_SourceRect_1422d8400 {
    __forceinline DICommand_DerivedBase_1422d8400(DrawableImage_1422d8400* img, DrawableImage_1422d8400* src,
                                            const Rect_1422d8400& r, const Point_1422d8400& pt)
        : DICommand_SourceRect_1422d8400(img, src, r, pt) {
        vtable = DAT_142ee70c0;
    }
    __forceinline DICommand_DerivedBase_1422d8400(const DICommand_DerivedBase_1422d8400& o)
        : DICommand_SourceRect_1422d8400(o) {
        vtable = DAT_142ee70c0;
    }
};

struct DICommand_Compare_1422d8400 : public DICommand_DerivedBase_1422d8400 {
    Ptr_1422d8400 pSource1;

    __forceinline DICommand_Compare_1422d8400(DrawableImage_1422d8400* img, DrawableImage_1422d8400* src0, DrawableImage_1422d8400* src1,
                                        const Rect_1422d8400& r, const Point_1422d8400& pt)
        : DICommand_DerivedBase_1422d8400(img, src0, r, pt), pSource1(src1) {}
    __forceinline DICommand_Compare_1422d8400(const DICommand_Compare_1422d8400& o)
        : DICommand_DerivedBase_1422d8400(o), pSource1(o.pSource1) {}
};

void DrawableImage_1422d8400::Compare(DrawableImage_1422d8400* src0, DrawableImage_1422d8400* src1) {
    addCommand(DICommand_Compare_1422d8400(this, src0, src1, Rect_1422d8400(GetSize()), Point_1422d8400(0, 0)));
}
}   // namespace f4m_1422d8400

// @f4 0x1422d8660
namespace f4m_1422d8660 {
extern "C" {
extern void* DAT_142ee6ad0[];
extern void* DAT_142ee6c60[];
extern void* DAT_142ee6e70[];
bool __fastcall FUN_1423f5a40(const void* cmd, void* img);
void* __fastcall FUN_1423f5ec0(void* queue, size_t size, void* queueField);
void __fastcall FUN_1423f4fe0(void* queue);

}

struct Size_1422d8660 {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted_1422d8660 {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size_1422d8660 GetSize() const = 0;
};

struct Rect_1422d8660 {
    int32_t v[4];
    __forceinline Rect_1422d8660() {}
    __forceinline Rect_1422d8660(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422d8660(const Size_1422d8660& sz) { v[0] = 0; v[1] = 0; v[2] = (int32_t)sz.Width; v[3] = (int32_t)sz.Height; }
    __forceinline void SetRect(int32_t a, int32_t b, int32_t c, int32_t d) { v[0] = a; v[1] = b; v[2] = c; v[3] = d; }
    __forceinline Rect_1422d8660(const Rect_1422d8660& o) { SetRect(o.v[0], o.v[1], o.v[2], o.v[3]); }
};

struct Point_1422d8660 {
    int32_t x;
    int32_t y;
    __forceinline Point_1422d8660(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point_1422d8660(const Point_1422d8660& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify_1422d8660 {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context_1422d8660 {
    uint8_t pad00[0x148];
    ContextNotify_1422d8660* notify;
};

struct DrawableImage_1422d8660 : public RefCounted_1422d8660 {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context_1422d8660* pContext;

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

    // Queues or executes a CopyChannel drawable image command copying one color channel from source to destination.
    // src: PC_PDB_2019 0x1422d8660
    void CopyChannel(DrawableImage_1422d8660* src, const Rect_1422d8660& srcRect, const Point_1422d8660& dstPt, uint32_t srcCh, uint32_t dstCh);
};

struct Ptr_1422d8660 {
    DrawableImage_1422d8660* p;
    __forceinline Ptr_1422d8660(DrawableImage_1422d8660* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr_1422d8660(const Ptr_1422d8660& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr_1422d8660() {
        if (p) p->Release();
    }
};

struct DICommand_1422d8660 {
    void** vtable;
    Ptr_1422d8660 pImage;
    __forceinline DICommand_1422d8660(DrawableImage_1422d8660* img) : vtable(DAT_142ee6ad0), pImage(img) {}
    __forceinline DICommand_1422d8660(const DICommand_1422d8660& o) : vtable(DAT_142ee6ad0), pImage(o.pImage) {}
    __forceinline ~DICommand_1422d8660() { vtable = DAT_142ee6ad0; }
};

struct DICommand_SourceRectBase_1422d8660 : public DICommand_1422d8660 {
    __forceinline DICommand_SourceRectBase_1422d8660(DrawableImage_1422d8660* img) : DICommand_1422d8660(img) {
        vtable = DAT_142ee6c60;
    }
    __forceinline DICommand_SourceRectBase_1422d8660(const DICommand_SourceRectBase_1422d8660& o) : DICommand_1422d8660(o) {
        vtable = DAT_142ee6c60;
    }
};

struct DICommand_SourceRect_1422d8660 : public DICommand_SourceRectBase_1422d8660 {
    Ptr_1422d8660 pSource;
    Rect_1422d8660 SourceRect;
    Point_1422d8660 DestPoint;
    __forceinline DICommand_SourceRect_1422d8660(DrawableImage_1422d8660* img, DrawableImage_1422d8660* src,
                                           const Rect_1422d8660& r, const Point_1422d8660& pt)
        : DICommand_SourceRectBase_1422d8660(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect_1422d8660(const DICommand_SourceRect_1422d8660& o)
        : DICommand_SourceRectBase_1422d8660(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase_1422d8660 : public DICommand_SourceRect_1422d8660 {
    __forceinline DICommand_DerivedBase_1422d8660(DrawableImage_1422d8660* img, DrawableImage_1422d8660* src,
                                            const Rect_1422d8660& r, const Point_1422d8660& pt)
        : DICommand_SourceRect_1422d8660(img, src, r, pt) {
        vtable = DAT_142ee6e70;
    }
    __forceinline DICommand_DerivedBase_1422d8660(const DICommand_DerivedBase_1422d8660& o)
        : DICommand_SourceRect_1422d8660(o) {
        vtable = DAT_142ee6e70;
    }
};

struct DICommand_CopyChannel_1422d8660 : public DICommand_DerivedBase_1422d8660 {
    uint32_t SourceChannel;
    uint32_t DestChannel;

    __forceinline DICommand_CopyChannel_1422d8660(DrawableImage_1422d8660* img, DrawableImage_1422d8660* src,
                                            const Rect_1422d8660& r, const Point_1422d8660& pt,
                                            uint32_t sc, uint32_t dc)
        : DICommand_DerivedBase_1422d8660(img, src, r, pt), SourceChannel(sc), DestChannel(dc) {}
    __forceinline DICommand_CopyChannel_1422d8660(const DICommand_CopyChannel_1422d8660& o)
        : DICommand_DerivedBase_1422d8660(o), SourceChannel(o.SourceChannel), DestChannel(o.DestChannel) {}
};

void DrawableImage_1422d8660::CopyChannel(DrawableImage_1422d8660* src, const Rect_1422d8660& srcRect, const Point_1422d8660& dstPt,
                                    uint32_t srcCh, uint32_t dstCh) {
    addCommand(DICommand_CopyChannel_1422d8660(this, src, srcRect, dstPt, srcCh, dstCh));
}
}   // namespace f4m_1422d8660

// @f4 0x1422d8820
namespace f4m_1422d8820 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).
// src: PC_PDB_2019 0x1422d8820
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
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
class MemoryHeap;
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
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline explicit Point(T value)     { SetPoint(value); }
    inline Point(const Point<T> &pt)   { SetPoint(pt); }
    inline void SetPoint(T val)                { x=y=val; }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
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
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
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
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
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
class MappedTextureBase : public NewOverrideBase<StatRender_TextureManager_Mem>
{
    friend class Texture;
};
class Image;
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
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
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
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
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
    friend class  DICommandSet;
public:
    void        CopyPixels(DrawableImage* source,
                           const Rect<SInt32>& sourceRect, const Point<SInt32>& destPoint,
                           DrawableImage* alphaSource = 0, const Point<SInt32>* alphaPoint = 0,
                           bool mergeAlpha = false);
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
    Ptr<DrawableImage>  pSource;
    Rect<SInt32>        SourceRect;
    Point<SInt32>       DestPoint;
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source,
                         const Rect<SInt32>& sr, const Point<SInt32>& dp)
        : DICommand(image), pSource(source), SourceRect(sr), DestPoint(dp)
    {
    }
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source,
                             const Rect<SInt32>& sr, const Point<SInt32>& dp)
        : DICommand_SourceRect(image, source, sr, dp)
    { }
};
struct DICommand_CopyPixels : public DICommand_SourceRectImpl<DICommand_CopyPixels>
{
    Ptr<DrawableImage>  pAlphaSource;
    Point<SInt32>       AlphaPoint;
    bool                MergeAlpha;
    DICommand_CopyPixels(DrawableImage* image, DrawableImage* source,
                         const Rect<SInt32>& sourceRect, const Point<SInt32>& destPoint,
                         DrawableImage* alphaSource, const Point<SInt32>* alphaPoint,
                         bool mergeAlpha)
    : DICommand_SourceRectImpl<DICommand_CopyPixels>(image, source, sourceRect, destPoint),
      pAlphaSource(alphaSource),
      AlphaPoint(alphaPoint ? *alphaPoint : Point<SInt32>(0)),
      MergeAlpha(mergeAlpha)
    { }
    virtual DICommandType GetType() const ;
    virtual unsigned GetCPUCaps() const ;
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
void DrawableImage::CopyPixels(DrawableImage* source,
                               const Rect<SInt32>& sourceRect, const Point<SInt32>& destPoint,
					           DrawableImage* alphaSource, const Point<SInt32>* alphaPoint,
                               bool mergeAlpha)
{
    addCommand(
        DICommand_CopyPixels(this, source, sourceRect, destPoint, alphaSource, alphaPoint, mergeAlpha));
}
}}
}   // namespace f4m_1422d8820

// @f4 0x1422d8a90
namespace f4m_1422d8a90 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp:760, DrawableImage::Draw (Image overload)
// src: PC_PDB_2019 0x1422d8a90

namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned char       UInt8;
typedef unsigned char       UByte;
typedef unsigned short      UInt16;
typedef unsigned int        UInt32;
typedef unsigned __int64    UInt64;
typedef long                LONG;
typedef long                SInt32;
typedef __int64             LONG64;
typedef void*               ThreadId;
}

inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { (void)n; return ptr; }
inline void    operator delete     (void *ptr, void *ptr2)           { (void)ptr; (void)ptr2; }

namespace Scaleform {

struct AtomicOpsRawBase
{
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    volatile T  Value;  // src: Kernel/SF_Atomic.h:733
    explicit inline AtomicValueBase(T val)    { Ops::Store_Release(&Value, val); }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    explicit inline AtomicPtr(T* val) : AtomicValueBase<T*>(val)   { }
};
class Lock
{
};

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

class RefCountImplCore
{
protected:
    volatile int    RefCount;  // src: Kernel/SF_RefCount.h:70
public:
    inline RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
    inline RefCountNTSImplCore() : RefCount(1) { }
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
    void    AddRef();
    void    Release();
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz);
    void  operator delete(void* p);
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat> { };

template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0) { }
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
    inline Ptr(C &robj) : pObject(&robj) { }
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
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C& operator * ()  const         { return *pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};

template<int Stat>
class NewOverrideBase { };

class Waitable { };
class AcquireInterface { };
class MutexImpl;
class WaitConditionImpl;
class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl*  pImpl;
public:
    Mutex(bool recursive = 1, bool multiWait = 0);
};
class WaitCondition
{
    WaitConditionImpl* pImpl;
public:
    WaitCondition() { }
};
class Event : public Waitable, public AcquireInterface
{
    Event*      pImpl;
public:
    Event(bool initiallySet = 0, bool multiWait = 0, bool manualReset = 0);
};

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

template <class T>
inline T*  Construct(void *p)
{
    return ::new(p) T;
}
template <class T>
inline T*  Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}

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
public:
    List() { Root.pNext = (B*)&Root; Root.pPrev = (B*)&Root; }
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};

struct AllocInfo;
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    virtual void R0(); virtual void R1(); virtual void R2(); virtual void R3();
    virtual void R4(); virtual void R5(); virtual void R6(); virtual void R7();
    virtual void R8(); virtual void R9();
    virtual void* Alloc(UPInt size, const AllocInfo* pinfo = 0);
};
class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
    static void* Alloc(UPInt size) { return pGlobalHeap->Alloc(size); }
};
template<class Base, int StatType>
void* RefCountBaseStatImpl<Base, StatType>::operator new(UPInt sz)
{
    return Memory::Alloc(sz);
}
template<class Base, int StatType>
void RefCountBaseStatImpl<Base, StatType>::operator delete(void* p)
{
    (void)p;
}
}

namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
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
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}

namespace Scaleform { namespace Render {

class Color
{
public:
    union
    {
        UInt32  Raw;
    };
    inline Color() { Raw = 0; }
};

struct __declspec(align(16)) Cxform
{
    float M[2][4];
};

enum ImageFormat
{
    Image_None          = 0,
};

template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size()                      { }
    inline Size(const Size<T> &sz)     ;
    inline Size(T w, T h)              { SetSize(w, h); }
    inline void SetSize(T w, T h)      { Width = w; Height = h; }
    template<class S>
    inline operator Size<S>() const    { return Size<S>((S)Width, (S)Height); }
};
typedef Size<UInt32> ImageSize;

template <class T>
class Point
{
public:
    T   x, y;
};

template <class T>
class RectData
{
public:
    T   x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect()                                          { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T>& r)                          { SetRect(r); }
    inline Rect(const Size<T>& sz)                         { SetRect(sz); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T left, T top, T right, T bottom)
    { x1 = left; y1 = top; x2 = right; y2 = bottom; }
    inline void SetRect(const Size<T>& sz)                 { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    inline const Rect<T>& operator = (const Rect<T>& r)
    { SetRect(r); return *this; }
    template<class S>
    inline operator Rect<S>() const                          { return Rect<S>((S)x1, (S)y1, (S)x2, (S)y2); }
};

template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    using Matrix2x4Data<T>::M;
    inline Matrix2x4();
    void     SetIdentity();
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
void Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
extern const Matrix2F DAT_1436d4300;
template <typename T>
class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    T   M[Rows][4];
};
template <typename T>
class Matrix3x4 : public Matrix3x4Data<T>
{
};
typedef Matrix3x4<float> Matrix3F;

enum BlendMode
{
    Blend_None,
    Blend_Normal
};

class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;

    enum
    {
        View_IsRenderTexture    = 1,
    };

    Viewport()
    {
        BufferWidth = 0; BufferHeight = 0;
        Left = Top = 0; Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0; Flags = 0;
    }
    Viewport(Size<int> bufferSize, Rect<int> view, unsigned flags = 0)
    {
        BufferWidth = bufferSize.Width;
        BufferHeight = bufferSize.Height;
        Left = view.x1;
        Top = view.y1;
        Width = view.x2-view.x1;
        Height = view.y2-view.y1;
        Flags = flags;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
    }
};

struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
};
class Palette
{
public:
    void Release();
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
public:
    ImageData()
        : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) { }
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
public:
    Image(Texture* ptexture = 0, ImageUpdateSync* psync = 0)
        : pTexture(ptexture), pUpdateSync(psync), pInverseMatrix(0)
    {
        if (ptexture)
            ptexture->AddRef();
    }
    virtual ImageFormat     GetFormat() const = 0;
    virtual unsigned        GetUse() const = 0;
    virtual ImageSize       GetSize() const = 0;
};

typedef Rect<float>  RectF;
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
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
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
    Ptr<Image>          pImage;
    Ptr<GradientData>   pGradient;
    Matrix2F            ImageMatrix;
    ImageFillMode       FillMode;
    unsigned            BindIndex;
    ComplexFill():BindIndex(~0u) {}
};
struct FillStyleType
{
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
};
struct StrokeStyleType
{
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
    virtual void    AddRef() ;
    virtual void    Release() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
public:
    virtual void Release() ;
};
class MeshKeyManager;
class MeshKeySet;
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    friend class MeshKeySet;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9gNone,
        I9gNormalSlice,
        I9gMergedSlice
    };
    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType  Image9GridType;
    };
private:
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
    UPInt                       pad_68;
    RectF                       IdentityBounds;
    bool                        GradientMorph;
    bool                        Strokes;
};
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
    enum DataStatus
    {
        Status_Clean,
        Status_StartLayer,
        Status_StartPath,
        Status_MoveTo,
        Status_EdgeTo,
        Status_EndPath,
        Status_EndShape
    };
public:
    ShapeDataFloatTempl(ContainerType* c, unsigned staringPos) :
        Status(Status_Clean),
        Fills(),
        Strokes(),
        Data(c),
        StartingPos(staringPos),
        StartX(0), StartY(0),
        LastX(0), LastY(0)
    {}
    unsigned AddFillStyle(const FillStyleType& fill)
    {
        Fills.PushBack(fill);
        return (unsigned)Fills.GetSize();
    }
    void StartLayer();
    void StartPath(unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle);
private:
    DataStatus                  Status;
    ArrayLH<FillStyleType>      Fills;
    ArrayLH<StrokeStyleType>    Strokes;
    ContainerType*              Data;
    unsigned                    StartingPos;
    float                       StartX, StartY;
    float                       LastX, LastY;
};
class ShapeDataFloat : public ShapeDataFloatTempl<Array<UByte> >
{
    typedef ShapeDataFloatTempl<Array<UByte> > BaseType;
public:
    ShapeDataFloat() : BaseType(&Container, 0) {}
private:
    Array<UByte> Container;
};
class ShapeDataFloatMP : public ShapeMeshProvider
{
public:
    ShapeDataFloatMP();
    unsigned AddFillStyle(const FillStyleType& fill) { return pData->AddFillStyle(fill); }
    void StartLayer()
    {
        pData->StartLayer();
    }
    void StartPath(unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle)
    {
        pData->StartPath(leftStyle, rightStyle, strokeStyle);
    }
    void RectanglePath(float x1, float y1, float x2, float y2);
    void CountLayers();
private:
    Ptr<ShapeDataFloat> pData;
};

class TreeCacheNode;
class RenderTarget;
class Fence;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;

class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
public:
    virtual void Execute() = 0;
};
class ThreadCommandQueue;
class DICommandQueue;

namespace ContextImpl {

class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RenderNotify;
struct EntryListAccessor;
struct EntryPage;
class Entry;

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
public:
    void AddRef() { RefCount++; }
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper();
    EntryData* getWritableData(unsigned changeBits);
};
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;

class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
    virtual ~EntryData();
    UInt16      Type;
    UInt16      Flags;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
    virtual void OnCapture() { }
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
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;

    template<class T>
    T*      CreateEntry()
    {
        EntryData* pdata = (EntryData*)pHeap->Alloc(sizeof(typename T::NodeData), 0);
        if (pdata)
            new (pdata) typename T::NodeData();
        return (T*)createEntryHelper(pdata);
    }

    void    SetDIChangesRequired() { DIChangesRequired = true; }

    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*     pRenderer;
    bool              MultiThreadedUse;
    bool              NextCaptureCalledInFrame;
    volatile bool     CaptureCalled;
    volatile bool     DIChangesRequired;
    Event* volatile   pShutdownEvent;
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
    ContextNode       RenderNode;
    List<void>        RTHandleList;
    Snapshot*         pSnapshots[SS_Total_States];
    UInt64            SnapshotFrameIds[SS_Total_States];
    UInt64            FinalizedFrameId;
private:
    Entry*      createEntryHelper(EntryData* pdata);
};

template <class C, class B>
class ContextData_ImplMixin : public B
{
public:
    ContextData_ImplMixin(Context::EntryData::EntryType type = Context::EntryData::ET_Base)
        : B(type) { }
};

} // namespace Scaleform::Render::ContextImpl

class TreeNode;
class TreeContainer;

class TreeNodeArray
{
public:
    struct ArrayData
    {
        int RefCount;
        UPInt Size;
        TreeNode* pNodes[2];
    };
    union {
        TreeNode* pNodes[2];
        UPInt pData[2];
    };
    TreeNodeArray() { pNodes[0] = pNodes[1] = 0; }
    bool hasArrayData() const { return (pData[0] & 1) != 0; }
    ArrayData* getArrayData() const { return (ArrayData*)(pData[0] & ~(UPInt)1); }
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode* const* nodes;
        if (hasArrayData())
        {
            ArrayData* data = getArrayData();
            nodes = data->pNodes;
        }
        else
        {
            nodes = pNodes;
        }
        return nodes[index];
    }
};

class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        Matrix3F    M34;
        char        States[0x10];
        Cxform      Cx;
        float       AproxLocalBounds[4];
        float       AproxParentBounds[4];
        NodeData(ContextImpl::EntryData::EntryType type);
        bool  HasProjectionMatrix3D() const  { return (Flags & 0x1000) != 0; }
        bool  HasViewMatrix3D() const        { return (Flags & 0x0800) != 0; }
    };
public:
    inline NodeData* GetWritableData(unsigned cb)   { return (NodeData*)ContextImpl::Entry::getWritableData(cb); }

    TreeNode* Clone(Context* context) const;

    void            SetMatrix(const Matrix2F& m);
    void            SetVisible(bool visible);
    void            SetCxform(const Cxform& cx)
    {
        NodeData* pdata = GetWritableData(2);
        pdata->Cx = cx;
    }
    void            SetBlendMode(BlendMode mode);
};

class TreeContainer : public TreeNode
{
public:
    class NodeData : public TreeNode::NodeData
    {
    public:
        NodeData();
        TreeNodeArray Children;
        virtual ~NodeData();
    };
public:
    bool        Add(TreeNode* node);
};

class TreeRoot : public TreeContainer
{
public:
    class NodeData : public TreeContainer::NodeData
    {
    public:
        NodeData();
        Viewport VP;
        Color    BGColor;
    };
public:
    void SetViewport(const Viewport& vp);
};

class TreeShape : public TreeNode
{
public:
    class NodeData : public ContextImpl::ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
        typedef ContextImpl::ContextData_ImplMixin<NodeData, TreeNode::NodeData> BaseClass;
    public:
        NodeData() : BaseClass(ET_Shape), MorphRatio(0)
        {
        }
        Ptr<ShapeMeshProvider> pMeshProvider;
        float                  MorphRatio;
    };
    void SetShape(ShapeMeshProvider* pshape);
};

class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
    friend class DrawableImage;
public:
    Context*            GetControlContext() const { return pControlContext; }
    virtual void        OnCapture();
    Context*     RContext;
protected:
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
    ThreadCommandQueue* pRTCommandQueue;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    void Draw(TreeNode* subtree,
              const Matrix2F& matrix, const Cxform& cform,
              BlendMode blendMode, const Rect<SInt32>* clipRect);
    void Draw(Image* source,
              const Matrix2F& matrix, const Cxform& cform,
              BlendMode blendMode, const Rect<SInt32>* clipRect,
              bool smoothing);
protected:
    template<class C>
    void addCommand(const C& cmd);
    void setViewProj3DHelper( TreeNode* subtree, TreeRoot* root );
public:
    virtual ImageSize     GetSize() const;
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    volatile unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
    Ptr<DrawableImageContext>   pContext;
    Ptr<RenderTarget>           pRT;
    Ptr<Fence>                  pFence;
};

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
    virtual unsigned GetSize() const { return sizeof(D); }
};
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
    enum { BufferSize = 512 - 16 };
};
class DICommandSet;
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand_NTS(const C& src)
    {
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
    void*               allocCommandFromPage(unsigned size, Lock* locked);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
struct DICommand_Draw : public DICommandImpl<DICommand_Draw>
{
    TreeRoot*     pRoot;
    Rect<SInt32>  ClipRect;
    bool          HasClipRect;

    DICommand_Draw(DrawableImage* image, TreeRoot* root, const Rect<SInt32>* clipRect)
        : DICommandImpl<DICommand_Draw>(image),
          pRoot(root), HasClipRect(clipRect ? true : false)
    {
        if (clipRect)
            ClipRect = *clipRect;
    }

    virtual DICommandType GetType() const { return DICommandType_Draw; }
    virtual unsigned GetCPUCaps() const { return 0; }
};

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

// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp:760
void DrawableImage::Draw(Image* source,
                         const Matrix2F& matrix, const Cxform& cform,
                         BlendMode blendMode, const Rect<SInt32>* clipRect,
                         bool smoothing)
{
    if (!pContext || !pContext->RContext)
        return;

    Ptr<TreeRoot> root = *pContext->RContext->CreateEntry<TreeRoot>();
    if (!root)
        return;
    Ptr<TreeShape> childSubtree = *pContext->RContext->CreateEntry<TreeShape>();
    root->Add(childSubtree);

    FillStyleType fill;
    fill.Color  = 0;
    fill.pFill  = *new ComplexFill;
    fill.pFill->pImage = source;
    (void)smoothing;

    Ptr<ShapeDataFloatMP> rectData = *new ShapeDataFloatMP();
    rectData->AddFillStyle(fill);
    rectData->StartLayer();
    rectData->StartPath(1, 0, 0);
    rectData->RectanglePath(0, 0, (float)source->GetSize().Width, (float)source->GetSize().Height);
    rectData->CountLayers();
    childSubtree->SetShape(rectData);

    Rect<SInt32> clip = clipRect ? *clipRect : Rect<SInt32>(GetSize());
    Viewport vp(GetSize(), clip);

    root->SetViewport(vp);
    root->SetMatrix(matrix);
    childSubtree->SetMatrix(DAT_1436d4300);
    childSubtree->SetCxform(cform);
    childSubtree->SetBlendMode(blendMode);

    root->AddRef();

    if (pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    pContext->OnCapture();

    addCommand(DICommand_Draw(this, root, clipRect));
}

}} // namespace Scaleform::Render
}   // namespace f4m_1422d8a90

// @f4 0x1422d8ee0
namespace f4m_1422d8ee0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::Draw
// src: PC_PDB_2019 0x1422d8ee0

namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned char       UInt8;
typedef unsigned char       UByte;
typedef unsigned short      UInt16;
typedef unsigned int        UInt32;
typedef unsigned __int64    UInt64;
typedef long                LONG;
typedef long                SInt32;
typedef __int64             LONG64;
typedef void*               ThreadId;
}

inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { (void)n; return ptr; }
inline void    operator delete     (void *ptr, void *ptr2)           { (void)ptr; (void)ptr2; }

namespace Scaleform {

struct AtomicOpsRawBase
{
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    volatile T  Value;
    explicit inline AtomicValueBase(T val)    { Ops::Store_Release(&Value, val); }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    explicit inline AtomicPtr(T* val) : AtomicValueBase<T*>(val)   { }
};
class Lock
{
};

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

class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
    inline RefCountNTSImplCore() : RefCount(1) { }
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
    void    AddRef();
    void    Release();
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base { };
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat> { };

template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0) { }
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
    inline Ptr(C &robj) : pObject(&robj) { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C& operator * ()  const         { return *pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};

template<int Stat>
class NewOverrideBase { };

class Waitable { };
class AcquireInterface { };
class MutexImpl;
class WaitConditionImpl;
class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl*  pImpl;
public:
    Mutex(bool recursive = 1, bool multiWait = 0);
};
class WaitCondition
{
    WaitConditionImpl* pImpl;
public:
    WaitCondition() { }
};
class Event : public Waitable, public AcquireInterface
{
    Event*      pImpl;
public:
    Event(bool initiallySet = 0, bool multiWait = 0, bool manualReset = 0);
};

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

template <class T>
inline T*  Construct(void *p)
{
    return ::new(p) T;
}
template <class T>
inline T*  Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}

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
public:
    List() { Root.pNext = (B*)&Root; Root.pPrev = (B*)&Root; }
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};

struct AllocInfo;
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    virtual void R0(); virtual void R1(); virtual void R2(); virtual void R3();
    virtual void R4(); virtual void R5(); virtual void R6(); virtual void R7();
    virtual void R8(); virtual void R9();
    virtual void* Alloc(UPInt size, const AllocInfo* pinfo);
};
}

namespace Scaleform { namespace Render {

class Color
{
public:
    union
    {
        UInt32  Raw;
    };
    inline Color() { Raw = 0; }
};

struct __declspec(align(16)) Cxform
{
    float M[2][4];
};

enum ImageFormat
{
    Image_None          = 0,
};

template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size()                      { }
    inline Size(const Size<T> &sz)     ;
    inline Size(T w, T h)              { SetSize(w, h); }
    inline void SetSize(T w, T h)      { Width = w; Height = h; }
    template<class S>
    inline operator Size<S>() const    { return Size<S>((S)Width, (S)Height); }
};
typedef Size<UInt32> ImageSize;

template <class T>
class Point
{
public:
    T   x, y;
};

template <class T>
class RectData
{
public:
    T   x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect()                                          { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T>& r)                          { SetRect(r); }
    inline Rect(const Size<T>& sz)                         { SetRect(sz); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T left, T top, T right, T bottom)
    { x1 = left; y1 = top; x2 = right; y2 = bottom; }
    inline void SetRect(const Size<T>& sz)                 { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    inline const Rect<T>& operator = (const Rect<T>& r)
    { SetRect(r); return *this; }
    template<class S>
    inline operator Rect<S>() const                          { return Rect<S>((S)x1, (S)y1, (S)x2, (S)y2); }
};

template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    static Matrix2x4    Identity;
};
typedef Matrix2x4<float> Matrix2F;
extern const Matrix2F DAT_1436d4300;
template <typename T>
class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    T   M[Rows][4];
};
template <typename T>
class Matrix3x4 : public Matrix3x4Data<T>
{
};
typedef Matrix3x4<float> Matrix3F;

enum BlendMode
{
    Blend_None,
    Blend_Normal
};

class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;

    enum
    {
        View_IsRenderTexture    = 1,
    };

    Viewport()
    {
        BufferWidth = 0; BufferHeight = 0;
        Left = Top = 0; Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0; Flags = 0;
    }
    Viewport(Size<int> bufferSize, Rect<int> view, unsigned flags = 0)
    {
        BufferWidth = bufferSize.Width;
        BufferHeight = bufferSize.Height;
        Left = view.x1;
        Top = view.y1;
        Width = view.x2-view.x1;
        Height = view.y2-view.y1;
        Flags = flags;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
    }
};

struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
};
class Palette
{
public:
    void Release();
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
public:
    ImageData()
        : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) { }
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
public:
    Image(Texture* ptexture = 0, ImageUpdateSync* psync = 0)
        : pTexture(ptexture), pUpdateSync(psync), pInverseMatrix(0)
    {
        if (ptexture)
            ptexture->AddRef();
    }
    virtual ImageFormat     GetFormat() const = 0;
    virtual unsigned        GetUse() const = 0;
    virtual ImageSize       GetSize() const = 0;
};

class TreeCacheNode;
class RenderTarget;
class Fence;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;

class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
public:
    virtual void Execute() = 0;
};
class ThreadCommandQueue;
class DICommandQueue;

namespace ContextImpl {

class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RenderNotify;
struct EntryListAccessor;
struct EntryPage;
class Entry;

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
public:
    void AddRef() { RefCount++; }
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper();
    EntryData* getWritableData(unsigned changeBits);
};
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;

class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
    virtual ~EntryData();
    UInt16      Type;
    UInt16      Flags;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
    virtual void OnCapture() { }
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
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;

    template<class T>
    T*      CreateEntry()
    {
        EntryData* pdata = (EntryData*)pHeap->Alloc(sizeof(typename T::NodeData), 0);
        if (pdata)
            new (pdata) typename T::NodeData();
        return (T*)createEntryHelper(pdata);
    }

    void    SetDIChangesRequired() { DIChangesRequired = true; }

    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*     pRenderer;
    bool              MultiThreadedUse;
    bool              NextCaptureCalledInFrame;
    volatile bool     CaptureCalled;
    volatile bool     DIChangesRequired;
    Event* volatile   pShutdownEvent;
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
    ContextNode       RenderNode;
    List<void>        RTHandleList;
    Snapshot*         pSnapshots[SS_Total_States];
    UInt64            SnapshotFrameIds[SS_Total_States];
    UInt64            FinalizedFrameId;
private:
    Entry*      createEntryHelper(EntryData* pdata);
};

template <class C, class B>
class ContextData_ImplMixin : public B
{
public:
    ContextData_ImplMixin() { }
};

} // namespace Scaleform::Render::ContextImpl

class TreeNode;
class TreeContainer;

class TreeNodeArray
{
public:
    struct ArrayData
    {
        int RefCount;
        UPInt Size;
        TreeNode* pNodes[2];
    };
    union {
        TreeNode* pNodes[2];
        UPInt pData[2];
    };
    TreeNodeArray() { pNodes[0] = pNodes[1] = 0; }
    bool hasArrayData() const { return (pData[0] & 1) != 0; }
    ArrayData* getArrayData() const { return (ArrayData*)(pData[0] & ~(UPInt)1); }
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode* const* nodes;
        if (hasArrayData())
        {
            ArrayData* data = getArrayData();
            nodes = data->pNodes;
        }
        else
        {
            nodes = pNodes;
        }
        return nodes[index];
    }
};

class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        Matrix3F    M34;
        char        States[0x10];
        Cxform      Cx;
        float       AproxLocalBounds[4];
        float       AproxParentBounds[4];
        NodeData(ContextImpl::EntryData::EntryType type);
        bool  HasProjectionMatrix3D() const  { return (Flags & 0x1000) != 0; }
        bool  HasViewMatrix3D() const        { return (Flags & 0x0800) != 0; }
    };
public:
    inline NodeData* GetWritableData(unsigned cb)   { return (NodeData*)ContextImpl::Entry::getWritableData(cb); }

    TreeNode* Clone(Context* context) const;

    void            SetMatrix(const Matrix2F& m);
    void            SetVisible(bool visible);
    void            SetCxform(const Cxform& cx)
    {
        NodeData* pdata = GetWritableData(2);
        pdata->Cx = cx;
    }
    void            SetBlendMode(BlendMode mode);
};

class TreeContainer : public TreeNode
{
public:
    class NodeData : public TreeNode::NodeData
    {
    public:
        NodeData();
        TreeNodeArray Children;
        virtual ~NodeData();
    };
public:
    bool        Add(TreeNode* node);
};

class TreeRoot : public TreeContainer
{
public:
    class NodeData : public TreeContainer::NodeData
    {
    public:
        NodeData();
        Viewport VP;
        Color    BGColor;
    };
public:
    void SetViewport(const Viewport& vp);
};

class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
    friend class DrawableImage;
public:
    Context*            GetControlContext() const { return pControlContext; }
    virtual void        OnCapture();
    Context*     RContext;
protected:
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
    ThreadCommandQueue* pRTCommandQueue;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    void Draw(TreeNode* subtree,
              const Matrix2F& matrix, const Cxform& cform,
              BlendMode blendMode, const Rect<SInt32>* clipRect);
protected:
    template<class C>
    void addCommand(const C& cmd);
    void setViewProj3DHelper( TreeNode* subtree, TreeRoot* root );
public:
    virtual ImageSize     GetSize() const;
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    volatile unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
    Ptr<DrawableImageContext>   pContext;
    Ptr<RenderTarget>           pRT;
    Ptr<Fence>                  pFence;
};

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
    virtual unsigned GetSize() const { return sizeof(D); }
};
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
    enum { BufferSize = 512 - 16 };
};
class DICommandSet;
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand_NTS(const C& src)
    {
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
    void*               allocCommandFromPage(unsigned size, Lock* locked);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
struct DICommand_Draw : public DICommandImpl<DICommand_Draw>
{
    TreeRoot*     pRoot;
    Rect<SInt32>  ClipRect;
    bool          HasClipRect;

    DICommand_Draw(DrawableImage* image, TreeRoot* root, const Rect<SInt32>* clipRect)
        : DICommandImpl<DICommand_Draw>(image),
          pRoot(root), HasClipRect(clipRect ? true : false)
    {
        if (clipRect)
            ClipRect = *clipRect;
    }

    virtual DICommandType GetType() const { return DICommandType_Draw; }
    virtual unsigned GetCPUCaps() const { return 0; }
};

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

void DrawableImage::Draw(TreeNode* subtree,
                         const Matrix2F& matrix, const Cxform& cform,
                         BlendMode blendMode, const Rect<SInt32>* clipRect)
{
    if (!pContext || !pContext->RContext)
        return;

    Ptr<TreeRoot> root = *pContext->RContext->CreateEntry<TreeRoot>();
    if (!root)
        return;
    Ptr<TreeNode> childSubtree = *subtree->Clone(pContext->RContext);
    root->Add(childSubtree);

    Rect<SInt32> clip = clipRect ? *clipRect : Rect<SInt32>(GetSize());
    Viewport vp(GetSize(), clip, Viewport::View_IsRenderTexture);

    root->SetViewport(vp);
    root->SetMatrix(matrix);

    setViewProj3DHelper(subtree, root);

    childSubtree->SetMatrix(DAT_1436d4300);
    childSubtree->SetVisible(true);
    childSubtree->SetCxform(cform);
    childSubtree->SetBlendMode(blendMode);

    root->AddRef();

    if (pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    pContext->OnCapture();

    addCommand(DICommand_Draw(this, root, clipRect));
}

}} // namespace Scaleform::Render
}   // namespace f4m_1422d8ee0
