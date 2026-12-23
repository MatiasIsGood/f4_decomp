// src/f4staging/f4blk_142430000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x142437010
namespace f4m_142437010 {
class DispatchInterface142437010_68 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_142439a60(uint64_t);

uint8_t FUN_142437010(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value13;
    const uint32_t value15 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value15;
    const uint32_t value17 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value17;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value21;
    const uint32_t value23 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value23;
    const uint32_t value25 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value25;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value27;
    const uint64_t value29 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (value29 == 0) {
        return 1;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142437010_68*>(value29)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return 1;
    }
    FUN_142439a60(arg1 - 0x18);
    return 1;
}
}   // namespace f4m_142437010

// @f4 0x142437090
namespace f4m_142437090 {
extern "C" float __cdecl tanf(float);

namespace Scaleform { namespace Render {

template<typename T> class Matrix2x4
{
public:
    T M[2][4];

    Matrix2x4(T m00, T m01, T m02, T m03, T m10, T m11, T m12, T m13)
    {
        M[0][0] = m00; M[0][1] = m01; M[0][2] = m02; M[0][3] = m03;
        M[1][0] = m10; M[1][1] = m11; M[1][2] = m12; M[1][3] = m13;
    }

    static Matrix2x4 Shearing(T sh, T sv);
};

// src: PC_PDB_2019 0x142437090
template<typename T> Matrix2x4<T> Matrix2x4<T>::Shearing(T sh, T sv)
{
    return Matrix2x4<T>(1, tanf(sv), 0, 0, tanf(sh), 1, 0, 0);
}

template Matrix2x4<float> Matrix2x4<float>::Shearing(float, float);

}}
}   // namespace f4m_142437090

// @f4 0x1424370f0
namespace f4m_1424370f0 {
extern const unsigned DAT_1438a2e34[];

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x1424370f0
class GlyphCache {
public:
    float SnapFontSizeToRamp(float screenSize) const;

    char pad[4784];
    unsigned char FontSizeMap[256];
};

float GlyphCache::SnapFontSizeToRamp(float screenSize) const
{
    unsigned size = (unsigned)floorf(screenSize);
    size += (size + 3) >> 2;
    return (float)((size <= 255) ? DAT_1438a2e34[FontSizeMap[size]] : 255u);
}

}
}
}   // namespace f4m_1424370f0

// @f4 0x142437140
namespace f4m_142437140 {
extern uint32_t DAT_1438a2e34[];

struct Curve_142437140
{
    char pad00[0x12b0];
    uint8_t indices[256];       // 0x12b0

    float FUN_142437140(float position);
};

float Curve_142437140::FUN_142437140(float position)
{
    uint32_t index = (uint32_t)floorf(position);
    uint32_t value = 0xff;
    if (index <= 0xff)
        value = DAT_1438a2e34[indices[index]];
    return (float)value;
}
}   // namespace f4m_142437140

// @f4 0x142437200
namespace f4m_142437200 {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)



Arg1* FUN_142437200(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace f4m_142437200

// @f4 0x142437220
namespace f4m_142437220 {
// src: PC_PDB_2019 0x142437220
namespace Scaleform {
typedef unsigned __int64 UPInt;
namespace Render {

class GlyphQueue
{
public:
    void CleanUpTexture(unsigned int textureId);
    char data[0x148];
};


template <class T, int PageSh> class ArrayPagedLH_POD
{
public:
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return Pages[i >> PageSh][i & ((1 << PageSh) - 1)]; }
    void CutAt(UPInt newSize)
    {
        if (newSize < Size)
            Size = newSize;
    }
    char pad00[0x8];
    UPInt Size;          // +0x08
    UPInt NumPages;      // +0x10
    UPInt MaxPages;      // +0x18
    T** Pages;           // +0x20
};

class GlyphCache
{
public:
    struct UpdateRect
    {
        unsigned int Data[6];
        unsigned int TextureId; // +0x18
    };
    struct TextureSlot
    {
        bool Dirty;               // +0x00 (+0x98)
        char pad01[0x7b];
        unsigned int NumGlyphs;   // +0x7c (+0x114)
    };

    void TextureLost(unsigned int textureId, unsigned int reason);

    char pad0000[0x98];
    TextureSlot Textures[32];                          // +0x98
    GlyphQueue Queue;                                  // +0x1098
    char pad11e0[0x1200 - 0x11e0];
    ArrayPagedLH_POD<UpdateRect, 6> GlyphsToUpdate;    // +0x1200
};

void GlyphCache::TextureLost(unsigned int textureId, unsigned int reason)
{
    Queue.CleanUpTexture(textureId);
    UPInt j = 0;
    for (UPInt i = 0; i < GlyphsToUpdate.GetSize(); ++i)
    {
        if (GlyphsToUpdate[i].TextureId != textureId)
            GlyphsToUpdate[j++] = GlyphsToUpdate[i];
    }
    GlyphsToUpdate.CutAt(j);
    Textures[textureId].Dirty = false;
    Textures[textureId].NumGlyphs = 0;
}

} }
}   // namespace f4m_142437220

