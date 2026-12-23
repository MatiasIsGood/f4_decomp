// src/f4staging/f4blk_142420000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x1424230c0
namespace f4m_1424230c0 {
struct Object;
struct Object2;

struct Object
{
    void* __restrict m0; // +0x0
    volatile int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    uint8_t pad14[0x8];
    int m1c; // +0x1c
    void* m20; // +0x20
    void* volatile m28; // +0x28
    void* m30; // +0x30
    __forceinline Object(const Object& rhs_) { m8 = rhs_.m8; m10 = rhs_.m10; m1c = rhs_.m1c; m20 = rhs_.m20; m30 = rhs_.m30; memcpy(padc, (&rhs_.padc)[0], sizeof(padc)); memcpy(pad14, rhs_.pad14, sizeof(pad14)); }
    Object() {}
};

struct Object2
{
    virtual void vf0();
    virtual void vf2() throw();
    virtual void vf3();
    virtual void vf1();
    virtual void vf4();
    virtual void* vf5();
};

extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142f1ad10[];
void FUN_14210ebf0(void*, void*, int, void*);

Object* FUN_1424230c0(Object* apArg1, Object2* apArg2, int apArg3, void* apArg4)
{
    (&apArg1->m0)[0] = DAT_142d274a0;
    (&apArg1->m8)[0] = 1;
    (&apArg1->m10)[0] = apArg3;
    (&apArg1->m1c)[0] = 0;
    apArg1->m0 = DAT_142f1ad10;
    if (0 != apArg2)
    {
        FUN_14210ebf0(apArg2, apArg2, apArg3, apArg4);
    }
    (&apArg1->m20)[0] = apArg2;
    (&apArg1->m30)[0] = apArg4;
    (&apArg1->m28)[0] = apArg2->vf5();
    return apArg1;
}
}   // namespace f4m_1424230c0

// @f4 0x142423140
namespace f4m_142423140 {
// Scaleform::Render::ImageScanlineBufferImpl's constructor: sizes the read and convert scanline buffers and
// places them in the caller's temporary buffer, or in a heap block when that is too small.
// src: symbol map (??0ImageScanlineBufferImpl@Render@Scaleform@@...)

namespace Scaleform
{
typedef unsigned char UByte;
typedef size_t UPInt;

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void* Alloc(UPInt size, const void* info);
};

namespace Render
{
enum ImageFormat
{
    Image_None = 0
};

class Palette;

typedef void (*ImageConvertFunc)(UByte* pdest, const UByte* psource, UPInt width, Palette* pal, void* arg);

ImageConvertFunc GetImageConvertFunc(ImageFormat destFormat, ImageFormat sourceFormat);

class ImageData
{
public:
    static unsigned GetFormatBitsPerPixel(ImageFormat fmt, unsigned plane);
};

class ImageScanlineBufferImpl
{
public:
    ImageScanlineBufferImpl(ImageFormat readFormat, unsigned width, ImageFormat convertSourceFormat,
        UByte* tempBuffer, UPInt tempBufferSize);

