// src/f4staging/f4blk_1423f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423fd110
namespace f4m_1423fd110 {
// src: PC_PDB_2019 0x1423fd110 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    namespace Alg
    {
        template <class T>
        inline T Min(T first, T second)
        {
            return (first < second) ? first : second;
        }

        template <class T>
        inline T Max(T first, T second)
        {
            return (second < first) ? first : second;
        }
    }

    namespace Render
    {
        struct ImageSwizzlerContext;
        class ImageData;
        class Renderer2D;

        // src: PDB 1.10.155 (members, constructor, ToColor32)
        class Color
        {
        public:
            Color() {}

            unsigned long ToColor32() const { return Raw; }

            union
            {
                unsigned long Raw;
                uint8_t unknown000[0x4];
            };
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        class Size
        {
        public:
            Size(T width, T height) : Width(width), Height(height) {}

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        class Point
        {
        public:
            Point(T px, T py) : x(px), y(py) {}

            T x;
            T y;
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, constructors)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(const Point<T>& topLeft, const Point<T>& bottomRight)
            {
                this->x1 = topLeft.x;
                this->y1 = topLeft.y;
                this->x2 = bottomRight.x;
                this->y2 = bottomRight.y;
            }

            // a rectangle at the origin of the given size
            explicit Rect(const Size<T>& size)
            {
                this->x1 = 0;
                this->y1 = 0;
                this->x2 = size.Width;
                this->y2 = size.Height;
            }
        };

        // src: PDB 1.10.155 (members, GetSize)
        struct ImagePlane
        {
            Size<unsigned long> GetSize() const { return Size<unsigned long>(Width, Height); }

            unsigned long Width;
            unsigned long Height;
            unsigned __int64 Pitch;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (member, GetSize)
        class ImageData
        {
        public:
            Size<unsigned long> GetSize() const { return pPlanes[0].GetSize(); }

            uint8_t unknown000[0x10];
            ImagePlane* pPlanes;
            uint8_t unknown018[0x28];
        };

        // src: PDB 1.10.155 (slots 0-5)
        class ImageSwizzler
        {
        public:
            virtual ~ImageSwizzler() {}
            virtual void Initialize(ImageSwizzlerContext&) {}
            virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned int y);
            virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x, unsigned long c);
            virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x, Color c);
            virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x);
        };

        struct ImagePlane;

        // src: PDB 1.10.155 (members, constructor, CacheScanline, GetPixelInScanline)
        struct ImageSwizzlerContext
        {
            ImageSwizzlerContext(ImageSwizzler& converter, ImageData* image)
                : Swizzler(converter), pCurrentScanline(0), pImage(image), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
            {
                Swizzler.Initialize(*this);
            }

            void CacheScanline(unsigned int y) { Swizzler.CacheScanline(*this, y); }
            Color GetPixelInScanline(unsigned int x) { return Swizzler.GetPixelInScanline(*this, x); }

            ImageSwizzler& Swizzler;
            unsigned char* pCurrentScanline;
            ImageData* pImage;
            unsigned int CachedBlockY;
            const int* CachedBlockLine;
            ImagePlane* pPlane;
        };

        // src: PDB 1.10.155 (slot 15)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual ImageSwizzler& GetImageSwizzler() const;
        };

        // src: PDB 1.10.155 (slot 61)
        class HAL
        {
        public:
            virtual ~HAL();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual TextureManager* GetTextureManager() const = 0;
        };

        // src: PDB 1.10.155 (members)
        struct DICommandContext
        {
            Renderer2D* pR2D;
            HAL* pHAL;
        };

        // src: PDB 1.10.155 (slot 0, layout)
        struct DICommand
        {
            virtual ~DICommand();

            uint8_t unknown008[0x8];
        };

        template <class Derived, class Base>
        struct DICommandImpl : public Base
        {
        };

        // src: PDB 1.10.155 (base, members, ExecuteSW)
        struct DICommand_GetColorBoundsRect : public DICommandImpl<DICommand_GetColorBoundsRect, DICommand>
        {
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData**) const;

            unsigned long Mask;
            unsigned long SearchColor;
            bool FindColor;
            Rect<long>* Result;
        };

        void DICommand_GetColorBoundsRect::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData**) const
        {
            ImageSwizzlerContext dstSwiz =
                ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);

            // scan every pixel; the bounds grow around each one that passes the colour test
            bool found = false;
            Point<long> low = Point<long>(dest.GetSize().Width, dest.GetSize().Height);
            Point<long> high = Point<long>(0, 0);
            for (unsigned int y = 0; y < dest.GetSize().Height; ++y)
            {
                dstSwiz.CacheScanline(y);
                for (unsigned int x = 0; x < dest.GetSize().Width; ++x)
                {
                    Color c = dstSwiz.GetPixelInScanline(x);
                    if ((FindColor && (c.ToColor32() & Mask) == SearchColor) ||
                        (!FindColor && (c.ToColor32() & Mask) != SearchColor))
                    {
                        low.x = Alg::Min<long>(low.x, x);
                        low.y = Alg::Min<long>(low.y, y);
                        high.x = Alg::Max<long>(high.x, x + 1);
                        high.y = Alg::Max<long>(high.y, y + 1);
                        found = true;
                    }
                }
            }

            // nothing found gives an empty rectangle at the origin
            if (Result)
            {
                if (found)
                {
                    *Result = Rect<long>(low, high);
                }
                else
                {
                    *Result = Rect<long>(Size<long>(0, 0));
                }
            }
        }
    }
}
}   // namespace f4m_1423fd110

