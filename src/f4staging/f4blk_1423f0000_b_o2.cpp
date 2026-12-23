// src/f4staging/f4blk_1423f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>

// @f4 0x1423fb300
namespace f4m_1423fb300 {
// Does nothing (an empty override or callback).
void FUN_1423fb300()
{
}
}   // namespace f4m_1423fb300

// @f4 0x1423fb310
namespace f4m_1423fb310 {
struct Src
{
    uint64_t a;      // 0x00
    uint64_t tag0;   // 0x08
    uint64_t tag1;   // 0x10
    int x0;          // 0x18
    int y0;          // 0x1c
    uint64_t c;      // 0x20
    int x1;          // 0x28
    int y1;          // 0x2c
};

struct F2 { float x, y; };

void FUN_1423fb310(Src* src, uint64_t* tags, float* out)
{
    tags[0] = src->tag0;
    F2 f1;
    f1.x = (float)src->x1;
    f1.y = (float)src->y1;
    out[0] = f1.x;
    out[1] = f1.y;
    tags[1] = src->tag1;
    F2 f0;
    f0.x = (float)src->x0;
    f0.y = (float)src->y0;
    out[2] = f0.x;
    out[3] = f0.y;
}
}   // namespace f4m_1423fb310

// @f4 0x1423fb360
namespace f4m_1423fb360 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_HW.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423fb360

namespace Scaleform {
typedef long                SInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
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
class RefCountImplCore
{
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
    inline void SetSize(const Size<T> &sz)     { SetSize(sz.Width, sz.Height); }
    inline const Size<T>& operator =  ( const Size<T> &sz )   { SetSize(sz); return *this; }
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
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
    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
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
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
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
class DrawableImage : public Image, public ListNode<DrawableImage>
{
};
}}
namespace Scaleform { namespace Render {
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
struct DICommand_CopyPixels : public DICommand_SourceRectImpl<DICommand_CopyPixels>
{
    Ptr<DrawableImage>  pAlphaSource;
    Point<SInt32>       AlphaPoint;
    virtual void ExecuteHWGetImages( DrawableImage** images, Size<float>* readOffsets) const;
};
}}
namespace Scaleform { namespace Render {
void DICommand_CopyPixels::ExecuteHWGetImages( DrawableImage** images, Size<float>* readOffsets) const
{
    unsigned index = 0;
    images[index] = pImage;
    readOffsets[index++] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
    images[index] = pSource;
    readOffsets[index++] = Size<float>((float)SourceRect.TopLeft().x, (float)SourceRect.TopLeft().y);
    images[index] = pAlphaSource;
    readOffsets[index++] = Size<float>((float)AlphaPoint.x, (float)AlphaPoint.y);
}
}}
}   // namespace f4m_1423fb360

// @f4 0x1423fb3d0
namespace f4m_1423fb3d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1423fb3d0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1423fb3d0

// @f4 0x1423fb3e0
namespace f4m_1423fb3e0 {
struct Object;
struct Arg1;

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
};



Arg1* FUN_1423fb3e0(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u8 - apThis->u0;
	apArg1->u4 = apThis->uc - apThis->u4;
	return apArg1;
}
}   // namespace f4m_1423fb3e0

// @f4 0x1423fb400
namespace f4m_1423fb400 {
// movss dword ptr [rcx + 4], xmm1. // src: reasoned name

void FUN_1423fb400(void* self, float a1)
{
    *(float*)((char*)self + 4) = a1;
}
}   // namespace f4m_1423fb400

// @f4 0x1423fb410
namespace f4m_1423fb410 {
// Stores the second of two incoming floats in the object's first field.
struct FloatHolder {
    float value;  // 0x00
};

void FUN_1423fb410(FloatHolder* object, float value)
{
    object->value = value;
}
}   // namespace f4m_1423fb410

// @f4 0x1423fb420
namespace f4m_1423fb420 {
int64_t FUN_1423fb420(uint8_t base, uint8_t offset, float scale)
{
    int32_t difference = static_cast<int32_t>(offset) - static_cast<int32_t>(base);
    return static_cast<int64_t>(static_cast<float>(difference) * scale + static_cast<float>(base));
}
}   // namespace f4m_1423fb420

