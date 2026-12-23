// src/f4staging/f4blk_1423f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1423fe250
namespace f4m_1423fe250 {
// src: PC_PDB_2019 0x1423fe250 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{

    namespace Alg
    {
        // src: PDB 1.10.155 (the library's two-type Lerp)
        template <typename Elem, typename Weight>
        inline Elem Lerp(Elem a, Elem b, Weight f)
        {
            return (Elem)((b - a) * f + a);
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (class template, members Width and Height)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(T width, T height) { SetSize(width, height); }
            Size(const Size<T>& sz) { SetSize(sz.Width, sz.Height); }

            void SetSize(T w, T h) { Width = w; Height = h; }

            template <class Conv>
            operator Size<Conv>() const { return Size<Conv>((Conv)Width, (Conv)Height); }

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (class template, members x and y)
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point<T>& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2) { x = x2; y = y2; }
            void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }
            const Point<T>& operator=(const Point<T>& pt)
            {
                SetPoint(pt);
                return *this;
            }
            const Point<T> operator-(const Point<T>& pt) const { return Point<T>(x - pt.x, y - pt.y); }

            T x;
            T y;
        };

        // src: PDB 1.10.155 (class template, members x1, y1, x2, y2)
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
            using RectData<T>::x1;
            using RectData<T>::y1;
            using RectData<T>::x2;
            using RectData<T>::y2;

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(const Rect<T>& rc) { SetRect(rc); }
            Rect(const Size<T>& sz) { SetRect(sz); }
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }
            Rect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl, sz); }

            void SetRect(T left, T top, T right, T bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }

            void SetRect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(const Size<T>& sz) { SetRect(0, 0, sz.Width, sz.Height); }
            void SetRect(T x, T y, const Size<T>& sz) { SetRect(x, y, x + sz.Width, y + sz.Height); }
            void SetRect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl.x, tl.y, sz); }

            const Rect<T>& operator=(const Rect<T>& r)
            {
                SetRect(r);
                return *this;
            }

            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }

            Point<T> TopLeft() const { return Point<T>(x1, y1); }
            Size<T> GetSize() const { return Size<T>(Width(), Height()); }

            Rect<T>& Offset(T dx, T dy)
            {
                x1 += dx;
                x2 += dx;
                y1 += dy;
                y2 += dy;
                return *this;
            }

            Rect<T>& Offset(const Point<T>& pt) { return Offset(pt.x, pt.y); }

            const Rect<T> operator+(const Point<T>& pt) const { return Rect<T>(*this).Offset(pt); }

            bool Intersects(const Rect<T>& r) const
            {
                if ((y2 >= r.y1) && (r.y2 >= y1))
                    if ((r.x2 >= x1) && (x2 >= r.x1))
                        return true;
                return false;
            }

            bool IntersectRect(Rect<T>* pdest, const Rect<T>& r) const
            {
                if (!Intersects(r))
                    return false;
                pdest->x1 = (x1 > r.x1) ? x1 : r.x1;
                pdest->x2 = (x2 > r.x2) ? r.x2 : x2;
                pdest->y1 = (y1 > r.y1) ? y1 : r.y1;
                pdest->y2 = (y2 > r.y2) ? r.y2 : y2;
                return true;
            }
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (struct, the plane of an image: width, height, pitch, data size, data)
        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            ImageSize GetSize() const { return ImageSize(Width, Height); }

            unsigned int Width, Height;
            size_t Pitch;
            size_t DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (class, member pPlanes; GetPlane)
        class ImageData
        {
        public:
            void GetPlane(unsigned int index, ImagePlane* pplane) const;
            ImageSize GetSize() const { return pPlanes[0].GetSize(); }

            unsigned char unknown000[0x10];
            ImagePlane* pPlanes;
            unsigned char unknown018[0x28];
        };

        // src: PDB 1.10.155 (class, the four channels of a colour and the raw word)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            union
            {
                Rgb32 Channels;
                unsigned int Raw;
            };

            Color() {}
            Color(const Color& c) { SetColor(c); }

            void SetColor(const Color& c) { Raw = c.Raw; }
            unsigned char GetRed() const { return Channels.Red; }
            unsigned char GetGreen() const { return Channels.Green; }
            unsigned char GetBlue() const { return Channels.Blue; }
            unsigned char GetAlpha() const { return Channels.Alpha; }
            void SetRed(unsigned char r) { Channels.Red = r; }
            void SetGreen(unsigned char g) { Channels.Green = g; }
            void SetBlue(unsigned char b) { Channels.Blue = b; }
            void SetAlpha(unsigned char a) { Channels.Alpha = a; }
            void SetRGB(unsigned char r, unsigned char g, unsigned char b)
            {
                SetRed(r);
                SetGreen(g);
                SetBlue(b);
            }
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                SetRGB(r, g, b);
                SetAlpha(a);
            }
            unsigned int ToColor32() const { return Raw; }

            Color(unsigned int raw32) { Raw = raw32; }
            void SetRGBFloat(float r, float g, float b)
            {
                SetRed((unsigned char)(r * 255));
                SetGreen((unsigned char)(g * 255));
                SetBlue((unsigned char)(b * 255));
            }
        };

        struct ImageSwizzlerContext;

        // src: PDB 1.10.155 (class, the swizzler's virtual interface)
        class ImageSwizzler
        {
        public:
            virtual ~ImageSwizzler() {}
            virtual void Initialize(ImageSwizzlerContext&) {}
            virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned int y);
            virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x, Color c);
            virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x, unsigned int c);
            virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x);
        };

        // src: PDB 1.10.155 (struct, the swizzler's working data)
        struct ImageSwizzlerContext
        {
            ImageSwizzlerContext(ImageSwizzler& swizzler, ImageData* d)
                : Swizzler(swizzler), pCurrentScanline(0), pImage(d), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
            {
                Swizzler.Initialize(*this);
            }

            ImageSwizzler& Swizzler;
            unsigned char* pCurrentScanline;
            ImageData* pImage;
            unsigned int CachedBlockY;
            const int* CachedBlockLine;
            ImagePlane* pPlane;

            void CacheScanline(unsigned int y) { Swizzler.CacheScanline(*this, y); }
            void SetPixelInScanline(unsigned int x, unsigned int c) { Swizzler.SetPixelInScanline(*this, x, c); }
            Color GetPixelInScanline(unsigned int x) { return Swizzler.GetPixelInScanline(*this, x); }

            ImageSwizzlerContext& operator=(const ImageSwizzlerContext& other) { return *this; }
        };

        // src: PDB 1.10.155 (class, the texture manager; GetImageSwizzler is its 16th virtual)
        class TextureManager
        {
        public:
            virtual void unknown000();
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
            virtual ImageSwizzler& GetImageSwizzler();
        };

        // src: PDB 1.10.155 (class, the renderer; GetTextureManager is its 64th virtual)
        class HAL
        {
        public:
            virtual void unknown000();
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
            virtual TextureManager* GetTextureManager();
        };

        // src: PDB 1.10.155 (struct, members pR2D and pHAL)
        struct DICommandContext
        {
            void* pR2D;
            HAL* pHAL;
        };

        // src: PDB 1.10.155 (class, member Transparent; the pointed-to image of a command)
        class DrawableImage
        {
        public:
            enum ChannelBits
            {
                Channel_Red = 1,
                Channel_Green = 2,
                Channel_Blue = 4,
                Channel_Alpha = 8
            };

            bool IsTransparent() const { return Transparent; }

            unsigned char unknown000[0x48];
            bool Transparent;
        };

        // src: PDB 1.10.155 (class template, the smart pointer; only the pointer and the dereference)
        template <class Obj>
        class Ptr
        {
        public:
            Obj* operator->() const { return pObject; }

            Obj* pObject;
        };

        // src: PDB 1.10.155 (class, base of the draw-image commands: the image they work on)
        class DICommand
        {
        public:
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };
        // src: PDB 1.10.155 (struct, the prime numbers one noise channel uses)
        struct NoisePrimeSet
        {
            unsigned int primes[4];
        };

        // The generator's table of eight prime sets (a static member of the generator in the library), written as a namespace-scope table.
        extern const NoisePrimeSet DAT_142f0f940[8];

        // src: PDB 1.10.155 (class, the noise generator: its prime set, InterpolatedNoise, SmoothNoise, Noise)
        class PerlinGenerator
        {
        public:
            PerlinGenerator(unsigned seed, unsigned channel) { PrimeSet = DAT_142f0f940[(seed * 173 + channel * 157) % 8]; }

            float InterpolatedNoise(float x, float y)
            {
                int integer_X = int(x);
                float fractional_X = x - integer_X;

                int integer_Y = int(y);
                float fractional_Y = y - integer_Y;

                float v1 = SmoothNoise(integer_X, integer_Y);
                float v2 = SmoothNoise(integer_X + 1, integer_Y);
                float v3 = SmoothNoise(integer_X, integer_Y + 1);
                float v4 = SmoothNoise(integer_X + 1, integer_Y + 1);

                float i1 = CosInterpolate(v1, v2, fractional_X);
                float i2 = CosInterpolate(v3, v4, fractional_X);

                return CosInterpolate(i1, i2, fractional_Y);
            }

        private:
            NoisePrimeSet PrimeSet;

            float Noise(int x, int y)
            {
                int n = x + y * PrimeSet.primes[0];
                n = (n << 13) ^ n;
                return (1.0f - ((n * (n * n * PrimeSet.primes[1] + PrimeSet.primes[2]) + PrimeSet.primes[3]) & 0x7fffffff) / 1073741824.0f);
            }

            float SmoothNoise(int x, int y)
            {
                float corners = (Noise(x - 1, y - 1) + Noise(x + 1, y - 1) + Noise(x - 1, y + 1) + Noise(x + 1, y + 1)) / 16;
                float sides = (Noise(x - 1, y) + Noise(x + 1, y) + Noise(x, y - 1) + Noise(x, y + 1)) / 8;
                float center = Noise(x, y) / 4;
                return corners + sides + center;
            }

            float CosInterpolate(float a, float b, float x)
            {
                float ft = x * 3.1415927f;
                float f = (1 - cos(ft)) * .5f;
                return a * (1 - f) + b * f;
            }
        };

        // src: PDB 1.10.155 (class, members FrequencyX, FrequencyY, NumOctaves, RandomSeed, ChannelMask, GrayScale, Offsets, OffsetCount)
        class DICommand_PerlinNoise : public DICommand
        {
        public:
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;

            float FrequencyX;
            float FrequencyY;
            unsigned int NumOctaves;
            unsigned int RandomSeed;
            unsigned int unknown020;
            unsigned int ChannelMask;
            bool GrayScale;
            float Offsets[32];
            unsigned int OffsetCount;
        };

        void DICommand_PerlinNoise::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData**) const
        {
            unsigned channelMask = ChannelMask;

            if (GrayScale)
            {
                channelMask &= ~(DrawableImage::Channel_Red | DrawableImage::Channel_Green | DrawableImage::Channel_Blue);
                channelMask |= DrawableImage::Channel_Red;
            }

            ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);

            for (unsigned y = 0; y < dest.GetSize().Height; ++y)
            {
                dstSwiz.CacheScanline(y);
                for (unsigned x = 0; x < dest.GetSize().Width; ++x)
                {
                    Color color(0xFF000000);
                    unsigned channelCount = pImage->IsTransparent() ? 4 : 3;
                    for (unsigned channel = 0; channel < channelCount; ++channel)
                    {
                        if ((channelMask & 1 << channel) == 0)
                            continue;
                        PerlinGenerator generator(RandomSeed, channel);

                        float freqX = 2.0f / FrequencyX;
                        float freqY = 2.0f / FrequencyY;
                        float amplitude = 1.0f;
                        float noise = 0.0f;
                        float fmax = 0.0f;
                        for (unsigned octave = 0; octave < NumOctaves; ++octave)
                        {
                            float xPos = x * freqX;
                            float yPos = y * freqY;
                            if (octave < OffsetCount)
                            {
                                xPos += Offsets[octave * 2 + 0];
                                yPos += Offsets[octave * 2 + 1];
                            }
                            noise += (1.0f + generator.InterpolatedNoise(xPos, yPos)) * 0.5f * amplitude;
                            freqX *= 2.0f;
                            freqY *= 2.0f;
                            fmax += amplitude;
                            amplitude /= 2.0f;
                        }
                        noise /= fmax;

                        if (GrayScale && channel != 3)
                        {
                            color.SetRGBFloat(noise, noise, noise);
                        }
                        else
                        {
                            switch (channel)
                            {
                            default:
                            case 0: color.SetRed((unsigned char)(255 * noise)); break;
                            case 1: color.SetGreen((unsigned char)(255 * noise)); break;
                            case 2: color.SetBlue((unsigned char)(255 * noise)); break;
                            case 3: color.SetAlpha((unsigned char)(255 * noise)); break;
                            }
                        }
                    }

                    if (!pImage->IsTransparent())
                        color.SetAlpha(255);

                    dstSwiz.SetPixelInScanline(x, color.ToColor32());
                }
            }
        }
    }
}
}   // namespace f4m_1423fe250

