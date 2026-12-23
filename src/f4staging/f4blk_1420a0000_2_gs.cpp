// src/f4staging/f4blk_1420a0000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420a2240
namespace f4m_1420a2240 {
// src: PC_PDB_2019 0x1420a2240 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (PixelsToTwips)
        template <class T>
        inline T PixelsToTwips(T x)
        {
            return T(x * T(20.));
        }

        // src: PDB 1.10.155 (members, constructor)
        template <class T>
        class Point
        {
        public:
            Point(T px, T py) : x(px), y(py) {}

            T x;
            T y;
        };

        // src: PDB 1.10.155 (members, constructors)
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size& other) : Width(other.Width), Height(other.Height) {}

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        class RectData
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, NoInitType, constructors, SetRect, Clear, Width, Height, GetSize)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(NoInitType) {}
            Rect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }
            Rect(T left, T top, const Size<T>& size) { SetRect(left, top, size); }

            const Rect& operator=(const Rect& other)
            {
                SetRect(other.x1, other.y1, other.x2, other.y2);
                return *this;
            }

            void SetRect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
            void SetRect(T left, T top, const Size<T>& size) { SetRect(left, top, left + size.Width, top + size.Height); }
            void SetRect(const Point<T>& topLeft, const Size<T>& size) { SetRect(topLeft.x, topLeft.y, size); }

            void Clear() { SetRect(Point<T>(0, 0), Size<T>(0, 0)); }

            T Width() const { return this->x2 - this->x1; }
            T Height() const { return this->y2 - this->y1; }
            Size<T> GetSize() const { return Size<T>(Width(), Height()); }
        };

        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, EncloseTransform)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1.0f;
                M[0][1] = 0.0f;
                M[0][2] = 0.0f;
                M[0][3] = 0.0f;
                M[1][0] = 0.0f;
                M[1][1] = 1.0f;
                M[1][2] = 0.0f;
                M[1][3] = 0.0f;
            }

            void EncloseTransform(Rect<float>* pr, const Rect<float>& r) const;

            Rect<float> EncloseTransform(const Rect<float>& r) const
            {
                Rect<float> bounds(Rect<float>::NoInit);
                EncloseTransform(&bounds, r);
                return bounds;
            }
        };

        class Image;

        // src: PDB 1.10.155 (slots)
        class ImageBase
        {
        public:
            virtual ~ImageBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual Rect<unsigned long> GetRect() const;
            virtual void unknown038();
            virtual void unknown040();
            virtual Image* GetAsImage() = 0;
        };

        // src: PDB 1.10.155 (base, slots)
        class Image : public ImageBase
        {
        public:
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void GetMatrix(Matrix2x4<float>* m) const;
        };
    }

    // src: PDB 1.10.155 (member, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class MovieDefImpl;

        // src: PDB 1.10.155 (member, GetImage)
        class ImageResource
        {
        public:
            Render::ImageBase* GetImage() { return pImage; }

            uint8_t unknown000[0x18];
            Render::ImageBase* pImage;
        };

        // src: PDB 1.10.155 (slot 0, layout)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();

            uint8_t unknown008[0x88];
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (slot 0, layout)
            class AvmDisplayObj
            {
            public:
                virtual ~AvmDisplayObj();

                uint8_t unknown008[0x30];
            };

            // src: PDB 1.10.155 (bases, members, GetBounds)
            class AvmBitmap : public DisplayObject, public AvmDisplayObj
            {
            public:
                virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;

                Ptr<MovieDefImpl> pDefImpl;
                Ptr<ImageResource> pImage;
            };

            Render::Rect<float> AvmBitmap::GetBounds(const Render::Matrix2x4<float>& transform) const
            {
                Render::Rect<float> r;
                r.Clear();
                if (pImage)
                {
                    // the image's rectangle is in pixels, the bounds in twips
                    Render::Rect<unsigned long> imgR = pImage->GetImage()->GetRect();
                    Render::Matrix2x4<float> m;
                    Render::Image* image = pImage->GetImage()->GetAsImage();
                    if (image)
                    {
                        image->GetMatrix(&m);
                        m.EncloseTransform(&r, Render::Rect<float>(float(Render::PixelsToTwips(imgR.x1)), float(Render::PixelsToTwips(imgR.y1)),
                                                                   float(Render::PixelsToTwips(imgR.x2)), float(Render::PixelsToTwips(imgR.y2))));
                    }
                    else
                    {
                        r = Render::Rect<float>(float(Render::PixelsToTwips(imgR.x1)), float(Render::PixelsToTwips(imgR.y1)),
                                                float(Render::PixelsToTwips(imgR.x2)), float(Render::PixelsToTwips(imgR.y2)));
                    }
                }
                // only the size counts: the rectangle is moved to the origin first
                return transform.EncloseTransform(Render::Rect<float>(0, 0, Render::Size<float>(r.GetSize())));
            }
        }
    }
}
}   // namespace f4m_1420a2240