// @f4 0x142437310
namespace f4m_142437310 {
struct Object;

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned int u40;
};

void FUN_14213ddd0();
void FUN_142437220(unsigned __int64, unsigned int, unsigned int);

void FUN_142437310(Object* apThis, unsigned int auiArg1)
{
	FUN_14213ddd0();
	FUN_142437220(apThis->u38, apThis->u40, (unsigned int)auiArg1);
}
}   // namespace f4m_142437310

// @f4 0x142437340
namespace f4m_142437340 {
// Does nothing (an empty override or callback).
void FUN_142437340()
{
}
}   // namespace f4m_142437340

// @f4 0x142437350
namespace f4m_142437350 {
namespace Scaleform {
namespace Render {
class TextureManager;
class Texture {
    struct VTable {
        void (*beforeUpdate[17])();
        bool (*Update)(Texture*);
    };
    const VTable* Methods;

public:
    bool Update() { return Methods->Update(this); }
};

class Image {
    struct VTable {
        void (*beforeUnmap[18])();
        bool (*Unmap)(Image*);
        void (*beforeGetTexture[2])();
        Texture* (*GetTexture)(Image*, TextureManager*);
    };
    const VTable* Methods;

public:
    bool Unmap() { return Methods->Unmap(this); }
    Texture* GetTexture(TextureManager* manager) { return Methods->GetTexture(this, manager); }
};

struct GlyphTextureMapper {
    enum UpdateMethod { MapTexture, PartialUpdate, WholeImage };

    bool Valid;
    UpdateMethod Method;
    TextureManager* pTextureManager;
    unsigned char mappingState[0x50];
    Image* pRawImage;
    Image* pTextureImage;
    void* pFill;
    bool Mapped;

    void Unmap()
    {
        switch (Method) {
        case MapTexture:
            if (!Mapped)
                return;
            pTextureImage->Unmap();
            break;
        case WholeImage:
            if (!Mapped)
                return;
            pRawImage->Unmap();
            pRawImage->GetTexture(pTextureManager)->Update();
            break;
        default:
            return;
        }
        Mapped = false;
    }
};

class GlyphCacheOwner {
    unsigned char referenceState[8];
public:
    virtual ~GlyphCacheOwner();
};
class GlyphBufferCache {
public:
    virtual void UnlockBuffers() = 0;
};

class GlyphCache : public GlyphCacheOwner, public GlyphBufferCache {
    unsigned char cacheParams[0x68];
    unsigned TextureCount;
    unsigned char textureState[0x14];
    GlyphTextureMapper Textures[32];
    unsigned char updateState[0x148];
    GlyphTextureMapper::UpdateMethod Method;
    unsigned char packingState[0x94];
    struct CacheLock {
        unsigned char queueState[0x10];
        unsigned Flags;
        enum { GlyphCacheLocked = 2 };
    }* pCacheLock;

    void partialUpdateTextures();

public:
    virtual void UnlockBuffers();
};

// src: PC_PDB_2019 0x142437350
void GlyphCache::UnlockBuffers()
{
    if (Method == GlyphTextureMapper::PartialUpdate)
        partialUpdateTextures();
    for (unsigned index = 0; index < TextureCount; ++index)
        Textures[index].Unmap();
    pCacheLock->Flags &= ~CacheLock::GlyphCacheLocked;
}
}
}
}   // namespace f4m_142437350

