// src/f4staging/f4blk_142130000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1421393c0
namespace f4m_1421393c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Image.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Q14: volatile fields/methods copied verbatim from Scaleform GFx 4.3.28 (Kernel/SF_Atomic.h:664,719,733; Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x1421393c0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Max(const T a, const T b);
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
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
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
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
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return DAT_146577eb0; }
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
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
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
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
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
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
    inline Ptr() : pObject(0)
    { }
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
    inline Size(const Size<T> &sz)     { SetSize(sz.Width, sz.Height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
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
class FileConstants
{
};
}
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
ImageSize __stdcall  ImageSize_NextMipSize(ImageSize sz);
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
    void        SetData(const ImageSize &sz, UPInt pitch, UPInt dataSize = 0, UByte* pdata = 0)
    {
        Width   = sz.Width;
        Height  = sz.Height;
        Pitch   = pitch;
        DataSize= dataSize;
        pData   = pdata;
    }
};
enum ImageUse
{
    ImageUse_Wrap            = 0x0001,
    ImageUse_GenMipmaps      = 0x0002,
    ImageUse_Update          = 0x0010,
    ImageUse_PartialUpdate   = 0x0020,
    ImageUse_MapSimThread    = 0x0040,
    ImageUse_MapRenderThread = 0x0080,
    ImageUse_Map_Mask        = ImageUse_MapSimThread | ImageUse_MapRenderThread,
    ImageUse_ReadOnly_Mask   = (ImageUse_Update|ImageUse_PartialUpdate|ImageUse_Map_Mask),
    ImageUse_InitOnly       = 0x0100,
    ImageUse_NoDataLoss     = ImageUse_InitOnly,
    ImageUse_RenderTarget    = 0x0400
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
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
    bool    allocPlanes(ImageFormat format, unsigned mipLevelCount, bool separateMipmaps = false);
public:
    ImageData()
        : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) { }
    void    Clear();
    bool    Initialize(ImageFormat format, unsigned mipLevels,
                       bool separateMipmaps = false)
    {
        Clear();
        return allocPlanes(format, mipLevels, separateMipmaps);
    }
    void            SetPlane(unsigned plane, const ImageSize &sz, UPInt pitch,
                             UPInt dataSize = 0, UByte* pdata = 0)
    {
        pPlanes[plane].SetData(sz, pitch, dataSize, pdata);
    }
    static UPInt  __stdcall    GetFormatPitch(ImageFormat fmt, UInt32 width, unsigned plane = 0);
    static ImageSize __stdcall GetFormatPlaneSize(ImageFormat fmt, const ImageSize& sz, unsigned plane = 0);
    static UPInt  __stdcall    GetMipLevelSize(ImageFormat format, const ImageSize& sz, unsigned plane = 0);
    static UPInt  __stdcall    GetMipLevelsSize(ImageFormat format, const ImageSize& sz,
                                                 unsigned levels, unsigned plane = 0);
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
};
class RawImage : public Image
{
    ImageData Data;
public:
    static RawImage* __stdcall    Create(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size, unsigned use,
                                          MemoryHeap* pheap = 0,
                                          ImageUpdateSync* pupdateSync = 0);
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x14213a320
UPInt  ImageData::GetFormatPitch(ImageFormat fmt, UInt32 width, unsigned plane)
{
    switch(fmt & ImageFormat_Mask)
    {
    case Image_A8:
    case Image_P8:
    case Image_Y8_U2_V2:
    case Image_Y8_U2_V2_A8:
        (plane);
        return width;
    case Image_R8G8B8A8:
    case Image_B8G8R8A8:
        return width * 4;
    case Image_R8G8B8:
    case Image_B8G8R8:
        return (width * 3 + 3) & ~3;
    case Image_DXT1:
        return (8 * ((width+3) / 4));
    case Image_DXT5:
    case Image_DXT3:
    case Image_BC7:
        return (16 * ((width+3) / 4));
    case Image_PVRTC_RGB_2BPP:
    case Image_PVRTC_RGBA_2BPP:
            return width/4;
    case Image_PVRTC_RGB_4BPP:
    case Image_PVRTC_RGBA_4BPP:
    case Image_ETC1_RGB_4BPP:
    case Image_ETC2_RGB:
    case Image_ETC2_RGBA1:
    case Image_ATCIC:
            return width/2;
    case Image_ATCICA:
    case Image_ETC2_RGBA:
            return width;
    default:
        break;
    }
    return 0;
}
// @f4-second-body 0x14213a4b0
ImageSize  ImageData::GetFormatPlaneSize(ImageFormat fmt, const ImageSize& sz, unsigned plane)
{
    switch(fmt & ImageFormat_Mask)
    {
    case Image_Y8_U2_V2:
    case Image_Y8_U2_V2_A8:
        if ((plane == 1) || (plane == 2))
            return ImageSize(sz.Width / 2, sz.Height / 2);
        break;
    default:
        break;
    }
    return sz;
}
// @f4-second-body 0x14213a950
UPInt ImageData::GetMipLevelSize(ImageFormat format, const ImageSize& sz, unsigned plane)
{
    UPInt levelSize;
    unsigned fmt = unsigned(format) & ImageFormat_Mask;
    if (fmt == Image_DXT1)
        levelSize = Alg::Max<UInt32>(1u, (sz.Width+3) / 4) *
                    Alg::Max<UInt32>(1u, (sz.Height+3) / 4) * 8;
    else if ((fmt >= Image_DXT3 && fmt <= Image_BC7) ||(fmt >= Image_ATCICA && fmt <= Image_ATCICI))
        levelSize = Alg::Max<UInt32>(1u, (sz.Width+3) / 4) *
                    Alg::Max<UInt32>(1u, (sz.Height+3) / 4) * 16;
    else
        levelSize = GetFormatPitch(format, sz.Width, plane) * sz.Height;
    return levelSize;
}
// @f4-second-body 0x14213a9f0
UPInt  ImageData::GetMipLevelsSize(ImageFormat format, const ImageSize& sz,
                                   unsigned levels, unsigned plane)
{
    UPInt     levelsSize = 0;
    ImageSize size(sz);
    for(unsigned lv = levels; lv != 0; lv--)
    {
        levelsSize += ImageData::GetMipLevelSize(format, size, plane);
        size = ImageSize_NextMipSize(size);
    }
    return levelsSize;
}
RawImage* RawImage::Create(ImageFormat format, unsigned mipLevelCount,
                           const ImageSize& size, unsigned use,
                           MemoryHeap* pheap,
                           ImageUpdateSync* pupdateSync)
{
    if (!pheap)
        pheap = Memory::GetGlobalHeap();
    if (use & ImageUse_GenMipmaps)
    {
        if (mipLevelCount != 1)
        {
            return 0;
        }
    }
    RawImage* pimage = new(pheap) RawImage;
    if (!pimage)
    {
rawimage_create_memory_error:
        return 0;
    }
    if (!pimage->Data.Initialize(format, mipLevelCount))
    {
        pimage->Release();
        goto rawimage_create_memory_error;
    }
    pimage->Data.Use     = (UInt16) use;
    pimage->pUpdateSync  = pupdateSync;
    for (unsigned plane = 0; plane < pimage->Data.RawPlaneCount; plane++)
    {
        ImageSize planeSize= ImageData::GetFormatPlaneSize(format, size, plane);
        UPInt     pitch    = ImageData::GetFormatPitch(format, planeSize.Width, plane);
        UPInt     dataSize = ImageData::GetMipLevelsSize(format, planeSize,
                                                         mipLevelCount, plane);
        UByte*    pdata = (UByte*)Scaleform::Memory::AllocInHeap((pheap),(dataSize));
        if (!pdata)
        {
            pimage->Release();
            goto rawimage_create_memory_error;
        }
        pimage->Data.SetPlane(plane, planeSize, pitch, dataSize, pdata);
    }
    return pimage;
}
}}
}   // namespace f4m_1421393c0