// @f4 0x1423fb450
namespace f4m_1423fb450 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1423fb450(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1423fb450

// @f4 0x1423fb470
namespace f4m_1423fb470 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1423fb470(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1423fb470

// @f4 0x1423fb490
namespace f4m_1423fb490 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1423fb490(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1423fb490

// @f4 0x1423fb4b0
namespace f4m_1423fb4b0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" TargetStruct* FUN_1423fb4b0(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}
}   // namespace f4m_1423fb4b0

// @f4 0x1423fb4d0
namespace f4m_1423fb4d0 {
// src: reasoned name. Combines two pairs of values into an output record.
struct Pair { int first; int second; };
struct Result { int a0; int a4; int b0; int b4; };

Result* FUN_1423fb4d0(Result* out, Pair* a, Pair* b)
{
    int bSecond = b->second;
    int bFirst = b->first;
    int aFirst = a->first;
    int aSecond = a->second;
    out->a0 = aFirst;
    out->a4 = aSecond;
    out->b0 = bFirst;
    out->b4 = bSecond;
    return out;
}
}   // namespace f4m_1423fb4d0

// @f4 0x1423fb4f0
namespace f4m_1423fb4f0 {
struct Obj_1423fb4f0 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    void* unk20;
    void* unk28;
};

extern "C" Obj_1423fb4f0* FUN_1423fb4f0(Obj_1423fb4f0* self, void* arg1, void* arg2)
{
    self->unk00 = arg1;
    self->unk10 = arg2;
    self->unk08 = nullptr;
    self->unk18 = 0;
    self->unk20 = nullptr;
    self->unk28 = nullptr;
    void** vtable = *reinterpret_cast<void***>(arg1);
    typedef void (*VFunc)(void*, Obj_1423fb4f0*);
    VFunc func = reinterpret_cast<VFunc>(vtable[1]);
    func(arg1, self);
    return self;
}
}   // namespace f4m_1423fb4f0

// @f4 0x1423fb960
namespace f4m_1423fb960 {
extern const float DAT_142c48d60;  // 1.0f
extern const float DAT_142c4b1a0;  // 0.5f

// Interpolator that eases between two values along half a cosine wave.
class CosineInterpolator
{
public:
    float Interpolate(float from, float to, float t) const;
};

// src: reasoned name (blend weight (1 - cos(t * pi)) / 2 between from and to).
float CosineInterpolator::Interpolate(float from, float to, float t) const
{
    float weight = (DAT_142c48d60 - cosf(t * 3.14159265f)) * DAT_142c4b1a0;
    return (DAT_142c48d60 - weight) * from + weight * to;
}
}   // namespace f4m_1423fb960

// @f4 0x1423fb9e0
namespace f4m_1423fb9e0 {
struct Ctx_1423fb9e0;

struct Writer_1423fb9e0
{
    virtual void v0();
    virtual void Begin(Ctx_1423fb9e0* ctx);
    virtual void Row(Ctx_1423fb9e0* ctx, uint32_t row);
    virtual void Cell(Ctx_1423fb9e0* ctx, uint32_t col, uint32_t value);
};

struct Dims_1423fb9e0
{
    uint32_t cols;                    // 0x00
    uint32_t rows;                    // 0x04
};

struct Grid_1423fb9e0
{
    char pad00[0x10];
    Dims_1423fb9e0* dims;             // 0x10
};

struct Ctx_1423fb9e0
{
    Writer_1423fb9e0* writer;         // 0x00
    void* a;                          // 0x08
    Grid_1423fb9e0* grid;             // 0x10
    uint32_t n;                       // 0x18
    void* b;                          // 0x20
    void* c;                          // 0x28

    Ctx_1423fb9e0(Writer_1423fb9e0* w, Grid_1423fb9e0* g) throw() : writer(w), a(0), grid(g), n(0), b(0), c(0) {}
};

struct Provider_1423fb9e0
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
    virtual Writer_1423fb9e0* GetWriter();
};

struct Source_1423fb9e0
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
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual Provider_1423fb9e0* GetProvider();
};

struct Holder_1423fb9e0
{
    char pad00[8];
    Source_1423fb9e0* source;         // 0x08
};

struct Self_1423fb9e0
{
    char pad00[0x10];
    uint32_t value;                   // 0x10

