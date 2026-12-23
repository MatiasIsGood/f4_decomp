// src/f4staging/f4blk_142420000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x142420100
namespace f4m_142420100 {
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/TGA_ImageReader.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:457).
// src: PC_PDB_2019 0x142420100
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef __int64             SInt64;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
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
    virtual void    Release() = 0;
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
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform { namespace Alg {
namespace ByteUtil {
    inline UInt16   LEToSystem(UInt16 v)    { return v; }
}
}}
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
    inline void            SetRGB (UByte r, UByte g, UByte b);
    inline void            SetRGBA(UByte r, UByte g, UByte b, UByte a);
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
    inline void            SetRed  (UByte r)       { Channels.Red   = r; }
    inline void            SetGreen(UByte g)       { Channels.Green = g; }
    inline void            SetBlue (UByte b)       { Channels.Blue  = b; }
};
inline void        Color::SetRGB(UByte r, UByte g, UByte b)
{
    SetRed(r);
    SetGreen(g);
    SetBlue(b);
}
inline void        Color::SetRGBA(UByte r, UByte g, UByte b, UByte a)
{
    SetRGB(r, g, b);
    SetAlpha(a);
}
}}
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
};
class RefCountVImpl : public RefCountImplCore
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
    __forceinline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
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
class File : public RefCountBase<File, Stat_Default_Mem>, public FileConstants
{
public:
    virtual const char* GetFilePath()                                                        = 0;
    virtual bool        IsValid()                                                           = 0;
    virtual bool        IsWritable()                                                        = 0;
    virtual int         Tell ()                                                             = 0;
    virtual SInt64      LTell ()                                                            = 0;
    virtual int         GetLength ()                                                        = 0;
    virtual SInt64      LGetLength ()                                                       = 0;
    virtual int         GetErrorCode()                                                      = 0;
    virtual int         Write(const UByte *pbufer, int numBytes)                           = 0;
    virtual int         Read(UByte *pbufer, int numBytes)                                  = 0;
    virtual int         SkipBytes(int numBytes)                                            = 0;
private:
    UInt16  PRead16()           { UInt16 v = 0; Read((UByte*)&v, 2); return v; }
    UInt8   PRead8()            { UInt8  v = 0; Read((UByte*)&v, 1); return v; }
public:
    inline UByte   ReadUByte()                 { return (UByte)Alg::ByteUtil::LEToSystem(PRead8());    }
    inline UInt16  ReadUInt16()                { return (UInt16)Alg::ByteUtil::LEToSystem(PRead16());  }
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
class Palette
{
    mutable AtomicInt<int> RefCount;
protected:
    UInt16          ColorCount;
    Color           Colors[1];
public:
    Color&          operator[] (unsigned i)       { ((void)0); return Colors[i]; }
    void Release()  { if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0) Scaleform::Memory::Free((this)); }
    static Palette* __stdcall Create(unsigned colorCount, bool hasAlpha, MemoryHeap* pheap = 0);
};
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class ImageSource : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class ImageFileHandler
{
};
}}
namespace Scaleform { namespace Render { namespace TGA {
enum TGAColorMapType
{
    TGAColorMap_NotIncluded  = 0,
    TGAColorMap_Included     = 1,
};
enum TGAImageType
{
    TGAImage_NoData             = 0,
    TGAImage_ColorMapped        = 1,
    TGAImage_TrueColor          = 2,
    TGAImage_BlackAndWhite      = 3,
    TGAImage_RLE_ColorMapped    = 9,
    TGAImage_RLE_TrueColor      = 10,
    TGAImage_RLE_BlackAndWhite  = 11,
};
}}}
namespace Scaleform { namespace Render {
class FileImageSource : public ImageSource
{
protected:
    ImageFormat     Format;
    ImageSize       Size;
    Ptr<File>       pFile;
    SInt64          FilePos;
    UInt64          FileLen;
};
}}
namespace Scaleform { namespace Render { namespace TGA {
class TGAFileImageSource : public FileImageSource
{
    ImageFormat     SourceFormat;
    UByte           ImageDesc;
    Ptr<Palette>    pColorMap;
public:
    bool         ReadHeader(MemoryHeap *pheap);
};
bool TGAFileImageSource::ReadHeader(MemoryHeap *pheap)
{
    UByte           idLen        = pFile->ReadUByte();
    TGAColorMapType colorMapType = (TGAColorMapType) pFile->ReadUByte();
    TGAImageType    imageType    = (TGAImageType)pFile->ReadUByte();
    unsigned colorMapStartIndex,
             colorMapSize,
             colorMapEntrySize;
    colorMapStartIndex = pFile->ReadUInt16();
    colorMapSize       = pFile->ReadUInt16();
    colorMapEntrySize  = pFile->ReadUByte();
    if (colorMapEntrySize > 0 &&
        colorMapEntrySize != 24 && colorMapEntrySize != 32)
    {
        return false;
    }
    pFile->ReadUInt16();
    pFile->ReadUInt16();
    UInt16 width       = pFile->ReadUInt16();
    UInt16 height      = pFile->ReadUInt16();
    UByte  bitsPerPixel= pFile->ReadUByte();
    Size.SetSize(width, height);
    if (!((colorMapType == TGAColorMap_NotIncluded && imageType == TGAImage_TrueColor) ||
          (colorMapType == TGAColorMap_Included && imageType == TGAImage_ColorMapped)))
    {
        return false;
    }
    ImageDesc = pFile->ReadUByte();
    if (idLen > 0)
        pFile->SkipBytes(idLen);
    switch(bitsPerPixel)
    {
    case 8:  SourceFormat = Image_P8;       break;
    case 24: SourceFormat = Image_B8G8R8;   break;
    case 32: SourceFormat = Image_B8G8R8A8; break;
    default:
        ((void)0);
        return false;
    }
    if (Format == Image_None)
    {
        if (SourceFormat == Image_P8)
        {
            if (colorMapEntrySize < 32)
                Format = Image_B8G8R8;
            else
                Format = Image_B8G8R8A8;
        }
        else
        {
            Format = SourceFormat;
        }
    }
    if (colorMapType == TGAColorMap_Included)
    {
        bool colorMapHasAlpha = (colorMapEntrySize == 32);
        pColorMap = *Palette::Create(colorMapSize, colorMapHasAlpha, pheap);
        if (!pColorMap)
        {
            return false;
        }
        for (unsigned i = 0; i < colorMapSize; ++i)
        {
            Color& c = (*pColorMap)[i];
            UByte  b = pFile->ReadUByte(),
                   g = pFile->ReadUByte(),
                   r = pFile->ReadUByte();
            c.SetRGBA(r,g,b, 0xFF);
            if (colorMapHasAlpha)
                c.SetAlpha(pFile->ReadUByte());
        }
    }
    FilePos = pFile->LTell();
    return true;
}
}}}
}   // namespace f4m_142420100