// @f4 0x142437430
namespace f4m_142437430 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142437430
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap*  __stdcall GetGlobalHeap()                 ;
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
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
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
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
class TextureManager;
class HAL;
}}
namespace Scaleform { namespace Render {
class RenderTargetData;
struct ImageFillMode;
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
public:
    virtual bool            Initialize() = 0;
    virtual bool            IsValid() const = 0;
    virtual Image*          GetImage() const = 0;
    virtual ImageFormat     GetFormat() const = 0;
    virtual ImageFormat     GetImageFormat() const;
    virtual ImageSize       GetTextureSize(unsigned plane =0) const = 0;
    virtual void            GetUVGenMatrix(Matrix2F* mat) const;
    virtual void            ImageLost();
    virtual void            LoseManager();
    virtual void            LoseTextureData();
    virtual void            ReleaseHWTextures(bool staging = true) = 0;
    virtual void            ApplyTexture(unsigned stageIndex, const ImageFillMode& fm) = 0;
    virtual bool            Map(ImageData* pdata, unsigned mipLevel = 0, unsigned levelCount = 0);
    virtual bool            Unmap();
    virtual bool            UpdateRenderTargetData(Render::RenderTargetData*, Render::HAL* = 0) ;
    virtual bool            UpdateStagingData(Render::RenderTargetData*) ;
    virtual bool            Update();
};
class ImageUpdate;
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
    virtual ImageRect       GetRect() const ;
    virtual unsigned        GetMipmapCount() const = 0;
    typedef void (__stdcall *  CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size,
                                                  Palette* psrcColorMap, void* arg);
    static void __stdcall  CopyScanlineDefault(UByte* pd, const UByte* ps,
                                                UPInt size, Palette*, void*);
    virtual bool    Decode(ImageData* pdest, CopyScanlineFunc copyScanline = CopyScanlineDefault,
                           void* arg = 0) const;
    virtual Image* GetAsImage() = 0;
    virtual bool IsDelegate() const ;
};
class Image : public ImageBase
{
public:
    virtual Image*          CreateSubImage(const ImageRect& rect,
                                           MemoryHeap* pheap = Memory::GetGlobalHeap());
    virtual unsigned        GetUse() const = 0;
    virtual void            SetMatrix(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual void            GetMatrix(Matrix2F* mat) const;
    virtual void            SetMatrixInverse(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual bool            GetMatrixInverse(Matrix2F* mat) const;
    virtual bool            Map(ImageData* pdata, unsigned levelIndex = 0, unsigned levelCount = 0);
    virtual bool            Unmap() ;
    virtual bool    Update();
    virtual bool   Update(ImageUpdate* pupdate);
    virtual Texture*        GetTexture(TextureManager* pmanager);
};
class RawImage : public Image
{
};
class TextureImage : public Image
{
};
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform { namespace Render {
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
};
}}
namespace Scaleform { namespace Render {
class GlyphTextureImage : public TextureImage
{
};
class GlyphTextureMapper
{
public:
    bool        Unmap();
private:
    bool                    Valid;
    unsigned                Method;
    TextureManager*         pTexMan;
    GlyphCache*             pCache;
    unsigned                TextureId;
    ImageData               Data;
    Ptr<RawImage>           pRawImg;
    Ptr<GlyphTextureImage>  pTexImg;
    Ptr<PrimitiveFill>      pFill;
    bool                    Mapped;
};
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    enum TextureUpdateMethod
    {
        TU_DirectMap,
        TU_MultipleUpdate,
        TU_WholeImage
    };
};
}}
namespace Scaleform { namespace Render {
bool GlyphTextureMapper::Unmap()
{
    bool ret = false;
    switch(Method)
    {
    case GlyphCache::TU_DirectMap:
        ((void)0);
        if (Mapped)
        {
            ret = pTexImg->Unmap();
            Mapped = false;
        }
        break;
    case GlyphCache::TU_MultipleUpdate:
        ((void)0);
        break;
    case GlyphCache::TU_WholeImage:
        ((void)0);
        if (Mapped)
        {
            ret = pRawImg->Unmap();
            Texture* tex = pRawImg->GetTexture(pTexMan);
            tex->Update();
            Mapped = false;
        }
        break;
    }
    return ret;
}
}}
}   // namespace f4m_142437430