    void FUN_1423fb9e0(Holder_1423fb9e0* holder, Grid_1423fb9e0* grid);
};

void Self_1423fb9e0::FUN_1423fb9e0(Holder_1423fb9e0* holder, Grid_1423fb9e0* grid)
{
    Writer_1423fb9e0* writer = holder->source->GetProvider()->GetWriter();
    Ctx_1423fb9e0 ctx(writer, grid);
    writer->Begin(&ctx);
    uint32_t v = value;
    for (uint32_t row = 0; row < grid->dims->rows; ++row)
    {
        ctx.writer->Row(&ctx, row);
        for (uint32_t col = 0; col < grid->dims->cols; ++col)
            ctx.writer->Cell(&ctx, col, v);
    }
}
}   // namespace f4m_1423fb9e0

// @f4 0x1423fbff0
namespace f4m_1423fbff0 {
// src: PC_PDB_2019 0x1423fbff0
// Compares two images pixel by pixel and writes the difference of every pixel
// pair into the destination image, through the software swizzlers of all three.


namespace Scaleform {

// A byte colour in the order it is stored in an image: blue first, alpha last.
class Color
{
public:
    struct Rgb32
    {
        unsigned char Blue;     // 0x00
        unsigned char Green;    // 0x01
        unsigned char Red;      // 0x02
        unsigned char Alpha;    // 0x03
    };

    union
    {
        Rgb32       Channels;
        unsigned    Raw;
    };

    Color() {}
    Color(const Color& c) { SetColor(c); }
    Color(unsigned raw32) { SetColor(raw32); }
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char a8 = 0)
    { SetColor(red, green, blue, a8); }

    void SetColor(const Color& c) { Raw = c.Raw; }
    void SetColor(unsigned raw) { Raw = raw; }
    void SetColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 0)
    { SetRGBA(r, g, b, a); }

    unsigned ToColor32() const { return Raw; }

    unsigned char GetRed() const   { return Channels.Red;   }
    unsigned char GetGreen() const { return Channels.Green; }
    unsigned char GetBlue() const  { return Channels.Blue;  }
    unsigned char GetAlpha() const { return Channels.Alpha; }

    void SetRed(unsigned char r)   { Channels.Red = r;   }
    void SetGreen(unsigned char g) { Channels.Green = g; }
    void SetBlue(unsigned char b)  { Channels.Blue = b;  }
    void SetAlpha(unsigned char a) { Channels.Alpha = a; }

    void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
    {
        SetRGB(r, g, b);
        SetAlpha(a);
    }
    void SetRGB(unsigned char r, unsigned char g, unsigned char b)
    {
        SetRed(r);
        SetGreen(g);
        SetBlue(b);
    }
};

} // namespace Scaleform

namespace Scaleform { namespace Render {

typedef unsigned char UByte;
typedef unsigned      UInt32;
typedef unsigned long long UPInt;
typedef int           SInt32;

template<class T>
class Size
{
public:
    Size() : Width(0), Height(0) {}
    Size(T w, T h) : Width(w), Height(h) {}

    T Width;    // 0x00
    T Height;   // 0x04
};

typedef Size<UInt32> ImageSize;

// One addressable plane of an image: its size, its stride and its pixels.
struct ImagePlane
{
    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

    ImageSize GetSize() const { return ImageSize(Width, Height); }

    UInt32  Width;      // 0x00
    UInt32  Height;     // 0x04
    UPInt   Pitch;      // 0x08
    UPInt   DataSize;   // 0x10
    UByte*  pData;      // 0x18
};

// The pixels of an image: its format and the planes they live in.
class ImageData
{
public:
    void GetPlane(unsigned index, ImagePlane* pplane) const;

    ImageSize GetSize() const { return pPlanes[0].GetSize(); }