// @f4 0x142420410
namespace f4m_142420410 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual __int64 s10(int, int);
};

extern unsigned char DAT_142f1a810[];
extern unsigned char DAT_146577eb0[];
unsigned char FUN_142420100(__int64, __int64);
void FUN_1424230c0(__int64, __int64, int, int);

__int64 FUN_142420410(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned char v1012;
    __int64 v1021;
    unsigned int v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1029;
    __int64 v1038;
    unsigned int v1039;
    unsigned int v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1056;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    unsigned char v1065;
    __int64 v1074;
    __int64 v1075;
    __int64 v1089;
    unsigned int v1093;
    v1004 = (__int64)((__int64)(a2));
    v1005 = (__int64)((__int64)(a1));
    if ((__int64)(a1) != (__int64)0) {
        v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
        v1007 = (__int64)((__int64)(a1));
        v1012 = (unsigned char)((unsigned char (*)(__int64))(*(__int64*)((char*)(v1006) + 16)))((__int64)(v1007));
        if (v1012 != (unsigned char)0) {
            v1021 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
            v1022 = (unsigned int)((unsigned int)0);
            v1023 = (__int64)(*(__int64*)((char*)(v1021)));
            v1024 = (unsigned int)(v1022 + (unsigned int)72);
            v1029 = (__int64)((vc0*)(v1021))->s10((int)((int)(v1024)), (int)((int)(v1022)));
            v1038 = (__int64)(v1029);
            if (v1029 != (__int64)0) {
                v1039 = (unsigned int)(*(int*)((char*)(v1004) + 32));
                v1040 = (unsigned int)((unsigned int)0);
                v1041 = (__int64)(v1005);
                v1042 = (__int64)(v1029);
                FUN_1424230c0((__int64)(v1042), (__int64)(v1041), (int)((int)(v1039)), (int)((int)(v1040)));
                *(int*)((char*)(v1038) + 56) = (int)((int)0);
                *(unsigned char*)((char*)(v1038) + 60) = (unsigned char)((unsigned char)0);
                v1056 = (__int64)((__int64)DAT_142f1a810);
                v1057 = (__int64)(v1038);
                *(__int64*)((char*)(v1038)) = (__int64)(v1056);
                (&(*(__int64*)((char*)(v1038) + 64)))[0] = (__int64)((__int64)0);
                v1058 = (__int64)(*(__int64*)((char*)(v1004) + 8));
                v1059 = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
                v1060 = (__int64)((v1058 != (__int64)0) ? v1058 : v1059);
                v1065 = (unsigned char)FUN_142420100((__int64)(v1057), (__int64)(v1060));
                if (v1065 != (unsigned char)0) goto L1424204b3;
                v1074 = (__int64)(*(__int64*)((char*)(v1038)));
                v1075 = (__int64)(v1038);
                ((void (*)(__int64))(*(__int64*)((char*)(v1074) + 16)))((__int64)(v1075));
            }
            v1038 = (unsigned int)((unsigned int)0);
            L1424204b3:;
            v1089 = (__int64)(v1038);
            return (__int64)(v1089);
        }
    }
    v1093 = (unsigned int)((unsigned int)0);
    return (__int64)((int)(v1093));
}
}   // namespace f4m_142420410