// @f4 0x1423fd2a0
namespace f4m_1423fd2a0 {
struct DrawContext;
struct DrawArguments;

struct DrawDispatch
{
    void* destructor;
    void (*begin)(DrawContext*, DrawArguments*);
    void (*render)(DrawContext*, DrawArguments*, uint32_t);
    void* end;
    void* reset;
    void (*query)(DrawContext*, uint32_t*, DrawArguments*, uint32_t);
};

struct DrawContext
{
    const DrawDispatch* dispatch;
};

struct DrawArguments
{
    DrawContext* context;
    void* state;
    const void* input;
    uint32_t flags;
    void* output;
    void* callback;
};

struct DrawProvider
{
    typedef DrawContext* (*GetContext)(DrawProvider*);
    const GetContext* dispatch;

    DrawContext* GetDrawContext()
    {
        return dispatch[0x78 / sizeof(void*)](this);
    }
};

struct DrawOwner
{
    typedef DrawProvider* (*GetProvider)(DrawOwner*);
    const GetProvider* dispatch;

    DrawProvider* GetDrawProvider()
    {
        return dispatch[0x1e8 / sizeof(void*)](this);
    }
};

struct DrawRequest
{
    const void* resource;
    DrawOwner* owner;
};

struct DrawOperation
{
    const void* vtable;
    void* resource;
    uint32_t queryKind;
    uint32_t drawMode;
    uint32_t* result;
};

void FUN_1423fd2a0(DrawOperation* operation, const DrawRequest& request, const void* input)
{
    DrawContext* context = request.owner->GetDrawProvider()->GetDrawContext();
    DrawArguments args;
    args.state = 0;
    args.input = input;
    args.flags = 0;
    args.output = 0;
    args.callback = 0;
    args.context = context;

    context->dispatch->begin(context, &args);
    args.context->dispatch->render(args.context, &args, operation->drawMode);
    if (operation->result)
    {
        uint32_t result;
        args.context->dispatch->query(args.context, &result, &args, operation->queryKind);
        *operation->result = result;
    }
}
}   // namespace f4m_1423fd2a0

// @f4 0x1423fd340
namespace f4m_1423fd340 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual Object3* vf61(Object*, void*);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual Object4* vf15();
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1(void*);
};

struct Object5
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    Object7* m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5(void*, void*, int);
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct StackObj20
{
    Object6* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
};


