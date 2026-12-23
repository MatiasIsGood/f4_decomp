// src/f4staging/f4blk_1423f0000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423fb1a0
namespace f4m_1423fb1a0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_HW.cpp, DICommand_Scroll::ExecuteHWCopyAction
// src: PC_PDB_2019 0x1423fb1a0

namespace Scaleform { namespace Render {

typedef int SInt32;
typedef unsigned int UInt32;

template<class T> struct Size
{
    T Width, Height;
    Size() {}
    explicit Size(T val) { Width = val; Height = val; }
    Size(T w, T h) { Width = w; Height = h; }
    Size(const Size<T>& sz) { Width = sz.Width; Height = sz.Height; }
    template<class S> operator Size<S>() const { return Size<S>((S)Width, (S)Height); }
    const Size<T>& operator = (const Size<T>& sz) { Width = sz.Width; Height = sz.Height; return *this; }
    const Size<T> operator - (const Size<T>& sz) const { return Size<T>(Width - sz.Width, Height - sz.Height); }
    const Size<T> operator / (const Size<T>& sz) const { return Size<T>(Width / sz.Width, Height / sz.Height); }
    const Size<T> operator / (T value) const { return Size<T>(Width / value, Height / value); }
};

template<class T> struct Rect
{
    T x1, y1, x2, y2;
    Size<T> GetSize() const { return Size<T>(x2 - x1, y2 - y1); }
};

template<class T> struct Point { T x, y; };

template<class T> class Matrix2x4Data { public: static const unsigned Rows = 2; T M[Rows][4]; };
template<> class Matrix2x4Data<float> { public: static const unsigned Rows = 2; __declspec(align(16)) float M[Rows][4]; };

template<class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    using Matrix2x4Data<T>::M;

    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7) { SetMatrix(v0, v1, v2, v3, v4, v5, v6, v7); }

    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    void SetMatrix(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
    {
        M[0][0] = v0; M[0][1] = v1; M[0][2] = v2; M[0][3] = v3;
        M[1][0] = v4; M[1][1] = v5; M[1][2] = v6; M[1][3] = v7;
    }
    void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
    const Matrix2x4& operator = (const Matrix2x4& m) { SetMatrix(m); return *this; }

    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }
    Matrix2x4& AppendScaling(T sx, T sy)
    {
        M[0][0] *= sx; M[0][1] *= sx; M[0][2] *= sx; M[0][3] *= sx;
        M[1][0] *= sy; M[1][1] *= sy; M[1][2] *= sy; M[1][3] *= sy;
        return *this;
    }
    Matrix2x4& AppendScaling(Size<T> scale) { return AppendScaling(scale.Width, scale.Height); }
    Matrix2x4& AppendTranslation(T dx, T dy) { M[0][3] += dx; M[1][3] += dy; return *this; }

    static Matrix2x4 Translation(T dx, T dy)
    { return Matrix2x4<T>(1.0, 0.0, 0.0, dx, 0.0, 1.0, 0.0, dy); }
    static Matrix2x4 Scaling(T sx, T sy)
    { return Matrix2x4<T>(sx, 0.0, 0.0, 0.0, 0.0, sy, 0.0, 0.0); }

    friend const Matrix2x4 operator * (const Matrix2x4& m1, const Matrix2x4& m2)
    { return Matrix2x4<T>(m1).Prepend(m2); }
};
typedef Matrix2x4<float> Matrix2F;

class Texture;

enum BlendMode { Blend_Overwrite = 15, Blend_OverwriteAll = 16 };

class HAL
{
public:
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6(); virtual void h7(); virtual void h8(); virtual void h9();
    virtual void h10(); virtual void h11(); virtual void h12(); virtual void h13(); virtual void h14();
    virtual void h15(); virtual void h16(); virtual void h17(); virtual void h18(); virtual void h19();
    virtual void h20(); virtual void h21(); virtual void h22(); virtual void h23(); virtual void h24();
    virtual void h25(); virtual void h26(); virtual void h27(); virtual void h28(); virtual void h29();
    virtual void h30(); virtual void h31(); virtual void h32(); virtual void h33(); virtual void h34();
    virtual void h35(); virtual void h36(); virtual void h37(); virtual void h38(); virtual void h39();
    virtual void h40(); virtual void h41(); virtual void h42(); virtual void h43(); virtual void h44();
    virtual void h45(); virtual void h46(); virtual void h47(); virtual void h48(); virtual void h49();
    virtual void h50(); virtual void h51(); virtual void h52(); virtual void h53(); virtual void h54();
    virtual void h55(); virtual void h56(); virtual void h57();
    virtual void DrawableCopyback(Texture* tex, const Matrix2F& mvp, const Matrix2F& texgen, unsigned channelMask = 0xFFFFFFFF);
    virtual void h59(); virtual void h60(); virtual void h61(); virtual void h62(); virtual void h63();
    virtual void h64(); virtual void h65(); virtual void h66(); virtual void h67(); virtual void h68();
    virtual void h69(); virtual void h70();
    virtual float GetViewportScaling() const;
    void applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc);
};

struct DICommandContext
{
    void* pR2D;
    HAL*  pHAL;
};

class DrawableImage
{
public:
    char pad[0x48];
    bool IsTransparent() const { return Transparent; }
private:
    bool Transparent;
};

