// src/f4staging/f4blk_1423f0000_c_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423fc2a0
namespace f4m_1423fc2a0 {
// src: PC_PDB_2019 0x1423fc2a0 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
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

            void SetRect(T left, T top, T right, T bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }

            void SetRect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(const Size<T>& sz) { SetRect(0, 0, sz.Width, sz.Height); }

            const Rect<T>& operator=(const Rect<T>& r)
            {
                SetRect(r);
                return *this;
            }

            Point<T> TopLeft() const { return Point<T>(x1, y1); }

            Rect<T>& Offset(T dx, T dy)
            {
                x1 += dx;
                y1 += dy;
                x2 += dx;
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

        typedef Size<unsigned int> ImageSize;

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

        // The library's channel table has no name in the shared map.
        extern unsigned char DAT_1438a2390[9];

        // src: PDB 1.10.155 (the library's channel-to-index mapping, inlined here)
        inline unsigned char MapChannelIndex(DrawableImage::ChannelBits channel)
        {
            if (channel <= DrawableImage::Channel_Alpha)
                return DAT_1438a2390[channel];
            return 0xFF;
        }

        // src: PDB 1.10.155 (class, members pSource, SourceRect, DestPoint; CalculateDestClippedRect)
        class DICommand_SourceRect : public DICommand
        {
        public:
            bool CalculateDestClippedRect(const ImageData& src, const ImageData& dest, const Rect<int>& srcRect,
                                          Rect<int>& dstClippedRect, Point<int>& delta) const
            {
                return CalculateDestClippedRect(src.GetSize(), dest.GetSize(), srcRect, dstClippedRect, delta);
            }

            bool CalculateDestClippedRect(const ImageSize& srcSize, const ImageSize& destSize, const Rect<int>& srcRect,
                                          Rect<int>& dstClippedRect, Point<int>& delta) const
            {
                delta = DestPoint - srcRect.TopLeft();

                Rect<int> srcImageRect(srcSize);
                Rect<int> dstImageRect(destSize);
                Rect<int> srcClippedRect;

                if (!srcImageRect.IntersectRect(&srcClippedRect, srcRect))
                    return false;
                if (!(srcClippedRect + delta).IntersectRect(&dstClippedRect, dstImageRect))
                    return false;
                return true;
            }

            Ptr<DrawableImage> pSource;
            Rect<int> SourceRect;
            Point<int> DestPoint;
        };

        // src: PDB 1.10.155 (class, base DICommand_SourceRect, members SourceChannel and DestChannel)
        class DICommand_CopyChannel : public DICommand_SourceRect
        {
        public:
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;

            DrawableImage::ChannelBits SourceChannel;
            DrawableImage::ChannelBits DestChannel;
        };

        void DICommand_CopyChannel::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
        {
            const ImageData& src = *psrc[0];
            ImagePlane d, s;
            dest.GetPlane(0, &d);
            src.GetPlane(0, &s);

            Point<int> delta;
            Rect<int> dstClippedRect;

            if (!CalculateDestClippedRect(src, dest, SourceRect, dstClippedRect, delta))
            {
                return;
            }

            int x, y;
            unsigned char sCI = MapChannelIndex(SourceChannel);
            unsigned char dCI = MapChannelIndex(DestChannel);

            if ((sCI == 0xFF) || (dCI == 0xFF))
                return;

            ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
            ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[0]));

            for (y = dstClippedRect.y1; y < dstClippedRect.y2; y++)
            {
                dstSwiz.CacheScanline(y);
                srcSwiz.CacheScanline(y - delta.y);

                for (x = dstClippedRect.x1; x < dstClippedRect.x2; x++)
                {
                    Color dCol = dstSwiz.GetPixelInScanline(x);
                    Color sCol = srcSwiz.GetPixelInScanline(x - delta.x);

                    unsigned char dChannels[4] = { dCol.GetRed(), dCol.GetGreen(), dCol.GetBlue(), dCol.GetAlpha() };
                    unsigned char sChannels[4] = { sCol.GetRed(), sCol.GetGreen(), sCol.GetBlue(), sCol.GetAlpha() };

                    if (!pSource->IsTransparent())
                        sChannels[3] = 255;

                    dChannels[dCI] = sChannels[sCI];

                    if (!pImage->IsTransparent())
                        dChannels[3] = 255;

                    dCol.SetRGBA(dChannels[0], dChannels[1], dChannels[2], dChannels[3]);

                    dstSwiz.SetPixelInScanline(x, dCol.ToColor32());
                }
            }
        }
    }
}
}   // namespace f4m_1423fc2a0