// @f4 0x1423fe630
namespace f4m_1423fe630 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_SW.cpp, DICommand_PixelDissolve::ExecuteSW
// src: PC_PDB_2019 0x1423fe630

extern const unsigned DAT_142f0f9c0[];

namespace Scaleform { namespace Render {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned char UByte;

namespace Alg { template<class T> inline T Min(T a, T b) { return (a < b) ? a : b; } }

template<class T> class Size
{
public:
    T Width, Height;
    Size() : Width(0), Height(0) {}
    Size(T w, T h) : Width(w), Height(h) {}
    inline T Area() const { return Width * Height; }
};

template<class T> struct Point { T x, y; };

template<class T> class Rect
{
public:
    T x1, y1, x2, y2;
    Rect() { x1 = 0; y1 = 0; x2 = 0; y2 = 0; }
    Rect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    Rect(const Size<T>& s) { x1 = 0; y1 = 0; x2 = s.Width; y2 = s.Height; }
    Rect(const Rect& rc) { x1 = rc.x1; y1 = rc.y1; x2 = rc.x2; y2 = rc.y2; }
    Rect& operator=(const Rect& rc) { x1 = rc.x1; y1 = rc.y1; x2 = rc.x2; y2 = rc.y2; return *this; }
    inline T Width() const { return x2 - x1; }
    inline T Height() const { return y2 - y1; }
    inline T Area() const { return Width() * Height(); }
    inline bool Intersects(const Rect& r) const
    {
        if ((y2 >= r.y1) && (r.y2 >= y1))
            if ((r.x2 >= x1) && (x2 >= r.x1))
                return 1;
        return 0;
    }
    inline bool IntersectRect(Rect* pdest, const Rect& r) const
    {
        if (!Intersects(r)) return 0;
        pdest->x1 = (x1 > r.x1) ? x1 : r.x1;
        pdest->x2 = (x2 > r.x2) ? r.x2 : x2;
        pdest->y1 = (y1 > r.y1) ? y1 : r.y1;
        pdest->y2 = (y2 > r.y2) ? r.y2 : y2;
        return 1;
    }
};

class Color
{
public:
    UInt32 Raw;
    Color() : Raw(0) {}
    Color(const Color& c) : Raw(c.Raw) {}
    inline UInt32 ToColor32() const { return Raw; }
};

struct ImagePlane
{
    unsigned Width, Height;
};

class ImageData
{
public:
    char        pad0[16];
    ImagePlane* pPlanes;
    inline Size<SInt32> GetSize() const { return Size<SInt32>(pPlanes[0].Width, pPlanes[0].Height); }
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
    ImageSwizzlerContext& operator=(const struct ImageSwizzlerContext& other) { return *this; }
};

class TextureManager
{
public:
    virtual ~TextureManager();
    virtual void TMSlot1();
    virtual void TMSlot2();
    virtual void TMSlot3();
    virtual void TMSlot4();
    virtual void TMSlot5();
    virtual void TMSlot6();
    virtual void TMSlot7();
    virtual void TMSlot8();
    virtual void TMSlot9();
    virtual void TMSlot10();
    virtual void TMSlot11();
    virtual void TMSlot12();
    virtual void TMSlot13();
    virtual void TMSlot14();
    virtual ImageSwizzler& GetImageSwizzler();
};

class HAL
{
public:
    virtual ~HAL();
    virtual void HALSlot1();
    virtual void HALSlot2();
    virtual void HALSlot3();
    virtual void HALSlot4();
    virtual void HALSlot5();
    virtual void HALSlot6();
    virtual void HALSlot7();
    virtual void HALSlot8();
    virtual void HALSlot9();
    virtual void HALSlot10();
    virtual void HALSlot11();
    virtual void HALSlot12();
    virtual void HALSlot13();
    virtual void HALSlot14();
    virtual void HALSlot15();
    virtual void HALSlot16();
    virtual void HALSlot17();
    virtual void HALSlot18();
    virtual void HALSlot19();
    virtual void HALSlot20();
    virtual void HALSlot21();
    virtual void HALSlot22();
    virtual void HALSlot23();
    virtual void HALSlot24();
    virtual void HALSlot25();
    virtual void HALSlot26();
    virtual void HALSlot27();
    virtual void HALSlot28();
    virtual void HALSlot29();
    virtual void HALSlot30();
    virtual void HALSlot31();
    virtual void HALSlot32();
    virtual void HALSlot33();
    virtual void HALSlot34();
    virtual void HALSlot35();
    virtual void HALSlot36();
    virtual void HALSlot37();
    virtual void HALSlot38();
    virtual void HALSlot39();
    virtual void HALSlot40();
    virtual void HALSlot41();
    virtual void HALSlot42();
    virtual void HALSlot43();
    virtual void HALSlot44();
    virtual void HALSlot45();
    virtual void HALSlot46();
    virtual void HALSlot47();
    virtual void HALSlot48();
    virtual void HALSlot49();
    virtual void HALSlot50();
    virtual void HALSlot51();
    virtual void HALSlot52();
    virtual void HALSlot53();
    virtual void HALSlot54();
    virtual void HALSlot55();
    virtual void HALSlot56();
    virtual void HALSlot57();
    virtual void HALSlot58();
    virtual void HALSlot59();
    virtual void HALSlot60();
    virtual TextureManager* GetTextureManager() const;
};

struct Renderer2D;
struct DICommandContext
{
    Renderer2D* pR2D;
    HAL*        pHAL;
};

class LFSR
{
private:
    unsigned MaximumOutput;
    unsigned FeedbackIndex;
public:
    LFSR(unsigned maximum) : MaximumOutput(maximum)
    {
        FeedbackIndex = 0;
        while (MaximumOutput > (unsigned)(1<<FeedbackIndex))
            FeedbackIndex++;
    }
    unsigned Next(int lfsr)
    {
        do
        {
            lfsr = (lfsr >> 1) ^ (-(lfsr & 1) & DAT_142f0f9c0[FeedbackIndex]);
        } while ((unsigned)lfsr > MaximumOutput);
        return (unsigned)lfsr;
    }
};

class DrawableImage;

class DICommand
{
public:
    virtual ~DICommand();
    DrawableImage* pImage;
};

struct DICommand_PixelDissolve : public DICommand
{
    DrawableImage*   pSource;
    Rect<SInt32>     SourceRect;
    Point<SInt32>    DestPoint;
    unsigned         RandomSeed;
    unsigned         NumPixels;
    Color            Fill;
    mutable unsigned* Result;

    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;
};

// src: PC_PDB_2019 0x1423fe630
void DICommand_PixelDissolve::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
{
    ImageSwizzlerContext destSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);