void FUN_1423fd340(Object5* apArg1, Object* apArg2, void* apArg3)
{
    StackObj20 tmp;
    int tmp2;
    Object3* result = (Object3*)(apArg2->m8->vf61(apArg2, apArg3));
    Object4* result2 = (Object4*)result->vf15();
    tmp.m10 = apArg3;
    tmp.m8 = 0;
    tmp.m18 = 0;
    tmp.m20 = 0;
    tmp.m28 = 0;
    tmp.m0 = (Object6*)result2;
    result2->vf1(&tmp);
    unsigned __int64 value11 = (unsigned __int64)apArg3;
    int value12 = apArg1->m14;
    if (apArg1->m14 < apArg1->m1c)
    {
        int value4 = apArg1->m14;
        int cur = value4;
        int cur2;
        do
        {
            tmp.m0->vf2(&tmp, cur);
            int value7 = apArg1->m10;
            cur2 = value7;
            while ((cur2) < apArg1->m18)
            {
                tmp.m0->vf5(&tmp2, &tmp, cur2);
                apArg1->m20->vf3(tmp2);
                cur2 = cur2 + 1;
            }
            cur = cur + 1;
        } while ((cur) < apArg1->m1c);
        value11 = cur2;
        value12 = cur;
    }
}
}   // namespace f4m_1423fd340

// @f4 0x1423fd420
namespace f4m_1423fd420 {
// src: PC_PDB_2019 0x1423fd420

struct Dims {
    int w;
    int h;
};

struct ImageInfo {
    uint8_t unk00[0x10];
    Dims* dims;
};

struct PixelCtx;

struct PixelAccessor {
    virtual void fn00();
    virtual void begin(PixelCtx* ctx);
    virtual void setRow(PixelCtx* ctx, int y);
    virtual void fn18();
    virtual void fn20();
    virtual void getPixel(uint32_t* out, PixelCtx* ctx, int x);
};

struct PixelCtx {
    PixelAccessor* acc;
    uint64_t p08;
    ImageInfo* info;
    uint32_t d18;
    uint32_t pad1c;
    uint64_t q20;
    uint64_t q28;
};

struct Surface {
    virtual void f00(); virtual void f08(); virtual void f10(); virtual void f18();
    virtual void f20(); virtual void f28(); virtual void f30(); virtual void f38();
    virtual void f40(); virtual void f48(); virtual void f50(); virtual void f58();
    virtual void f60(); virtual void f68(); virtual void f70();
    virtual PixelAccessor* createAccessor();
};

struct RenderTargetInner {
    virtual void f00(); virtual void f08(); virtual void f10(); virtual void f18();
    virtual void f20(); virtual void f28(); virtual void f30(); virtual void f38();
    virtual void f40(); virtual void f48(); virtual void f50(); virtual void f58();
    virtual void f60(); virtual void f68(); virtual void f70(); virtual void f78();
    virtual void f80(); virtual void f88(); virtual void f90(); virtual void f98();
    virtual void fa0(); virtual void fa8(); virtual void fb0(); virtual void fb8();
    virtual void fc0(); virtual void fc8(); virtual void fd0(); virtual void fd8();
    virtual void fe0(); virtual void fe8(); virtual void ff0(); virtual void ff8();
    virtual void f100(); virtual void f108(); virtual void f110(); virtual void f118();
    virtual void f120(); virtual void f128(); virtual void f130(); virtual void f138();
    virtual void f140(); virtual void f148(); virtual void f150(); virtual void f158();
    virtual void f160(); virtual void f168(); virtual void f170(); virtual void f178();
    virtual void f180(); virtual void f188(); virtual void f190(); virtual void f198();
    virtual void f1a0(); virtual void f1a8(); virtual void f1b0(); virtual void f1b8();
    virtual void f1c0(); virtual void f1c8(); virtual void f1d0(); virtual void f1d8();
    virtual void f1e0();
    virtual Surface* getSurface();
};

struct RenderTarget {
    uint8_t unk00[0x8];
    RenderTargetInner* inner;
};

struct Histogram {
    uint8_t unk00[0x10];
    int x0;
    int y0;
    int x1;
    int y1;
    uint32_t* bins;