// @f4 0x1424374c0
namespace f4m_1424374c0 {
extern "C" void __fastcall FUN_142474be0(void* p);

struct Slot_1424374c0 {
    uint64_t pad0;
    Slot_1424374c0* pPrev;
    Slot_1424374c0* pNext;
    uint64_t pad18;
    uint32_t flags;
};

struct List_1424374c0 {
    Slot_1424374c0* pPrev;
    Slot_1424374c0* pNext;
    Slot_1424374c0* GetNull() {
        return this ? reinterpret_cast<Slot_1424374c0*>(reinterpret_cast<uint8_t*>(this) - 8) : 0;
    }
    void Clear() {
        Slot_1424374c0* n = GetNull();
        pPrev = n;
        pNext = n;
    }
};

struct GlyphCache_1424374c0 {
    uint8_t pad0[0x1098];
    uint8_t f1098[0x1a8];
    List_1424374c0 list1;
    List_1424374c0 list2;
    void UnpinAllSlots();
};

// Unpins all cached glyph slots and clears both pinned slot lists.
// src: PC_PDB_2019 0x1424374c0
void GlyphCache_1424374c0::UnpinAllSlots() {
    for (Slot_1424374c0* s = list1.pNext; s != list1.GetNull(); s = s->pNext) {
        s->flags &= ~6u;
    }
    for (Slot_1424374c0* s = list2.pNext; s != list2.GetNull(); s = s->pNext) {
        s->flags &= ~6u;
    }
    list1.Clear();
    list2.Clear();
    FUN_142474be0(f1098);
}
}   // namespace f4m_1424374c0

// @f4 0x142437550
namespace f4m_142437550 {
struct TargetObject_142437550
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual bool unk90(void* data, uint32_t index, uint32_t flags);
};

struct ServiceObject_142437550
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual TargetObject_142437550* unka8(void* key);
};

struct Owner_142437550
{
    uint8_t unk00[4];                       
    uint32_t type;                          
    void* key;                              
    uint8_t unk10[0x58];                    
    ServiceObject_142437550* service;       
};

bool FUN_142437550(Owner_142437550* owner, void* data, uint32_t index)
{
    if (owner->type == 1)
    {
        TargetObject_142437550* target = owner->service->unka8(owner->key);
        if (!target)
            return false;
        return target->unk90(data, index, 0);
    }
    return false;
}
}   // namespace f4m_142437550

// @f4 0x1424375b0
namespace f4m_1424375b0 {
class PinnedArrayAllocator;
void FUN_1424375c0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1424375b0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1424375b0()
{
    FUN_1424375c0(allocator);
}
}   // namespace f4m_1424375b0

// @f4 0x1424375c0
namespace f4m_1424375c0 {
namespace Scaleform
{
	template <class T>
	struct ListNode
	{
		T* pPrev;  // 00
		T* pNext;  // 08

		void RemoveNode()
		{
			pPrev->pNext = pNext;
			pNext->pPrev = pPrev;
		}
	};

	template <class T>
	class List
	{
	public:
		T* GetFirst() const { return root.pNext; }
		bool IsNull(const T* a_node) const { return a_node == static_cast<const T*>(&root); }

		static void Remove(T* a_node)
		{
			a_node->RemoveNode();
			a_node->pPrev = reinterpret_cast<T*>(-1);
			a_node->pNext = reinterpret_cast<T*>(-1);
		}

		ListNode<T> root;
	};

	class CachedEntryBase
	{
	public:
		virtual ~CachedEntryBase();
	};

	class CachedEntry : public CachedEntryBase, public ListNode<CachedEntry>
	{
	public:
		int32_t FUN_14246c7b0();  // use state
		void FUN_14246d3e0();      // release resources

		uint64_t unk18;  // 18
		uint32_t flags;  // 20
	};

	// src: reasoned - drops every cached entry whose state is below 4; true when any was removed.
	class EntryCache
	{
	public:
		bool FUN_1424375c0();

		uint8_t           unk0000[0x1250];
		List<CachedEntry> entries;  // 1250
	};

	bool EntryCache::FUN_1424375c0()
	{
		bool removed = false;
		CachedEntry* entry = entries.GetFirst();
		while (!entries.IsNull(entry)) {
			CachedEntry* next = entry->pNext;
			if (entry->FUN_14246c7b0() < 4) {
				entry->flags &= ~4u;
				entry->FUN_14246d3e0();
				List<CachedEntry>::Remove(entry);
				removed = true;
			}
			entry = next;
		}
		return removed;
	}
}
}   // namespace f4m_1424375c0