    if (pImage == pSource)
    {
        Rect<SInt32> dstImageRect = Rect<SInt32>(dest.GetSize());
        Rect<SInt32> clippedRect;
        if (!dstImageRect.IntersectRect(&clippedRect, SourceRect))
        {
            Result = 0;
            return;
        }
        LFSR pixelGen(clippedRect.Area());

        unsigned pixelIndex = RandomSeed;
        for (unsigned i = 0; i < NumPixels; ++i)
        {
            pixelIndex = pixelGen.Next(pixelIndex);
            destSwiz.CacheScanline((pixelIndex-1)/clippedRect.Width());
            destSwiz.SetPixelInScanline((pixelIndex-1)%clippedRect.Width(), Fill.ToColor32());
        }
        if (Result)
            *Result = pixelIndex;
    }
    else
    {
        ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), psrc[0]);

        Rect<SInt32> dstImageRect = Rect<SInt32>(DestPoint.x, DestPoint.y,
            dest.GetSize().Width-DestPoint.x, dest.GetSize().Height-DestPoint.y);
        if (dstImageRect.Width() <= 0 || dstImageRect.Height() <= 0)
        {
            Result = 0;
            return;
        }
        Rect<SInt32> srcClippedRect;
        if (!SourceRect.IntersectRect(&srcClippedRect, Rect<SInt32>(psrc[0]->GetSize())))
        {
            Result = 0;
            return;
        }
        Size<SInt32> dimensions(
            Alg::Min(srcClippedRect.Width(), dstImageRect.Width()),
            Alg::Min(srcClippedRect.Height(), dstImageRect.Height()));