    void compute(RenderTarget* rt, ImageInfo* info);
};

static inline int minInt(int a, int b) {
    return a < b ? a : b;
}

void Histogram::compute(RenderTarget* rt, ImageInfo* info) {
    PixelAccessor* acc = rt->inner->getSurface()->createAccessor();
    PixelCtx ctx;
    ctx.info = info;
    ctx.p08 = 0;
    ctx.d18 = 0;
    ctx.q20 = 0;
    ctx.q28 = 0;
    ctx.acc = acc;
    acc->begin(&ctx);

    int y = y0;
    if (y < 0) {
        y = 0;
    }
    for (; y < minInt(info->dims->h, y1); ++y) {
        ctx.acc->setRow(&ctx, y);
        int x = x0;
        if (x < 0) {
            x = 0;
        }
        for (; x < minInt(info->dims->w, x1); ++x) {
            uint32_t px;
            ctx.acc->getPixel(&px, &ctx, x);
            uint32_t p = px;
            bins[(p & 0xffU) + 0x200U]++;
            p >>= 8;
            bins[(p & 0xffU) + 0x100U]++;
            p >>= 8;
            bins[p & 0xffU]++;
            p >>= 8;
            bins[(p & 0xffU) + 0x300U]++;
        }
    }
}
}   // namespace f4m_1423fd420

// @f4 0x1423fd570
namespace f4m_1423fd570 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_SW.cpp, DICommand_HitTest::ExecuteSW
// src: PC_PDB_2019 0x1423fd570

namespace Scaleform { namespace Render {

typedef unsigned char UByte;
typedef int SInt32;
typedef unsigned int UInt32;
typedef size_t UPInt;

template<class T> struct Point
{
    T x, y;
    Point() {}
    Point(T x2, T y2) { x = x2; y = y2; }
    Point(const Point<T>& pt) { x = pt.x; y = pt.y; }
    const Point operator - (const Point& p) const { return Point(x - p.x, y - p.y); }
    Point& operator = (const Point& p) { x = p.x; y = p.y; return *this; }
};

template<class T> struct Size
{
    T Width, Height;
    Size() {}
    Size(T w, T h) : Width(w), Height(h) {}
    Size(const Size<T>& s) : Width(s.Width), Height(s.Height) {}
};
typedef Size<UInt32> ImageSize;

template<class T> struct Rect
{
    T x1, y1, x2, y2;
    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }
    Rect() { SetRect(0, 0, 0, 0); }
    Rect(const Rect<T>& rc) { SetRect(rc); }
    Rect(T l, T t, T r, T b) { SetRect(l, t, r, b); }
    Rect(const Size<UInt32>& sz) { SetRect(0, 0, (T)sz.Width, (T)sz.Height); }
    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    Point<T> TopLeft() const { return Point<T>(x1, y1); }
    Rect& Offset(T x, T y) { x1 += x; x2 += x; y1 += y; y2 += y; return *this; }
    Rect& Offset(const Point<T>& pt) { return Offset(pt.x, pt.y); }
    bool Intersects(const Rect& r) const
    {
        if ((y2 >= r.y1) && (r.y2 >= y1))
            if ((r.x2 >= x1) && (x2 >= r.x1))
                return 1;
        return 0;
    }
    bool IntersectRect(Rect* pdest, const Rect& r) const
    {
        if (!Intersects(r)) return 0;
        pdest->x1 = (x1 > r.x1) ? x1 : r.x1;
        pdest->x2 = (x2 > r.x2) ? r.x2 : x2;
        pdest->y1 = (y1 > r.y1) ? y1 : r.y1;
        pdest->y2 = (y2 > r.y2) ? r.y2 : y2;
        return 1;
    }
    const Rect operator + (const Point<T>& pt) const { return Rect(*this).Offset(pt); }
};

struct ImagePlane
{
    UInt32 Width, Height;
    UPInt  Pitch;
    UPInt  DataSize;
    UByte* pData;
    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
    ImageSize GetSize() const { return ImageSize(Width, Height); }
};

class ImageData
{
public:
    unsigned    Format;
    UInt32      Use;
    UByte       Flags;
    UByte       LevelCount;
    unsigned short RawPlaneCount;
    ImagePlane* pPlanes;
    void*       pPalette;
    ImagePlane  Plane0;