    UInt32          Format;         // 0x00
    UInt32          Use;            // 0x04
    UByte           Flags;          // 0x08
    UByte           LevelCount;     // 0x09
    unsigned short  RawPlaneCount;  // 0x0a
    ImagePlane*     pPlanes;        // 0x10
    void*           pPalette;       // 0x18
    ImagePlane      Plane0;         // 0x20
};

struct ImageSwizzlerContext;

// Reads and writes single pixels of an image in the image's own format.
class ImageSwizzler
{
public:
    virtual ~ImageSwizzler() {}                                              // 0x00
    virtual void Initialize(ImageSwizzlerContext&) {}                        // 0x08
    virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned y);        // 0x10
    // The two pixel setters share their pair of slots in the table: the colour
    // one comes after the packed one, which the command uses.
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, Color c);    // 0x20
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, UInt32 c);   // 0x18
    virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x);            // 0x28
};

// The operational data of one swizzler, kept where the swizzling happens.
struct ImageSwizzlerContext
{
    ImageSwizzlerContext(ImageSwizzler& swizzler, ImageData* d) :
        Swizzler(swizzler), pCurrentScanline(0), pImage(d), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
    {
        Swizzler.Initialize(*this);
    }

    ImageSwizzler&  Swizzler;               // 0x00
    UByte*          pCurrentScanline;       // 0x08
    ImageData*      pImage;                 // 0x10
    unsigned        CachedBlockY;           // 0x18
    const int*      CachedBlockLine;        // 0x20
    ImagePlane*     pPlane;                 // 0x28

    void CacheScanline(unsigned y)                { Swizzler.CacheScanline(*this, y); }
    void SetPixelInScanline(unsigned x, UInt32 c) { Swizzler.SetPixelInScanline(*this, x, c); }
    void SetPixelInScanline(unsigned x, Color c)  { Swizzler.SetPixelInScanline(*this, x, c.ToColor32()); }
    Color GetPixelInScanline(unsigned x)          { return Swizzler.GetPixelInScanline(*this, x); }

    // A context is set up in place and never copied into another one.
        ImageSwizzlerContext& operator=(const ImageSwizzlerContext& other)
        { (void)other; return *this; }
};

// The texture manager hands out the swizzler the software rasterizer runs on.
class TextureManager
{
public:
    virtual void Unused00(); virtual void Unused01(); virtual void Unused02();
    virtual void Unused03(); virtual void Unused04(); virtual void Unused05();
    virtual void Unused06(); virtual void Unused07(); virtual void Unused08();
    virtual void Unused09(); virtual void Unused10(); virtual void Unused11();
    virtual void Unused12(); virtual void Unused13(); virtual void Unused14();

    virtual ImageSwizzler& GetImageSwizzler() const;    // 0x78
};

// The render device. Only the texture manager accessor is named; the entries in
// front of it keep their places in the device's table.
class HAL
{
public:
    virtual void Unused00(); virtual void Unused01(); virtual void Unused02();
    virtual void Unused03(); virtual void Unused04(); virtual void Unused05();
    virtual void Unused06(); virtual void Unused07(); virtual void Unused08();
    virtual void Unused09(); virtual void Unused10(); virtual void Unused11();
    virtual void Unused12(); virtual void Unused13(); virtual void Unused14();
    virtual void Unused15(); virtual void Unused16(); virtual void Unused17();
    virtual void Unused18(); virtual void Unused19(); virtual void Unused20();
    virtual void Unused21(); virtual void Unused22(); virtual void Unused23();
    virtual void Unused24(); virtual void Unused25(); virtual void Unused26();
    virtual void Unused27(); virtual void Unused28(); virtual void Unused29();
    virtual void Unused30(); virtual void Unused31(); virtual void Unused32();
    virtual void Unused33(); virtual void Unused34(); virtual void Unused35();
    virtual void Unused36(); virtual void Unused37(); virtual void Unused38();
    virtual void Unused39(); virtual void Unused40(); virtual void Unused41();
    virtual void Unused42(); virtual void Unused43(); virtual void Unused44();
    virtual void Unused45(); virtual void Unused46(); virtual void Unused47();
    virtual void Unused48(); virtual void Unused49(); virtual void Unused50();
    virtual void Unused51(); virtual void Unused52(); virtual void Unused53();
    virtual void Unused54(); virtual void Unused55(); virtual void Unused56();
    virtual void Unused57(); virtual void Unused58(); virtual void Unused59();
    virtual void Unused60();

    virtual TextureManager* GetTextureManager() const;  // 0x1e8
};