        LFSR pixelGen(dimensions.Area());
        unsigned pixelIndex = RandomSeed;
        for (unsigned i = 0; i < NumPixels; ++i)
        {
            pixelIndex = pixelGen.Next(pixelIndex);
            srcSwiz.CacheScanline(SourceRect.y1 + (pixelIndex-1)/dimensions.Width);
            Color color = srcSwiz.GetPixelInScanline(SourceRect.x1 + (pixelIndex-1)%dimensions.Width);
            destSwiz.CacheScanline(DestPoint.y + (pixelIndex-1)/dimensions.Width);
            destSwiz.SetPixelInScanline(DestPoint.x + (pixelIndex-1)%dimensions.Width, color.ToColor32());
        }
        if (Result)
            *Result = pixelIndex;
    }
}

}}
}   // namespace f4m_1423fe630

// @f4 0x1423fec40
namespace f4m_1423fec40 {
struct CallContext;

// The result object: the used slots are 0x08, 0x10, 0x18, 0x28 and 0x78.  src: reasoned name
class ProviderResult
{
public:
    virtual void Unknown00();
    virtual void SetContext(CallContext* pContext);                                 // 0x08
    virtual void SetMode(CallContext* pContext, uint32_t uiValue);                  // 0x10
    virtual void Apply(CallContext* pContext, uint32_t uiValue, uint32_t uiFlags);  // 0x18
    virtual void Unused04();                                                        // 0x20
    virtual void Query(uint32_t* pOut, CallContext* pContext, uint32_t uiValue);    // 0x28
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual ProviderResult* GetInner();                                             // 0x78
};

// The provider the request holds at +0x08.  src: reasoned name
class Provider
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual ProviderResult* CreateResult();  // 0x1E8
};

