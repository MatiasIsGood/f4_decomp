// src/f4staging/f4blk_1423f0000_b_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423fb650
namespace f4m_1423fb650 {
// src: PC_PDB_2019 0x1423fb650 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y)
        template <class T>
        class Point
        {
        public:
            T x, y;
        };

        // src: PDB 1.10.155 (data base of Rect: the four edges)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        // src: PDB 1.10.155 (class template over RectData; the copy constructor goes through SetRect, Offset moves both edges of each axis)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            using RectData<T>::x1;
            using RectData<T>::y1;
            using RectData<T>::x2;
            using RectData<T>::y2;

            Rect(const Rect<T>& rc) { SetRect(rc); }
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

            void SetRect(T l, T t, T r, T b)
            {
                x1 = l;
                y1 = t;
                x2 = r;
                y2 = b;
            }
            void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

            Rect<T>& Offset(T ox, T oy)
            {
                x1 += ox;
                x2 += ox;
                y1 += oy;
                y2 += oy;
                return *this;
            }
            Rect<T>& Offset(const Point<T>& pt) { return Offset(pt.x, pt.y); }

            const Rect<T> operator+(const Point<T>& pt) const;
        };

        // The game's out-of-line copy for Rect<long>: an explicit specialization of the class template's member.
        template <>
        const Rect<long> Rect<long>::operator+(const Point<long>& pt) const
        {
            return Rect<long>(*this).Offset(pt);
        }
    }
}
}   // namespace f4m_1423fb650

// @f4 0x1423fb700
namespace f4m_1423fb700 {
// src: PC_PDB_2019 0x1423fb700 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y)
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point<T>& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }

            const Point<T>& operator=(const Point<T>& pt)
            {
                SetPoint(pt);
                return *this;
            }

            const Point<T> operator-(const Point<T>& pt) const { return Point<T>(x - pt.x, y - pt.y); }

            T x, y;
        };

        // src: PDB 1.10.155 (class template, members Width and Height)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(T w, T h) : Width(w), Height(h) {}

            template <class Dst>
            operator Size<Dst>() const { return Size<Dst>((Dst)Width, (Dst)Height); }

            T Width, Height;
        };

        // src: PDB 1.10.155 (data base of Rect: the four edges)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        // src: PDB 1.10.155 (class template over RectData; the operations the function uses)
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

            void SetRect(T l, T t, T r, T b)
            {
                x1 = l;
                y1 = t;
                x2 = r;
                y2 = b;
            }
            void SetRect(const Size<T>& sz) { SetRect(0, 0, sz.Width, sz.Height); }
            void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

            Point<T> TopLeft() const { return Point<T>(x1, y1); }

            Rect<T>& Offset(T ox, T oy)
            {
                x1 += ox;
                x2 += ox;
                y1 += oy;
                y2 += oy;
                return *this;
            }
            Rect<T>& Offset(const Point<T>& pt) { return Offset(pt.x, pt.y); }

            bool Intersects(const Rect<T>& r) const;
            bool IntersectRect(Rect<T>* pdest, const Rect<T>& r) const;

            const Rect<T> operator+(const Point<T>& pt) const { return Rect<T>(*this).Offset(pt); }
        };

        template <class T>
        inline bool Rect<T>::Intersects(const Rect<T>& r) const
        {
            if ((y2 >= r.y1) && (r.y2 >= y1))
                if ((r.x2 >= x1) && (x2 >= r.x1))
                    return 1;
            return 0;
        }

        template <class T>
        inline bool Rect<T>::IntersectRect(Rect<T>* pdest, const Rect<T>& r) const
        {
            if (!Intersects(r)) return 0;
            pdest->x1 = (x1 > r.x1) ? x1 : r.x1;
            pdest->x2 = (x2 > r.x2) ? r.x2 : x2;
            pdest->y1 = (y1 > r.y1) ? y1 : r.y1;
            pdest->y2 = (y2 > r.y2) ? r.y2 : y2;
            return 1;
        }

        typedef Size<unsigned long> ImageSize;

        class DrawableImage;

        // src: PDB 1.10.155 (class template, the one pointer member)
        template <class T>
        class Ptr
        {
        public:
            T* pObject;
        };

        // src: PDB 1.10.155 (struct, the command base: the vtable pointer and the target image; the slots are named by offset)
        struct DICommand
        {
            virtual ~DICommand();
            virtual void unknown008() = 0;
            virtual void unknown010() = 0;
            virtual void unknown018();
            virtual void unknown020() = 0;
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();

            Ptr<DrawableImage> pImage;
        };

        // src: PDB 1.10.155 (struct, members pSource, SourceRect, DestPoint, CalculateDestClippedRect)
        struct DICommand_SourceRect : public DICommand
        {
            bool CalculateDestClippedRect(const ImageSize& srcSize, const ImageSize& destSize, const Rect<long>& srcRect,
                Rect<long>& dstClippedRect, Point<long>& delta) const;

            Ptr<DrawableImage> pSource;
            Rect<long> SourceRect;
            Point<long> DestPoint;
        };

        bool DICommand_SourceRect::CalculateDestClippedRect(const ImageSize& srcSize, const ImageSize& destSize, const Rect<long>& srcRect,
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
    }
}
}   // namespace f4m_1423fb700