struct DICommand_Scroll
{
    virtual ~DICommand_Scroll();
    DrawableImage*  pImage;
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** tex, const Matrix2F* texgen) const;
};

void DICommand_Scroll::ExecuteHWCopyAction(DICommandContext& context, Texture** tex, const Matrix2F* texgen) const
{
    Matrix2F mvp = Matrix2F::Scaling(2, context.pHAL->GetViewportScaling() * 2) * Matrix2F::Translation(-0.5f, -0.5f);
    context.pHAL->applyBlendMode(pImage->IsTransparent() ? Blend_OverwriteAll : Blend_Overwrite, true, true);
    context.pHAL->DrawableCopyback(tex[0], mvp, texgen[1]);
}

}}
}   // namespace f4m_1423fb1a0

// @f4 0x1423fbad0
namespace f4m_1423fbad0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_SW.cpp, DICommand_ColorTransform::ExecuteSW
// src: PC_PDB_2019 0x1423fbad0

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
};
typedef Size<UInt32> ImageSize;

template<class T> struct Rect
{
    T x1, y1, x2, y2;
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
    ImageSize GetSize() const { ImageSize s = { Width, Height }; return s; }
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

class DrawableImage
{
public:
    char pad[0x48];
    bool Transparent;
    bool IsTransparent() const { return Transparent; }
};

struct DICommand_ColorTransform
{
    virtual ~DICommand_ColorTransform();
    DrawableImage*  pImage;
    DrawableImage*  pSource;
    Rect<SInt32>    SourceRect;
    Point<SInt32>   DestPoint;
    Cxform          Cx;

    bool CalculateDestClippedRect(const ImageSize& srcSize, const ImageSize& destSize, const Rect<SInt32>& srcRect,
                                  Rect<SInt32>& dstClippedRect, Point<SInt32>& delta) const
    {
        delta = DestPoint - srcRect.TopLeft();

        Rect<SInt32> srcImageRect(srcSize);
        Rect<SInt32> dstImageRect(destSize);
        Rect<SInt32> srcClippedRect;

        if (!srcImageRect.IntersectRect(&srcClippedRect, srcRect))
            return false;
        if (!(srcClippedRect + delta).IntersectRect(&dstClippedRect, dstImageRect))
            return false;
        return true;
    }
    bool CalculateDestClippedRect(const ImageData& src, const ImageData& dest, const Rect<SInt32>& srcRect,
                                  Rect<SInt32>& dstClippedRect, Point<SInt32>& delta) const
    {
        return CalculateDestClippedRect(src.GetSize(), dest.GetSize(), srcRect, dstClippedRect, delta);
    }

    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;
};

void DICommand_ColorTransform::ExecuteSW(DICommandContext& context,
                                         ImageData& dest,
                                         ImageData** psrc) const
{
    const ImageData& src = *psrc[0];
    ImagePlane d, s;
    dest.FUN_14213acf0(0, &d);
    src.FUN_14213acf0(0, &s);

    Point<SInt32> delta;
    Rect<SInt32> dstClippedRect;

    if (!CalculateDestClippedRect(src, dest, SourceRect, dstClippedRect, delta))
    {
        return;
    }

    Cxform cx = Cx;
    if (!pImage->IsTransparent())
    {
        float falpha = cx.M[0][3] + cx.M[1][3];
        for (int i = 0; i < 3; ++i)
        {
            cx.M[0][i] *= falpha;
            cx.M[1][i] *= falpha;
        }
        cx.M[0][3] = 1.0f;
        cx.M[1][3] = 0.0f;
    }

    ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
    ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[0]));

    SInt32 x, y;
    for (y = dstClippedRect.y1; y < dstClippedRect.y2; y++)
    {
        dstSwiz.CacheScanline(y);
        srcSwiz.CacheScanline(y - delta.y);

        for (x = dstClippedRect.x1; x < dstClippedRect.x2; x++)
        {
            Color sCol = srcSwiz.GetPixelInScanline(x - delta.x);

            if (!pSource->IsTransparent())
                sCol.SetAlpha(255);

            float rgbaM[4] = { ((float)sCol.GetRed()   / 255.0f) * cx.M[0][0],
                               ((float)sCol.GetGreen() / 255.0f) * cx.M[0][1],
                               ((float)sCol.GetBlue()  / 255.0f) * cx.M[0][2],
                               ((float)sCol.GetAlpha() / 255.0f) * cx.M[0][3] };
            Color  dCol(
                (UByte)Alg::Clamp<float>((rgbaM[0] + cx.M[1][0]) * 256.0f, 0, 255),
                (UByte)Alg::Clamp<float>((rgbaM[1] + cx.M[1][1]) * 256.0f, 0, 255),
                (UByte)Alg::Clamp<float>((rgbaM[2] + cx.M[1][2]) * 256.0f, 0, 255),
                (UByte)Alg::Clamp<float>((rgbaM[3] + cx.M[1][3]) * 256.0f, 0, 255));

            if (!pImage->IsTransparent())
                dCol.SetAlpha(255);

            dstSwiz.SetPixelInScanline(x, dCol.ToColor32());
        }
    }
}

}}
}   // namespace f4m_1423fbad0