    ImageFormat ReadFormat;
    ImageFormat SourceFormat;
    unsigned Width;
    UByte* pReadBuffer;
    UByte* pConvertBuffer;
    UPInt ReadBufferSize;
    UPInt ConvertBufferSize;
    ImageConvertFunc pConvertFunc;
    bool BufferAllocated;
};
}
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform
{
namespace Render
{

ImageScanlineBufferImpl::ImageScanlineBufferImpl(ImageFormat readFormat, unsigned width,
    ImageFormat convertSourceFormat, UByte* tempBuffer, UPInt tempBufferSize)
    : ReadFormat(readFormat),
      SourceFormat(convertSourceFormat ? convertSourceFormat : readFormat),
      Width(width),
      pReadBuffer(0),
      pConvertBuffer(0),
      ReadBufferSize((ImageData::GetFormatBitsPerPixel(readFormat, 0) * width) / 8),
      ConvertBufferSize(0),
      pConvertFunc(0),
      BufferAllocated(false)
{
    if (ReadFormat != SourceFormat)
    {
        ConvertBufferSize = (ImageData::GetFormatBitsPerPixel(SourceFormat, 0) * width) / 8;
        pConvertFunc = GetImageConvertFunc(SourceFormat, ReadFormat);
        if (!pConvertFunc)
            return;
    }

    UPInt readSize = (ReadBufferSize + 16) & ~(UPInt)15;
    UPInt totalSize = readSize + ConvertBufferSize;
    if (totalSize <= tempBufferSize)
    {
        pReadBuffer = tempBuffer;
    }
    else
    {
        pReadBuffer = (UByte*)DAT_146577eb0->Alloc(totalSize, 0);
        BufferAllocated = true;
    }
    if (pConvertFunc)
        pConvertBuffer = pReadBuffer + readSize;
}

}
}
}   // namespace f4m_142423140

// @f4 0x142423400
namespace f4m_142423400 {
struct ScaleformReference;
extern const void* const DAT_142f1ad10[];

struct ResourceHolder
{
    const void* const* dispatch;
    void* resourceState;
    void* resourceOwner;
    void* resourceData;
    ScaleformReference* retainedResource;

    void FUN_142423400();
};

void FUN_14210ec90(ScaleformReference* resource);
void FUN_14210ead0(ResourceHolder* holder);

void ResourceHolder::FUN_142423400()
{
    dispatch = DAT_142f1ad10;
    if (retainedResource)
        FUN_14210ec90(retainedResource);
    return FUN_14210ead0(this);
}
}   // namespace f4m_142423400

// @f4 0x142423430
namespace f4m_142423430 {
class DispatchInterface142423430_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

void FUN_142423430(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x38);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = DAT_146577eb0;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    reinterpret_cast<DispatchInterface142423430_17*>(value2)->Invoke(value3);
    return;
}
}   // namespace f4m_142423430

// @f4 0x142423450
namespace f4m_142423450 {
// src: REASONED adds the offset to the stored base address.
uintptr_t AddReferencedOffset(const uintptr_t* base, uintptr_t offset) {
    return *base + offset;
}
}   // namespace f4m_142423450

// @f4 0x142423460
namespace f4m_142423460 {
extern "C" void* DAT_142f1ad10;
extern "C" void FUN_14210ec90(void* self);
extern "C" void FUN_14210ead0(void* self);
extern "C" void* DAT_146577eb0;

struct Cls_142423460 {
    void* vtable;
    uint8_t unk08[0x18];
    void* ptr20;
};

extern "C" Cls_142423460* FUN_142423460(Cls_142423460* self, uint32_t flags)
{
    self->vtable = &DAT_142f1ad10;
    if (self->ptr20 != nullptr) {
        FUN_14210ec90(self->ptr20);
    }
    FUN_14210ead0(self);
    if (flags & 1) {
        void* mgr = DAT_146577eb0;
        void** vtbl = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(mgr, self);
    }
    return self;
}
}   // namespace f4m_142423460

// @f4 0x1424234c0
namespace f4m_1424234c0 {
class Heap_1424234c0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};

extern Heap_1424234c0* DAT_146577eb0;

struct Block_1424234c0
{
    uint64_t pad;
    volatile long refCount;     // 0x08
};

struct Object_1424234c0
{
    char pad[0x38];
    void* buffer;               // 0x38
    char pad2[0x10];
    uint64_t tagged;            // 0x50
};

void FUN_142137e00(Object_1424234c0* self) throw();

Object_1424234c0* FUN_1424234c0(Object_1424234c0* self, uint32_t flags)
{
    Block_1424234c0* block = (Block_1424234c0*)(self->tagged & ~(uint64_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0) {
        DAT_146577eb0->Free(block);
    }
    DAT_146577eb0->Free(self->buffer);
    FUN_142137e00(self);
    if (flags & 1) {
        DAT_146577eb0->Free(self);
    }
    return self;
}
}   // namespace f4m_1424234c0