// @f4 0x142437670
namespace f4m_142437670 {
extern "C" void FUN_142437ee0(void* self, uint64_t index);

struct FUN_142437670_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* FUN_142437670(FUN_142437670_Struct* self)
{
    uint64_t index = self->unk08 >> 6;
    if (index >= self->unk10) {
        FUN_142437ee0(self, index);
    }
    uint64_t offset = (self->unk08 & 0x3F) * 0x1C;
    return reinterpret_cast<uint8_t*>(self->unk20[index]) + offset;
}
}   // namespace f4m_142437670

// @f4 0x142437e70
namespace f4m_142437e70 {
struct Object;

struct Member1098_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x1098];
	Member1098_Object k1098;
};

unsigned __int64 FUN_1424735d0(void*, unsigned __int64, unsigned int, unsigned int);
unsigned __int64 FUN_142473f90(void*, unsigned __int64, unsigned __int64);
void FUN_142469d60(unsigned __int64, unsigned __int64);

unsigned __int64 FUN_142437e70(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	unsigned __int64 r0 = FUN_1424735d0(&apThis->k1098, auiArg2, (unsigned int)auiArg3, (unsigned int)auiArg4);
	if (r0)
	{
	unsigned __int64 r1 = FUN_142473f90(&apThis->k1098, r0, auiArg1);
	FUN_142469d60(auiArg1, r1);
	}
	return r0;
}
}   // namespace f4m_142437e70

// @f4 0x142437ee0
namespace f4m_142437ee0 {
namespace Scaleform {
struct AllocInfo {
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info);
};
}
extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
template <class T, int SID>
class AllocatorPagedLH_POD {
public:
    static void* Alloc(const void* pheapAddr, size_t size) { AllocInfo info(SID); return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info); }
    static void* Realloc(void* p, size_t newSize) { return DAT_146577eb0->Realloc(p, newSize); }
};

template <class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator {
public:
    enum { PageSize = 1 << PageSh };
    void allocatePage(size_t nb);
    uint64_t pad00;
    size_t Size;       // 08
    size_t NumPages;   // 10
    size_t MaxPages;   // 18
    T** Pages;         // 20
};

namespace Render {
class GlyphCache {
public:
    struct UpdateRect {
        uint32_t m_data[7];
    };
};
}
}

// src: PC_PDB_2019 0x142437ee0
template <>
void Scaleform::ArrayPagedBase<Scaleform::Render::GlyphCache::UpdateRect, 6, 16, Scaleform::AllocatorPagedLH_POD<Scaleform::Render::GlyphCache::UpdateRect, 2> >::allocatePage(size_t nb) {
    typedef Scaleform::Render::GlyphCache::UpdateRect T;
    typedef Scaleform::AllocatorPagedLH_POD<T, 2> Allocator;
    if (nb >= MaxPages) {
        if (Pages)
            Pages = static_cast<T**>(Allocator::Realloc(Pages, (MaxPages + 16) * sizeof(T*)));
        else
            Pages = static_cast<T**>(Allocator::Alloc(this, 16 * sizeof(T*)));
        MaxPages += 16;
    }
    Pages[nb] = static_cast<T*>(Allocator::Alloc(this, PageSize * sizeof(T)));
    NumPages++;
}
}   // namespace f4m_142437ee0

// @f4 0x142437f80
namespace f4m_142437f80 {
uint64_t FUN_1424354c0(uint64_t, uint64_t);

extern unsigned char DAT_142f1b200[];

void FUN_142437f80(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1c94);
    if (value1 == 0) {
        return;
    }
    FUN_1424354c0(arg1, reinterpret_cast<uintptr_t>(DAT_142f1b200));
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c94) = 0;
    return;
}
}   // namespace f4m_142437f80

// @f4 0x142437fb0
namespace f4m_142437fb0 {
class ReadyCheck {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual bool IsReady();
};

struct LazyResource;
void FUN_142439a60(LazyResource* resource);

struct LazyResource {
    bool FUN_142437fb0();

    uint8_t unk00[0x60];
    ReadyCheck* check;
    uint8_t unk68[0x1270 - 0x68];
    void* resource;
};

// Creates the resource once its source is ready; true when it exists.
bool LazyResource::FUN_142437fb0() {
    if (!resource) {
        if (!check || !check->IsReady()) {
            return false;
        }
        FUN_142439a60(this);
    }
    return resource != 0;
}
}   // namespace f4m_142437fb0