// The request handed to the initialiser.  src: reasoned name
struct ProviderRequest
{
    uint8_t m_uiUnk000[0x08];
    Provider* m_pProvider;  // 0x08
};

// The per-call context block the result's methods receive.  src: reasoned name
struct CallContext
{
    ProviderResult* m_pObject;  // 0x00
    void* m_pUnk08;             // 0x08
    void* m_pArg;               // 0x10
    uint32_t m_uiUnk18;         // 0x18
    void* m_pUnk20;             // 0x20
    void* m_pUnk28;             // 0x28
};

// The object this initialiser fills in.  src: reasoned name
struct Holder
{
    uint8_t m_uiUnk000[0x10];
    uint32_t m_uiValue10;  // 0x10
    uint32_t m_uiValue14;  // 0x14
    uint32_t m_uiValue18;  // 0x18
    bool m_bFlag1C;        // 0x1C
    uint8_t m_uiUnk1D[0x1E0 - 0x1D];
    uint8_t m_uiBlock1E0[0x20];  // 0x1E0

    void Init(ProviderRequest* pRequest, void* pArg);
};

// Builds the result through the request's provider and drives it with the context.
// src: reasoned name
void Holder::Init(ProviderRequest* pRequest, void* pArg)
{
    CallContext kContext;
    kContext.m_pObject = pRequest->m_pProvider->CreateResult()->GetInner();
    kContext.m_pUnk08 = NULL;
    kContext.m_pArg = pArg;
    kContext.m_uiUnk18 = 0;
    kContext.m_pUnk20 = NULL;
    kContext.m_pUnk28 = NULL;

    kContext.m_pObject->SetContext(&kContext);
    kContext.m_pObject->SetMode(&kContext, m_uiValue14);

    uint32_t uiFlags = m_uiValue18;
    if (!m_bFlag1C)
    {
        uint32_t uiOther;
        kContext.m_pObject->Query(&uiOther, &kContext, m_uiValue10);
        *(uint8_t*)((char*)&uiFlags + 3) = *(uint8_t*)((char*)&uiOther + 3);
    }
    kContext.m_pObject->Apply(&kContext, m_uiValue10, uiFlags);
}
}   // namespace f4m_1423fec40