// @f4 0x1424204e0
namespace f4m_1424204e0 {
// FUN_1424204e0: initialises the object through the shared initialiser, handing it the
// member at +8 and the kind 4.

struct SharedInitTarget
{
    SharedInitTarget* FUN_1424204e0(void* a_arg1, void* a_arg2, void* a_arg3);
    void FUN_142422fe0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_member, unsigned char a_kind);

    void* unk00;
    void* member;
};

SharedInitTarget* SharedInitTarget::FUN_1424204e0(void* a_arg1, void* a_arg2, void* a_arg3)
{
    FUN_142422fe0(a_arg1, a_arg2, a_arg3, &member, 4);
    return this;
}
}   // namespace f4m_1424204e0

// @f4 0x142420550
namespace f4m_142420550 {
extern uint8_t DAT_142f1a8f0;

struct PackedQword_142420550 {
    uint8_t storage[8];  
    PackedQword_142420550& operator=(uint64_t value) {
        *reinterpret_cast<uint64_t*>(storage) = value;
        return *this;
    }
};

struct State_142420550 {
    void* vtable;                       
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint8_t flag38;                     
    uint8_t unk39;                      
    uint8_t unk3a;                      
    uint8_t unk3b;                      
    PackedQword_142420550 field3c;      
    PackedQword_142420550 field44;      
    PackedQword_142420550 field4c;      
    PackedQword_142420550 field54;      
    PackedQword_142420550 field5c;      
    uint8_t field64;                    
    uint8_t field65;                    
    uint8_t field66;                    
    uint8_t field67;                    
    uint8_t field68;                    
    uint8_t unk69;                      
    uint8_t unk6a;                      
    uint8_t unk6b;                      
    uint8_t field6c;                    
};

void FUN_1424230c0(State_142420550* object, void* arg1, void* arg2, uint32_t arg3);

State_142420550* FUN_142420550(State_142420550* object, void* arg1, void* arg2)
{
    FUN_1424230c0(object, arg1, arg2, 0);
    object->flag38 = 0;
    object->vtable = &DAT_142f1a8f0;
    object->field4c = 1;
    object->field3c = 0;
    object->field44 = 0;
    object->field5c = 0;
    object->field54 = 0;
    uint8_t value = object->field68;
    object->field64 = 0;
    object->field67 = value;
    object->field66 = value;
    object->field65 = value;
    (&object->field6c)[0] = 0;
    return object;
}
}   // namespace f4m_142420550