    ImageSize GetSize() const { return pPlanes[0].GetSize(); }
    UInt32 GetWidth() const { return pPlanes[0].Width; }
    UInt32 GetHeight() const { return pPlanes[0].Height; }
    void FUN_14213acf0(unsigned index, ImagePlane* plane) const;
};

class Color
{
public:
    union {
        struct { UByte Blue, Green, Red, Alpha; } Channels;
        UInt32 Raw;
    };
    Color() {}
    Color(UByte r, UByte g, UByte b, UByte a)
    {
        Channels.Red = r; Channels.Green = g; Channels.Blue = b; Channels.Alpha = a;
    }
    Color(const Color& c) : Raw(c.Raw) {}
    UByte GetAlpha() const { return Channels.Alpha; }
    UByte GetRed()   const { return Channels.Red; }
    UByte GetGreen() const { return Channels.Green; }
    UByte GetBlue()  const { return Channels.Blue; }
    void  SetAlpha(UByte a) { Channels.Alpha = a; }
    UInt32 ToColor32() const { return Raw; }
};

struct ImageSwizzlerContext;
class ImageSwizzler
{
public:
    virtual ~ImageSwizzler() { }
    virtual void Initialize(ImageSwizzlerContext&) { }
    virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned y);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, Color c);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, UInt32 c);
    virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x);
};

struct ImageSwizzlerContext
{
    ImageSwizzlerContext(ImageSwizzler& swizzler, ImageData* d) :
        Swizzler(swizzler), pCurrentScanline(0), pImage(d), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
    {
        Swizzler.Initialize(*this);
    }

    ImageSwizzler&  Swizzler;
    UByte*          pCurrentScanline;
    ImageData*      pImage;
    unsigned        CachedBlockY;
    const int*      CachedBlockLine;
    ImagePlane*     pPlane;

    void CacheScanline(unsigned y)                  { Swizzler.CacheScanline(*this, y); }
    void SetPixelInScanline(unsigned x, Color c)    { Swizzler.SetPixelInScanline(*this, x, c.ToColor32()); }
    void SetPixelInScanline(unsigned x, UInt32 c)   { Swizzler.SetPixelInScanline(*this, x, c); }
    Color GetPixelInScanline(unsigned x)            { return Swizzler.GetPixelInScanline(*this, x); }
    ImageSwizzlerContext& operator= (const ImageSwizzlerContext& other) { return *this; }
};

class TextureManager
{
public:
    virtual void t0();
    virtual void t1();
    virtual void t2();
    virtual void t3();
    virtual void t4();
    virtual void t5();
    virtual void t6();
    virtual void t7();
    virtual void t8();
    virtual void t9();
    virtual void t10();
    virtual void t11();
    virtual void t12();
    virtual void t13();
    virtual void t14();
    virtual ImageSwizzler& GetImageSwizzler();
};

class HAL
{
public:
    virtual void h0();
    virtual void h1();
    virtual void h2();
    virtual void h3();
    virtual void h4();
    virtual void h5();
    virtual void h6();
    virtual void h7();
    virtual void h8();
    virtual void h9();
    virtual void h10();
    virtual void h11();
    virtual void h12();
    virtual void h13();
    virtual void h14();
    virtual void h15();
    virtual void h16();
    virtual void h17();
    virtual void h18();
    virtual void h19();
    virtual void h20();
    virtual void h21();
    virtual void h22();
    virtual void h23();
    virtual void h24();
    virtual void h25();
    virtual void h26();
    virtual void h27();
    virtual void h28();
    virtual void h29();
    virtual void h30();
    virtual void h31();
    virtual void h32();
    virtual void h33();
    virtual void h34();
    virtual void h35();
    virtual void h36();
    virtual void h37();
    virtual void h38();
    virtual void h39();
    virtual void h40();
    virtual void h41();
    virtual void h42();
    virtual void h43();
    virtual void h44();
    virtual void h45();
    virtual void h46();
    virtual void h47();
    virtual void h48();
    virtual void h49();
    virtual void h50();
    virtual void h51();
    virtual void h52();
    virtual void h53();
    virtual void h54();
    virtual void h55();
    virtual void h56();
    virtual void h57();
    virtual void h58();
    virtual void h59();
    virtual void h60();
    virtual TextureManager* GetTextureManager();
};

struct DICommandContext
{
    void* pR2D;
    HAL*  pHAL;
};