// @f4 0x1421395e0
namespace f4m_1421395e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Image.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421395e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
class Color
{
};
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct FullSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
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
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    inline T     ExchangeAdd_NoSync(T val)          { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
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
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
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
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    FUN_14210ec90() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return DAT_146577eb0; }
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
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
class RefCountImpl : public RefCountImplCore
{
public:
     void    FUN_14210ec90();
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      FUN_14210ec90();
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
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
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->FUN_14210ec90();
    }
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
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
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
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
}}
namespace Scaleform {
class FileConstants
{
};
}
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
typedef Rect<UInt32> ImageRect;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
};
enum ImageUse
{
    ImageUse_Wrap            = 0x0001,
    ImageUse_GenMipmaps      = 0x0002,
    ImageUse_Update          = 0x0010,
    ImageUse_PartialUpdate   = 0x0020,
    ImageUse_MapSimThread    = 0x0040,
    ImageUse_MapRenderThread = 0x0080,
    ImageUse_Map_Mask        = ImageUse_MapSimThread | ImageUse_MapRenderThread,
    ImageUse_ReadOnly_Mask   = (ImageUse_Update|ImageUse_PartialUpdate|ImageUse_Map_Mask),
    ImageUse_InitOnly       = 0x0100,
    ImageUse_NoDataLoss     = ImageUse_InitOnly,
    ImageUse_RenderTarget    = 0x0400
};
class Palette
{
    mutable AtomicInt<int> RefCount;
public:
    void FUN_14210ec90()  { if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0) Scaleform::Memory::Free((this)); }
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
    enum {
        Flag_SeparateMipmaps  = 0x01,
        Flag_AllocPlanes      = 0x02,
        Flag_LocalHeap        = 0x04,
        Flag_ImageMapped      = 0x10
    };