// @f4 0x142423530
namespace f4m_142423530 {
namespace Scaleform { namespace Render {

class Palette;
typedef void (*CopyScanlineFunc)(uint8_t* pd, const uint8_t* ps, size_t size, Palette* pal);
typedef void (*ReadConvertFunc)(uint8_t* pd, const uint8_t* ps, size_t size, Palette* pal, void* arg);

class ImageScanlineBufferImpl
{
public:
    void ConvertReadBuffer(uint8_t* dest, Palette* pal, CopyScanlineFunc copyScanline, void* scanlineArg);

    char pad0[0x10];
    uint8_t* pReadBuffer;
    uint8_t* pConvertBuffer;
    size_t ReadSize;
    size_t ConvertSize;
    ReadConvertFunc pReadConvert;
};

// src: PC_PDB_2019 0x142423530
void ImageScanlineBufferImpl::ConvertReadBuffer(uint8_t* dest, Palette* pal, CopyScanlineFunc copyScanline, void* scanlineArg)
{
    if (pReadConvert)
    {
        pReadConvert(pConvertBuffer, pReadBuffer, ReadSize, pal, 0);
        copyScanline(dest, pConvertBuffer, ConvertSize, 0);
    }
    else
        copyScanline(dest, pReadBuffer, ReadSize, pal);
}

}}
}   // namespace f4m_142423530

// @f4 0x1424235b0
namespace f4m_1424235b0 {
// src: Scaleform GFx 4.3.28, Src/Render/ImageFiles/Render_ImageFileUtil.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Store_Release (Kernel/SF_Atomic.h:664), Load_Acquire (Kernel/SF_Atomic.h:666), Store_Release (Kernel/SF_Atomic.h:719), Load_Acquire (Kernel/SF_Atomic.h:720), Value (Kernel/SF_Atomic.h:733).
// src: PC_PDB_2019 0x1424235b0

namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct AcquireSync {  };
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
    typedef typename O::AcquireSync O_AcquireSync;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
    inline static O_T   Load_Acquire(const volatile O_T* p)      { O_AcquireSync sync; (sync); return *p; }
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
    inline static C     Load_Acquire(const volatile C* p)               { C2T_union u; u.t = Ops::Load_Acquire((PT)p); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    volatile T  Value;
    inline operator T() const { return Value; }
    inline void  Store_Release(T val)               { Ops::Store_Release(&Value, val); }
    inline T     Load_Acquire() const               { return Ops::Load_Acquire(&Value);  }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    inline T* operator -> () const     { return this->Load_Acquire(); }
    inline T* operator = (T* val)  { this->Store_Release(val); return val; }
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
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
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
class TextureManager;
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
class TextureManagerLocks : public RefCountBase<TextureManagerLocks, StatRender_TextureManager_Mem>
{
public:
    TextureManager* pManager;
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
public:
    TextureManager* GetTextureManager() const { return pManagerLocks ? pManagerLocks->pManager : 0; }
protected:
    Ptr<TextureManagerLocks> pManagerLocks;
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
    void    initTexture_NoAddRef(Texture* ptexture);
};
}}
namespace Scaleform { namespace Render {
class MemoryBufferImage : public Render::Image
{
public:
    virtual Texture*    GetTexture(TextureManager* pmanager);
protected:
    ImageFormat     Format;
    ImageSize       Size;
    unsigned        Use;
};
}}
namespace Scaleform { namespace Render {
Texture* MemoryBufferImage::GetTexture(TextureManager* pmanager)
{
    if (pTexture && pTexture->GetTextureManager() == pmanager)
    {
        return pTexture;
    }
    pTexture = 0;
    Texture* ptexture = pmanager->CreateTexture(Format, 1, Size, Use, this);
    initTexture_NoAddRef(ptexture);
    return ptexture;
}
}}
}   // namespace f4m_1424235b0