// @f4 0x1420a2460
namespace f4m_1420a2460 {
// Scaleform GFx shape object: only the members this function uses, at their real offsets.
namespace Scaleform {

template <class C>
class Ptr
{
public:
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace Render {

// 16-byte aligned: the game's EncloseTransform reads its source rect with aligned SSE loads.
template <class T>
class __declspec(align(16)) RectData
{
public:
    T x1;   // 00
    T y1;   // 04
    T x2;   // 08
    T y2;   // 0C
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() {}
    Rect(T left, T top, T right, T bottom) { this->x1 = left; this->y1 = top; this->x2 = right; this->y2 = bottom; }

    void SetRect(const Rect& src) { this->x1 = src.x1; this->y1 = src.y1; this->x2 = src.x2; this->y2 = src.y2; }
    void SetRect(T left, T top, T right, T bottom) { this->x1 = left; this->y1 = top; this->x2 = right; this->y2 = bottom; }

    bool IsEmpty() const { return this->x1 >= this->x2 || this->y1 >= this->y2; }
};

template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    void EncloseTransform(Rect<T>* pDest, const Rect<T>& src) const;
    Rect<T> EncloseTransform(const Rect<T>& src) const
    {
        Rect<T> result;
        EncloseTransform(&result, src);
        return result;
    }
};

}   // namespace Render

namespace GFx {

class DrawingContext
{
public:
    void ComputeBound(Render::Rect<float>* pRect) const;
};

class ShapeBaseCharacterDef
{
public:
    // Slots 0x00-0x30 are not used here.
    virtual ~ShapeBaseCharacterDef();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual Render::Rect<float> GetBoundsLocal(float morphRatio) const;    // 38
};

class DisplayObject
{
public:
    // Slots 0x00-0x80 are not used here.
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual float GetRatio() const;                                         // 88

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
};

namespace AS3 {

class AvmDisplayObj
{
public:
    virtual ~AvmDisplayObj();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
};

class ShapeObject : public DisplayObject, public AvmDisplayObj
{
public:
    virtual float GetRatio() const;
    virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;

    Ptr<ShapeBaseCharacterDef> pDef;    // C8
    Ptr<DrawingContext> pDrawing;       // D0
};

// src: PC_PDB_2019 0x1420a2460
Render::Rect<float> ShapeObject::GetBounds(const Render::Matrix2x4<float>& transform) const
{
    DrawingContext* pDrawingContext = pDrawing.GetPtr();
    Render::Rect<float> bounds(0, 0, 0, 0);
    if (pDrawingContext)
    {
        Render::Rect<float> tempRect(0, 0, 0, 0);
        pDrawingContext->ComputeBound(&tempRect);
        if (!tempRect.IsEmpty())
        {
            Render::Rect<float> shapeBounds = transform.EncloseTransform(tempRect);
            if (bounds.IsEmpty())
            {
                bounds.SetRect(shapeBounds);
            }
            else
            {
                float left = bounds.x1 > shapeBounds.x1 ? shapeBounds.x1 : bounds.x1;
                float right = bounds.x2 > shapeBounds.x2 ? bounds.x2 : shapeBounds.x2;
                float top = bounds.y1 > shapeBounds.y1 ? shapeBounds.y1 : bounds.y1;
                float bottom = bounds.y2 > shapeBounds.y2 ? bounds.y2 : shapeBounds.y2;
                bounds.SetRect(left, top, right, bottom);
            }
        }
    }
    else
    {
        bounds.SetRect(transform.EncloseTransform(pDef->GetBoundsLocal(GetRatio())));
    }
    return bounds;
}

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_1420a2460