// @f4 0x142420650
namespace f4m_142420650 {
void FUN_140003110(void *object);

extern void *DAT_142f1a740;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_142420650(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142f1a740;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142420650

// @f4 0x142420680
namespace f4m_142420680 {
extern "C" void FUN_142423400(void* self);
extern "C" void* DAT_146577eb0;
extern "C" void* DAT_142f1a8f0;

struct Cls_1423281a0 {
    void* vtable;
};

extern "C" Cls_1423281a0* FUN_142420680(Cls_1423281a0* self, uint32_t flags)
{
    self->vtable = &DAT_142f1a8f0;
    FUN_142423400(self);
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vt = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vt[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace f4m_142420680

// @f4 0x1424206d0
namespace f4m_1424206d0 {
extern void* DAT_142f1a740[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_1424206d0(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f1a740;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1424206d0

// @f4 0x142420750
namespace f4m_142420750 {
struct BitWidths_142420750 {
    uint32_t unk00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint8_t unk14;
    uint8_t width15;
    uint8_t width16;
    uint8_t width17;
    uint8_t width18;
};

static inline uint32_t bit_width_142420750(uint32_t value)
{
    uint32_t shift = 0;
    if (value != 0)
    {
        if ((value & 0xffffff) == 0)
        {
            value >>= 24;
            shift = 24;
        }
        else if ((value & 0xffff) == 0)
        {
            value >>= 16;
            shift = 16;
        }
        else if ((value & 0xff) == 0)
        {
            value >>= 8;
            shift = 8;
        }
        while ((value & 1) == 0)
        {
            value >>= 1;
            ++shift;
        }
    }
    return shift;
}

void FUN_142420750(BitWidths_142420750* self)
{
    self->width15 = (uint8_t)bit_width_142420750(self->field04);
    self->width16 = (uint8_t)bit_width_142420750(self->field08);
    self->width17 = (uint8_t)bit_width_142420750(self->field0c);
    self->width18 = (uint8_t)bit_width_142420750(self->field10);
}
}   // namespace f4m_142420750

// @f4 0x142420ae0
namespace f4m_142420ae0 {
// Returns the fixed value 0x3; what the value means is not known yet.
int FUN_142420ae0()
{
    return 0x3;
}
}   // namespace f4m_142420ae0

// @f4 0x142420af0
namespace f4m_142420af0 {
struct Record_142420af0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
};
int FUN_142420af0(const Record_142420af0* record)
{
    return record->unk4c;
}
}   // namespace f4m_142420af0

// @f4 0x142420b00
namespace f4m_142420b00 {
namespace Scaleform { namespace Render { namespace DDS {

struct ImageInfo {
    unsigned width;
    unsigned height;
    unsigned pitch;
    unsigned format;
    unsigned mipCount;
    unsigned bitCount;
    unsigned maskR;
    unsigned maskG;
    unsigned maskB;
    unsigned maskA;
    bool hasAlphaMask;
};

// src: PC_PDB_2019 0x142420b00
bool Image_ParseDDSHeader(ImageInfo* pinfo, const unsigned* buf, const void** pdata)
{
    const unsigned* cur = buf;
    unsigned flags = *buf++;
    unsigned height = *buf++;
    if (flags & 2)
        pinfo->height = height;
    unsigned width = *buf++;
    if (flags & 4)
        pinfo->width = width;
    unsigned pitch = *buf++;
    unsigned hasPitch = flags & 8;
    if (hasPitch)
        pinfo->pitch = pitch;
    else if (flags & 0x80000)
        pinfo->pitch = (pitch / pinfo->height) * 4;
    cur += 5;
    unsigned mips = *cur++;
    if (flags & 0x20000)
        pinfo->mipCount = mips;
    if (flags & 0x1000) {
        cur += 11;
        unsigned pfSize = *cur++;
        if (pfSize != 32)
            return false;
        unsigned pfFlags = *cur++;
        unsigned fourCC = *cur++;
        if (pfFlags & 4) {
            if (fourCC == 0x35545844)
                pinfo->format = 0x34;
            else if (fourCC == 0x33545844)
                pinfo->format = 0x33;
            else if (fourCC == 0x31545844)
                pinfo->format = 0x32;
            else if ((fourCC - 0x32545844 & 0xFDFFFFFF) == 0)
                return false;
            else if (fourCC == 0x30315844)
                pinfo->format = 0x35;
            else
                return false;
            cur += 5;
        } else if ((pfFlags & 0x40) || (pfFlags & 2)) {
            unsigned bits = *cur++;
            pinfo->bitCount = bits;
            switch (bits) {
            case 8:
                if (!(pfFlags & 2))
                    return false;
                pinfo->format = 9;
                break;
            case 24:
                pinfo->format = 3;
                break;
            case 32:
                pinfo->format = 1;
                break;
            default:
                return false;
            }
            if (!hasPitch)
                pinfo->pitch = (bits >> 3) * pinfo->width;
            pinfo->maskR = *cur++;
            pinfo->maskG = *cur++;
            pinfo->maskB = *cur++;
            unsigned a = *cur++;
            if (pfFlags & 1) {
                pinfo->maskA = a;
                pinfo->hasAlphaMask = true;
            }
        }
        if (pinfo->format == 0)
            return false;
    } else {
        cur += 19;
    }
    if (pdata)
        *pdata = cur + 5;
    return true;
}

}}}
}   // namespace f4m_142420b00

// @f4 0x142420d20
namespace f4m_142420d20 {
struct Shifts_142420d20 {
    uint8_t unk00[0x14];
    uint8_t hasAlpha;
    uint8_t s15;
    uint8_t s16;
    uint8_t s17;
    uint8_t s18;
};

bool FUN_142420d20(uint8_t* buf, size_t size, uint32_t mode, const Shifts_142420d20* sh) {
    if (mode == 3) {
        for (uint32_t i = 0; (size_t)i < size; i += 3) {
            uint32_t v = ((uint32_t)buf[i + 2] << 16) | ((uint32_t)buf[i + 1] << 8) | buf[i];
            buf[i + 2] = (uint8_t)(v >> sh->s17);
            buf[i + 1] = (uint8_t)(v >> sh->s16);
            buf[i] = (uint8_t)(v >> sh->s15);
        }
    } else if (mode == 1) {
        for (uint32_t i = 0; (size_t)i < size; i += 4) {
            uint32_t v = ((uint32_t)buf[i + 3] << 24) | ((uint32_t)buf[i + 2] << 16) | ((uint32_t)buf[i + 1] << 8) | buf[i];
            buf[i + 2] = (uint8_t)(v >> sh->s17);
            buf[i + 1] = (uint8_t)(v >> sh->s16);
            buf[i] = (uint8_t)(v >> sh->s15);
            if (sh->hasAlpha) {
                buf[i + 3] = (uint8_t)(v >> sh->s18);
            } else {
                buf[i + 3] = 0xFF;
            }
        }
    }
    return true;
}
}   // namespace f4m_142420d20

// @f4 0x142420f90
namespace f4m_142420f90 {
namespace Scaleform
{

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(size_t size, const void* info); // +0x50
};

class File
{
public:
    virtual void v0();
    virtual void v1();
    virtual bool IsValid(); // +0x10
};

namespace Render
{

enum ImageFormat
{
    Image_None = 0
};

class TextureManager;
class ImageUpdateSync;

struct ImageCreateArgs
{
    unsigned int Use;
    MemoryHeap* pHeap;
    TextureManager* pManager;
    ImageUpdateSync* pUpdateSync;
    ImageFormat Format;
};

class ImageSource
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Release(); // +0x10
};

namespace DDS
{

class DDSFileImageSource : public ImageSource
{
public:
    bool ReadHeader();
};

class FileReader
{
public:
    virtual ImageSource* ReadImageSource(File* file, ImageCreateArgs const& args) const;
};

} // namespace DDS
} // namespace Render
} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

Scaleform::Render::DDS::DDSFileImageSource* FUN_142420550(
    void* mem,
    Scaleform::File* file,
    Scaleform::Render::ImageFormat format);

// src: PC_PDB_2019 0x142420f90
Scaleform::Render::ImageSource* Scaleform::Render::DDS::FileReader::ReadImageSource(
    Scaleform::File* file,
    Scaleform::Render::ImageCreateArgs const& args) const
{
    if (!file || !file->IsValid())
    {
        return 0;
    }

    void* mem = DAT_146577eb0->Alloc(0x70, 0);
    DDSFileImageSource* source = mem ? FUN_142420550(mem, file, args.Format) : 0;
    if (source && !source->ReadHeader())
    {
        source->Release();
        return 0;
    }
    return source;
}
}   // namespace f4m_142420f90