// @f4 0x142423640
namespace f4m_142423640 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x142423640
template <>
void ArrayDataBase<unsigned char, AllocatorLH<unsigned char, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<unsigned char, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (unsigned char*)Allocator::Realloc(Data, sizeof(unsigned char) * newCapacity);
        } else {
            Data = (unsigned char*)Allocator::Alloc(pheapAddr, sizeof(unsigned char) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142423640

// @f4 0x1424236f0
namespace f4m_1424236f0 {
extern "C" void FUN_142423640(void* self, void* param_rdx, uint64_t param_r8);

struct FUN_142334dd0_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1424236f0(FUN_142334dd0_Struct* self, uint64_t newSize)
{
    if (newSize < self->unk08)
    {
        if (newSize < (self->unk10 >> 1))
        {
            FUN_142423640(self, self, newSize);
            self->unk08 = newSize;
            return;
        }
    }
    else if (newSize > self->unk10)
    {
        FUN_142423640(self, self, newSize + (newSize >> 2));
        self->unk08 = newSize;
        return;
    }
    self->unk08 = newSize;
}
}   // namespace f4m_1424236f0

// @f4 0x142423770
namespace f4m_142423770 {
extern "C" void FUN_142423640(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void FUN_142423770(void* alloc, size_t newSize);
};
void GArr::FUN_142423770(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        FUN_142423640(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        FUN_142423640(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_142423770

// @f4 0x1424237d0
namespace f4m_1424237d0 {
struct Target_1424237d0
{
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual uint64_t v15(uint64_t key, int arg);
};

struct Owner_1424237d0
{
    bool FUN_1424237d0();

    char pad[0x20];
    Target_1424237d0* target;   // 0x20
    uint64_t key;               // 0x28
};

bool Owner_1424237d0::FUN_1424237d0()
{
    if (target)
    {
        if (target->v15(key, 0) == key)
            return true;
    }
    return false;
}
}   // namespace f4m_1424237d0

// @f4 0x142423be0
namespace f4m_142423be0 {
struct ListHead_142423be0 {
	ListHead_142423be0* next;   
	ListHead_142423be0* prev;   
};

struct Node_142423be0 {
	Node_142423be0* next;       
	Node_142423be0* prev;       
	void* unk10;                
	void* unk18;                
};

struct Owner_142423be0 {
	uint8_t unk00[0x38];
	ListHead_142423be0 lists[1];   
	uint8_t unk48[0x18];
	void* unk60;                   
};

extern void* DAT_146577eb0;

void FUN_14210ec90(void*);
void FUN_1424338e0(void* owner, Node_142423be0* node);
void FUN_142435560(void* owner);

void FUN_142423be0(Owner_142423be0* owner, int index)
{
	ListHead_142423be0* head = &owner->lists[index];
	Node_142423be0* node = (Node_142423be0*)head->prev;
	if ((ListHead_142423be0*)node == head)
		return;

	bool notified = false;
	while (true) {
		Node_142423be0* nextNode = node->prev;
		if (index != 1) {
			void* unk = node->unk18;
			*(void**)((uint8_t*)unk + 0x30) = 0;
			void* old = (void*)_InterlockedExchange64((long long*)((uint8_t*)node->unk18 + 0x28), 0);
			if (old != 0)
				FUN_14210ec90(old);
			node->unk18 = 0;
		} else {
			void* ctx = owner->unk60;
			if (ctx != 0) {
				FUN_1424338e0(ctx, node);
				notified = true;
			}
		}
		void* mgr = DAT_146577eb0;
		(*(void(**)(void*, Node_142423be0*))(*(uint8_t**)mgr + 0x60))(mgr, node);
		node = nextNode;
		if (nextNode == (Node_142423be0*)head)
			break;
	}

	head->next = head;
	head->prev = head;
	if (notified)
		FUN_142435560(owner->unk60);
}
}   // namespace f4m_142423be0

// @f4 0x142423cb0
namespace f4m_142423cb0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_FontCacheHandle.cpp, FontCacheHandleManager::fontLost
// src: PC_PDB_2019 0x142423cb0
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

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

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};

template<class T, class B = T> class List
{
public:
    typedef T ValueType;

    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }

    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }

    bool IsEmpty() const { return Root.pVoidNext == (const T*)(const B*)&Root; }
    ValueType* GetFirst() { return (ValueType*)Root.pNext; }

private:
    ListNode<B> Root;
};

namespace Render {

class MemoryHeap;
class GlyphCache;
class Font;
class FontCacheHandleManager;

class FontCacheHandle : public ListNode<FontCacheHandle>
{
public:
    FontCacheHandleManager*  pManager;
    Font*                    pFont;
};

class FontCacheHandleRef
{
public:
    void*             pManager;
    FontCacheHandle*  pFontHandle;
};

class FontCacheHandleManager
{
public:
    virtual ~FontCacheHandleManager() {}

    void fontLost(FontCacheHandleRef* href);

private:
    enum FontListType
    {
        Font_LiveList,
        Font_KillList,
        Font_List_Count
    };

    Lock* getLock() { return &FontLock; }

private:
    char                    pad0[8];
    Lock                    FontLock;
    List<FontCacheHandle>   Fonts[Font_List_Count];
    MemoryHeap*             pRenderHeap;
    GlyphCache*             pCache;
};

void FontCacheHandleManager::fontLost(FontCacheHandleRef* href)
{
    Lock::Locker scopeLock(getLock());

    FontCacheHandle* handle = href->pFontHandle;
    if (!handle)
        return;

    handle->RemoveNode();
    Fonts[Font_KillList].PushBack(handle);
    handle->pFont = 0;
}

}}
}   // namespace f4m_142423cb0

// @f4 0x142423d50
namespace f4m_142423d50 {
void FUN_142423cb0(void *old, void *slot);
void FUN_14210ec90(void *old);

void FUN_142423d50(void *object) {
  __int64 old = _InterlockedExchange64(reinterpret_cast<__int64 *>(object), 0);
  if (old) {
    FUN_142423cb0(reinterpret_cast<void *>(old), object);
    FUN_14210ec90(reinterpret_cast<void *>(old));
  }
}
}   // namespace f4m_142423d50

// @f4 0x142423e50
namespace f4m_142423e50 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Data
{
    uint8_t unknown000[0x20];
    Element unknown020[1];
};

struct Object
{
    Data* unknown000;
};

int64_t FUN_1424247e0();

void* FUN_142423e50(Object* object)
{
    int64_t index = FUN_1424247e0();
    if (index >= 0)
        return &object->unknown000->unknown020[index];
    return nullptr;
}
}   // namespace f4m_142423e50

// @f4 0x142423e80
namespace f4m_142423e80 {
struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[0x10];
};

struct Object
{
    Element* unknown000;
};

struct Source
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

int64_t FUN_142424900(Object* object, const Source* source, uint64_t mask);

Element* FUN_142423e80(Object* object, const Source* source)
{
    if (object->unknown000)
    {
        uint64_t mask = source->unknown008 & object->unknown000->unknown008;
        int64_t index = FUN_142424900(object, source, mask);
        if (index >= 0)
            return &object->unknown000[index + 1];
    }
    return nullptr;
}
}   // namespace f4m_142423e80

// @f4 0x142423ec0
namespace f4m_142423ec0 {
struct Element
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[0x10];
};

struct Object
{
    Element* unknown000;
};

struct Source
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

int64_t FUN_1424249a0(Object* object, const Source* source, uint64_t mask);

Element* FUN_142423ec0(Object* object, const Source* source)
{
    if (object->unknown000)
    {
        uint64_t mask = source->unknown008 & object->unknown000->unknown008;
        int64_t index = FUN_1424249a0(object, source, mask);
        if (index >= 0)
            return &object->unknown000[index + 1];
    }
    return nullptr;
}
}   // namespace f4m_142423ec0