// @f4 0x1423fc650
namespace f4m_1423fc650 {
// src: PC_PDB_2019 0x1423fc650 (function name, parameter names)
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

            static Color Blend(Color c1, Color c2, float factor);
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

        // src: PDB 1.10.155 (class, members pSource, SourceRect, DestPoint; CalculateDestClippedRect)
        class DICommand_SourceRect : public DICommand
        {
        public:
            bool CalculateDestClippedRect(const ImageData& src, const ImageData& dest, const Rect<long>& srcRect,
                                          Rect<long>& dstClippedRect, Point<long>& delta) const
            {
                return CalculateDestClippedRect(src.GetSize(), dest.GetSize(), srcRect, dstClippedRect, delta);
            }

            bool CalculateDestClippedRect(const ImageSize& srcSize, const ImageSize& destSize, const Rect<long>& srcRect,
                                          Rect<long>& dstClippedRect, Point<long>& delta) const
            {
                delta = DestPoint - srcRect.TopLeft();

                Rect<long> srcImageRect(srcSize);
                Rect<long> dstImageRect(destSize);
                Rect<long> srcClippedRect;

                if (!srcImageRect.IntersectRect(&srcClippedRect, srcRect))
                    return false;
                if (!(srcClippedRect + delta).IntersectRect(&dstClippedRect, dstImageRect))
                    return false;
                return true;
            }

            Ptr<DrawableImage> pSource;
            Rect<long> SourceRect;
            Point<long> DestPoint;
        };

        // src: PDB 1.10.155 (class, members pAlphaSource, AlphaPoint and MergeAlpha)
        class DICommand_CopyPixels : public DICommand_SourceRect
        {
        public:
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;

            Ptr<DrawableImage> pAlphaSource;
            Point<long> AlphaPoint;
            bool MergeAlpha;
        };

        void DICommand_CopyPixels::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
        {
            ImageData& src = *psrc[0];

            Rect<long> dstClippedRect;
            Point<long> delta, deltaAlpha;
            if (!CalculateDestClippedRect(src, dest, SourceRect, dstClippedRect, delta))
                return;

            bool alphaImage = pAlphaSource.pObject != 0;
            ImageData& alphaSrc = alphaImage ? *psrc[1] : *psrc[0];
            int x, y;
            if (alphaImage)
            {
                if (!CalculateDestClippedRect(alphaSrc, dest, Rect<long>(AlphaPoint, SourceRect.GetSize()), dstClippedRect, deltaAlpha))
                    return;
            }
            else
            {
                deltaAlpha = delta;
            }

            ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
            ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[0]));
            ImageSwizzlerContext alphaSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), alphaImage ? &alphaSrc : &(*psrc[0]));

            for (y = dstClippedRect.y1; y < dstClippedRect.y2; y++)
            {
                dstSwiz.CacheScanline(y);
                srcSwiz.CacheScanline(y - delta.y);
                alphaSwiz.CacheScanline(y - deltaAlpha.y);

                for (x = dstClippedRect.x1; x < dstClippedRect.x2; x++)
                {
                    Color s = srcSwiz.GetPixelInScanline(x - delta.x);

                    if (!pSource->IsTransparent())
                        s.SetAlpha(255);

                    Color alpha = alphaImage ? alphaSwiz.GetPixelInScanline(x - deltaAlpha.x) : s;
                    Color d = dstSwiz.GetPixelInScanline(x);
                    Color final = s;

                    unsigned char alphaIn = s.GetAlpha();
                    long secAlpha = (alphaImage ? (alpha.GetAlpha() + 1) : 256);
                    unsigned char srcAlpha = (unsigned char)((alphaIn * secAlpha) >> 8);
                    unsigned char dstAlpha = d.GetAlpha();
                    unsigned char outAlpha = srcAlpha;
                    if (MergeAlpha)
                    {
                        outAlpha = Alg::Lerp<unsigned char, float>(srcAlpha, 0xFF, dstAlpha / 255.0f);
                    }
                    if (!pImage->IsTransparent())
                    {
                        outAlpha = 255;
                    }

                    final = Color::Blend(d, s, (float)srcAlpha / (float)outAlpha);
                    final.SetAlpha(outAlpha);

                    dstSwiz.SetPixelInScanline(x, final.ToColor32());
                }
            }
        }
    }
}
}   // namespace f4m_1423fc650