// @f4 0x1423fed00
namespace f4m_1423fed00 {
struct PixelAccess;

// Writes pixels into a surface; every call gets the access state.
struct PixelWriter {
    virtual void v00();
    virtual void Begin(PixelAccess* access);
    virtual void SetRow(PixelAccess* access, int y);
    virtual void SetPixel(PixelAccess* access, int x, uint32_t color);
};

struct PixelAccess {
    PixelWriter* writer;
    void* data;
    void* image;
    int pitch;
    void* row;
    void* extra;
};

struct Format {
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
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual PixelWriter* GetWriter();
};

// Only slot 0x1e8 / 8 = 61 is used: it returns the pixel format.
struct ImageObject {
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
    virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
    virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
    virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
    virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0();
    virtual Format* GetFormat();
};

struct ImageHolder {
    void* vtable;
    ImageObject* image;
};

// A source of colours read one after another.
struct ColorSource {
    virtual void v00();
    virtual size_t GetCount();
    virtual uint32_t Next();
};

struct RegionFill {
    uint8_t pad[0x10];
    int left;
    int top;
    int right;
    int bottom;
    ColorSource* source;
    bool* result;
};

// Fills the rectangle [left,right) x [top,bottom) of the image row by row with colours from the source; the result
// flag is cleared when the source runs out before the rectangle is full and set otherwise.
void FUN_1423fed00(RegionFill* fill, ImageHolder* holder, void* image)
{
    PixelAccess access;
    access.writer = holder->image->GetFormat()->GetWriter();
    access.data = 0;
    access.image = image;
    access.pitch = 0;
    access.row = 0;
    access.extra = 0;
    access.writer->Begin(&access);
    uint32_t index = 0;
    for (int y = fill->top; y < fill->bottom; ++y) {
        access.writer->SetRow(&access, y);
        for (int x = fill->left; x < fill->right; ++x) {
            if (index >= fill->source->GetCount()) {
                if (fill->result)
                    *fill->result = false;
                return;
            }
            uint32_t color = fill->source->Next();
            access.writer->SetPixel(&access, x, color);
            ++index;
        }
    }
    if (fill->result)
        *fill->result = true;
}
}   // namespace f4m_1423fed00