private:
    ImagePlane  Plane0;
    void    freePlanes();
public:
    ImageData()
        : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) { }
    ~ImageData()
    {
        freePlanes();
    }
    ImageData& operator=(const ImageData& rhs);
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
    virtual ImageRect       GetRect() const ;
    virtual unsigned        GetMipmapCount() const = 0;
    typedef void (__stdcall *  CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size,
                                                  Palette* psrcColorMap, void* arg);
    static void __stdcall  CopyScanlineDefault(UByte* pd, const UByte* ps,
                                                UPInt size, Palette*, void*);
    virtual bool    Decode(ImageData* pdest, CopyScanlineFunc copyScanline = CopyScanlineDefault,
                           void* arg = 0) const;
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
struct ImageCreateArgs
{
    unsigned          Use;
    MemoryHeap*       pHeap;
    TextureManager*   pManager;
    ImageUpdateSync*  pUpdateSync;
    ImageFormat       Format;
    ImageUpdateSync* GetUpdateSync() const { return pUpdateSync ? pUpdateSync : pManager; }
};
class ImageSource : public ImageBase
{
public:
    virtual Image* CreateCompatibleImage(const ImageCreateArgs& args);
};
class RawImage : public Image
{
    ImageData Data;
public:
    static RawImage* __stdcall    Create(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size, unsigned use,
                                          MemoryHeap* pheap = 0,
                                          ImageUpdateSync* pupdateSync = 0);
    bool                    GetImageData(ImageData* pdata);
};
class TextureImage : public Image
{
    ImageFormat Format;
    ImageSize   Size;
public:
    TextureImage(ImageFormat format, const ImageSize& size, unsigned use,
                 Texture* ptexture = 0, ImageUpdateSync* psync = 0);
    virtual ImageFormat     GetFormat() const       ;
    virtual ImageSize       GetSize() const         ;
    virtual unsigned        GetMipmapCount() const  ;
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x14213d880
void    ImageData::freePlanes()
{
    if (Flags & Flag_AllocPlanes)
    {
        Flags &= ~Flag_AllocPlanes;
        Scaleform::Memory::Free((pPlanes));
    }
    pPlanes = &Plane0;
}
Image* ImageSource::CreateCompatibleImage(const ImageCreateArgs& args)
{
    ImageFormat       format = (args.Format == Render::Image_None) ? GetFormat() : args.Format;
    ImageUpdateSync*  updateSync = args.GetUpdateSync();
    MemoryHeap*       heap = args.pHeap ? args.pHeap : Memory::GetGlobalHeap();
    unsigned imageUse = args.Use;
    unsigned mipmapCount = GetMipmapCount();
    if (mipmapCount > 1)
        imageUse &= (~ImageUse_GenMipmaps);
    if (args.pManager)
    {
        unsigned textureCaps = args.pManager->GetTextureUseCaps(format);
        if ((args.Use & ImageUse_Map_Mask) == (args.Use & textureCaps & ImageUse_Map_Mask))
        {
            if ((textureCaps & ImageUse_NoDataLoss))
            {
                if ( args.pManager->CanCreateTextureCurrentThread() )
                {
                    unsigned textureUse = imageUse|ImageUse_InitOnly;
                    Ptr<Texture> ptexture =
                        *args.pManager->CreateTexture(format, mipmapCount, GetSize(),
                        textureUse, this);
                    if (ptexture)
                    {
                        return new(heap)
                            TextureImage(format, GetSize(), textureUse, ptexture, updateSync);
                    }
                    return 0;
                }
                else
                {
                    imageUse |= ImageUse_InitOnly;
                }
            }
        }
    }
    RawImage* rawImage = RawImage::Create(format, mipmapCount, GetSize(), imageUse,
                                          heap, updateSync);
    if (!rawImage) return 0;
    ImageData rawData;
    rawImage->GetImageData(&rawData);
    if (!Decode(&rawData, &Image::CopyScanlineDefault))
    {
        rawImage->FUN_14210ec90();
        return 0;
    }
    return rawImage;
}
// @f4-second-body 0x14213a530
bool RawImage::GetImageData(ImageData* pdata)
{
    *pdata = Data;
    return true;
}
}}
}   // namespace f4m_1421395e0