__declspec(align(16)) struct Cxform
{
    float M[2][4];
};

namespace Alg
{
    template<typename T> inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
    template<typename T> inline const T Max(const T a, const T b) { return (b < a) ? a : b; }
    template<typename T> inline const T Clamp(const T v, const T minVal, const T maxVal)
    { return Max<T>(minVal, Min<T>(v, maxVal)); }
}


class Image
{
public:
    virtual ~Image();
    virtual void i1();
    virtual void i2();
    virtual void i3();
    virtual void i4();
    virtual ImageSize GetSize() const;
};

template<class C> class Ptr
{
public:
    C* pObject;
    C* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }
};

class DICommand_HitTest
{
public:
    virtual ~DICommand_HitTest();
    void*           pNextCmd;
    Ptr<Image>      SecondImage;
    Rect<SInt32>    SecondArea;
    Point<SInt32>   FirstPoint;
    Point<SInt32>   SecondPoint;
    UInt32          FirstThreshold;
    UInt32          SecondThreshold;
    bool*           Result;

    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;
};

void DICommand_HitTest::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
{
    if (!SecondImage)
    {
        ImageSwizzlerContext imgSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);

        Size<SInt32> compareDimensions = Size<SInt32>(
            Alg::Min<SInt32>(dest.GetSize().Width, SecondArea.Width()),
            Alg::Min<SInt32>(dest.GetSize().Height, SecondArea.Height()));

        for ( SInt32 y = Alg::Max<SInt32>(0, SecondArea.y1 - FirstPoint.y); y < SecondArea.y1 - FirstPoint.y + compareDimensions.Height; ++y )
        {
            if ( y < 0 || y >= (SInt32)dest.GetHeight())
                break;
            imgSwiz.CacheScanline(y);
            for ( SInt32 x = Alg::Max<SInt32>(0, SecondArea.x1 - FirstPoint.x); x < SecondArea.x1 - FirstPoint.x + compareDimensions.Width; ++x )
            {
                if (x < 0 || x >= (SInt32)dest.GetWidth())
                    break;
                Color c0 = imgSwiz.GetPixelInScanline(x);
                if ( c0.GetAlpha() < FirstThreshold )
                    continue;

                if (Result)
                    *Result = true;
                return;
            }
        }
    }
    else
    {
        ImageSwizzlerContext img0Swiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
        ImageSwizzlerContext img1Swiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), psrc[0]);

        Size<SInt32> compareDimensions = Size<SInt32>(
            Alg::Min(dest.GetSize().Width, SecondImage->GetSize().Width),
            Alg::Min(dest.GetSize().Height, SecondImage->GetSize().Height));

        for ( SInt32 y0 = Alg::Max<SInt32>(0, SecondPoint.y - FirstPoint.y); y0 < SecondPoint.y - FirstPoint.y + compareDimensions.Height; ++y0 )
        {
            SInt32 y1 = y0 - SecondPoint.y + FirstPoint.y;
            if ( y0 < 0 || y0 >= (SInt32)dest.GetHeight() ||
                y1 < 0 || y1 >= (SInt32)psrc[0]->GetHeight() )
                break;

            img0Swiz.CacheScanline(y0);
            img1Swiz.CacheScanline(y1);

            for ( SInt32 x0 = Alg::Max<SInt32>(0, SecondPoint.x - FirstPoint.x); x0 < SecondPoint.x - FirstPoint.x + compareDimensions.Width; ++x0 )
            {
                SInt32 x1 = x0 - SecondPoint.x + FirstPoint.x;
                if ( x0 < 0 || x0 >= (SInt32)dest.GetWidth() ||
                    x1 < 0 || x1 >= (SInt32)psrc[0]->GetWidth() )
                    break;
                Color c0 = img0Swiz.GetPixelInScanline(x0);
                if ( c0.GetAlpha() < FirstThreshold )
                    continue;
                Color c1 = img1Swiz.GetPixelInScanline(x1);
                if ( c1.GetAlpha() < SecondThreshold )
                    continue;

                if (Result)
                    *Result = true;
                return;
            }
        }
    }

    if (Result)
        *Result = false;
}

}}
}   // namespace f4m_1423fd570