// What a command is run against: the 2D renderer and the device.
struct DICommandContext
{
    void*   pR2D;   // 0x00
    HAL*    pHAL;   // 0x08
};

// An image the game draws into; a transparent one has an alpha channel to read.
class DrawableImage
{
public:
    // True when the image carries transparency.
    bool IsTransparent() const { return Transparent; }

private:
    // The rest of the image object; only the transparency flag is read here.
    UByte   Reserved[0x48];     // 0x00
    bool    Transparent;        // 0x48
};

// A counted pointer: the wrapped object sits at offset 0.
template<class T>
class Ptr
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;     // 0x00
};

template<class T>
class Rect
{
public:
    T Left;     // 0x00
    T Top;      // 0x04
    T Right;    // 0x08
    T Bottom;   // 0x0c
};

template<class T>
class Point
{
public:
    T x;        // 0x00
    T y;        // 0x04
};

// A queued image command: it holds the destination image it writes into.
struct DICommand
{
    virtual ~DICommand() {}                                                     // 0x00
    virtual int      GetType() const = 0;                                       // 0x08
    virtual unsigned GetCPUCaps() const = 0;                                    // 0x10
    virtual unsigned GetRenderCaps() const;                                     // 0x18
    virtual unsigned GetSize() const = 0;                                       // 0x20
    virtual unsigned GetSourceImages(void*) const;                              // 0x28
    virtual void     ExecuteHW(DICommandContext&) const {}                      // 0x30
    virtual void     ExecuteSW(DICommandContext& context, ImageData& dest,
                               ImageData** psrc) const {}                       // 0x38

    Ptr<DrawableImage>  pImage;     // 0x08
};

// A queued image command that also reads a source image through a rectangle.
struct DICommand_SourceRect : public DICommand
{
    Ptr<DrawableImage>  pSource;        // 0x10
    Rect<SInt32>        SourceRect;     // 0x18
    Point<SInt32>       DestPoint;      // 0x28
};

// A command that also writes into a second image.
struct DICommand_Compare : public DICommand_SourceRect
{
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;

    Ptr<DrawableImage>  pImageCompare1; // 0x30
};

void DICommand_Compare::ExecuteSW(DICommandContext& context,
                                  ImageData& dest,
                                  ImageData** psrc) const
{
    const ImageData& src0 = *psrc[0];
    const ImageData& src1 = *psrc[1];
    ImagePlane d, s[2];
    dest.GetPlane(0, &d);
    src0.GetPlane(0, &s[0]);
    src1.GetPlane(0, &s[1]);

    ImageSwizzlerContext dstSwiz(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
    ImageSwizzlerContext src0Swiz(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[0]));
    ImageSwizzlerContext src1Swiz(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[1]));

    for (unsigned y = 0; y < src0.GetSize().Height; ++y)
    {
        dstSwiz.CacheScanline(y);
        src0Swiz.CacheScanline(y);
        src1Swiz.CacheScanline(y);

        for (unsigned x = 0; x < src0.GetSize().Width; ++x)
        {
            Color s0Col = src0Swiz.GetPixelInScanline(x);
            Color s1Col = src1Swiz.GetPixelInScanline(x);

            UByte s0Alpha = pSource->IsTransparent() ? s0Col.GetAlpha() : 255;
            UByte s1Alpha = pImageCompare1->IsTransparent() ? s1Col.GetAlpha() : 255;

            UByte delta[4] = { s0Col.GetRed()   - s1Col.GetRed(),
                               s0Col.GetGreen() - s1Col.GetGreen(),
                               s0Col.GetBlue()  - s1Col.GetBlue(),
                               s0Alpha          - s1Alpha };
            // If no colour channel is different the result is white with the
            // alpha difference as its alpha; if any is, the difference itself
            // is the result, made opaque.
            if (delta[0] == 0 && delta[1] == 0 && delta[2] == 0 && delta[3] != 0)
            {
                delta[2] = delta[1] = delta[0] = 0xff;
            }
            else
            {
                delta[3] = 0xff;
            }

            Color dCol(delta[0], delta[1], delta[2], delta[3]);
            dstSwiz.SetPixelInScanline(x, dCol.ToColor32());
        }
    }
}

}} // namespace Scaleform::Render
}   // namespace f4m_1423fbff0
