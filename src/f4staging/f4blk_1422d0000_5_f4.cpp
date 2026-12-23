// src/f4staging/f4blk_1422d0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422d5330
namespace f4m_1422d5330 {
// Render::DICommandImpl<DICommand_PixelDissolve, DICommand> vftable
extern const void* const DAT_142ee7890[];

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point(const Point& p) { SetPoint(p.x, p.y); }
            void SetPoint(T x0, T y0) { x = x0; y = y0; }

            T x, y;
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
            Rect(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
        };

        class Color
        {
        public:
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned int Raw;
        };

        // stand-in: only the reference count is reached here
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
        };

        struct DICommand
        {
            DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        // The game's DICommandImpl<DICommand_PixelDissolve, DICommand> vftable (DAT_142ee7890) has no
        // symbol-map name, so the derived ctor stores it by hand.
        template <class D, class B>
        struct __declspec(novtable) DICommandImpl : public B
        {
            DICommandImpl(DrawableImage* image) : B(image) {}
        };

        struct DICommand_PixelDissolve : public DICommandImpl<DICommand_PixelDissolve, DICommand>
        {
            DICommand_PixelDissolve(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
                                    unsigned randomSeed, unsigned numPixels, Color fill, unsigned* result);

            Ptr<DrawableImage> pSource;
            Rect<long> SourceRect;
            Point<long> DestPoint;
            unsigned RandomSeed;
            unsigned NumPixels;
            Color Fill;
            unsigned* Result;
        };

        // src: PC_PDB_2019 0x1422d5330
        DICommand_PixelDissolve::DICommand_PixelDissolve(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint,
                                                         unsigned randomSeed, unsigned numPixels, Color fill, unsigned* result)
            : DICommandImpl<DICommand_PixelDissolve, DICommand>(image), pSource((*reinterpret_cast<const void* const**>(this) = DAT_142ee7890, source)),
              SourceRect(sourceRect), DestPoint(destPoint), RandomSeed(randomSeed), NumPixels(numPixels), Fill(fill), Result(result)
        {
        }
    }
}
}   // namespace f4m_1422d5330

// @f4 0x1422d5430
namespace f4m_1422d5430 {
// Render::DICommand_SourceRect vftable
extern const void* const DAT_142ee6c60[];
// Render::DICommand_SourceRectImpl<DICommand_Scroll> vftable
extern const void* const DAT_142ee7a80[];

namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Size
        {
        public:
            T Width, Height;
        };

        template <class T>
        class Point
        {
        public:
            Point(T x0, T y0) : x(x0), y(y0) {}
            Point(const Point& p) : x(p.x), y(p.y) {}

            T x, y;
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
            Rect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
            Rect(const Rect& r) { this->x1 = r.x1; this->y1 = r.y1; this->x2 = r.x2; this->y2 = r.y2; }
        };

        // stand-in: only the reference count and the size are reached here
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
            virtual void Release();
            virtual void vf18();
            virtual void vf20();
            virtual Size<unsigned long> GetSize() const;
        };

        struct DICommand
        {
            DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        // The game's DICommand_SourceRect vftable (DAT_142ee6c60) has no symbol-map name,
        // so the ctor stores it by hand.
        struct __declspec(novtable) DICommand_SourceRect : public DICommand
        {
            DICommand_SourceRect(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint)
                : DICommand(image), pSource((*reinterpret_cast<const void* const**>(this) = DAT_142ee6c60, source)), SourceRect(sourceRect), DestPoint(destPoint)
            {
            }

            Ptr<DrawableImage> pSource;
            Rect<long> SourceRect;
            Point<long> DestPoint;
        };

        // The game's DICommand_SourceRectImpl<DICommand_Scroll> vftable (DAT_142ee7a80) has no
        // symbol-map name, so the derived ctor stores it by hand.
        template <class D>
        struct __declspec(novtable) DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source, const Rect<long>& sourceRect, const Point<long>& destPoint)
                : DICommand_SourceRect(image, source, sourceRect, destPoint)
            {
            }
        };

        struct DICommand_Scroll : public DICommand_SourceRectImpl<DICommand_Scroll>
        {
            DICommand_Scroll(DrawableImage* image, int x, int y);

            int X;
            int Y;
        };

        // src: PC_PDB_2019 0x1422d5430
        DICommand_Scroll::DICommand_Scroll(DrawableImage* image, int x, int y)
            : DICommand_SourceRectImpl<DICommand_Scroll>(image, image, Rect<long>(0, 0, image->GetSize().Width, image->GetSize().Height), Point<long>(x, y)), X(x), Y((*reinterpret_cast<const void* const**>(this) = DAT_142ee7a80, y))
        {
        }
    }
}
}   // namespace f4m_1422d5430

// @f4 0x1422d5ab0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1422d5ab0 {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::DrawableImage vftable
extern const void* const DAT_142ee69f0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}
        AtomicValueBase(T v) : Value(v) {}

        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() : AtomicValueBase<C*>(0) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class Texture;
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;
        class DICommandQueue;
        class Palette;
        class RenderTarget;
        class Fence;

        enum ImageFormat
        {
            Image_None
        };

        template <class T>
        class Size
        {
        public:
            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
            virtual void vf18();
            virtual ImageFormat GetFormat() const;
            virtual Size<unsigned long> GetSize() const;
        };

        class Image : public ImageBase
        {
        public:
            Image() : pUpdateSync(0), pInverseMatrix(0) {}
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            unsigned char* pData;
        };

        class ImageData
        {
        public:
            ImageData() : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1), pPlanes(&Plane0) {}

            ImageFormat Format;
            unsigned int Use;
            unsigned char Flags;
            unsigned char LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };

        class DrawableImageContext : public RefCountVImpl
        {
        };

        // The game's DrawableImage vftable (DAT_142ee69f0) has no symbol-map name, so the ctor stores it by hand.
        class SF_NOVTABLE DrawableImage : public Image, public ListNode<DrawableImage>
        {
        public:
            DrawableImage(bool transparent, ImageBase* originalData, DrawableImageContext* dicontext);

        protected:
            void initialize(ImageFormat format, const Size<unsigned long>& size, DrawableImageContext* dicontext);

        public:
            ImageFormat Format;
            Size<unsigned long> ISize;
            volatile unsigned int DrawableImageState;
            bool Transparent;
            Ptr<DICommandQueue> pQueue;
            ImageData MappedData;
            Ptr<DrawableImage> pCPUModifiedNext;
            Ptr<DrawableImage> pGPUModifiedNext;
            Ptr<ImageBase> pDelegateImage;
            Ptr<DrawableImageContext> pContext;
            Ptr<RenderTarget> pRT;
            Ptr<Fence> pFence;
        };

        // src: PC_PDB_2019 0x1422d5ab0
        DrawableImage::DrawableImage(bool transparent, ImageBase* originalData, DrawableImageContext* dicontext)
            : DrawableImageState((*reinterpret_cast<const void* const**>(this) = DAT_142ee69f0, 0u)), Transparent(transparent),
              pDelegateImage(originalData), pContext(dicontext)
        {
            initialize(originalData->GetFormat(), originalData->GetSize(), dicontext);
        }
    }
}
}   // namespace f4m_1422d5ab0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1422d5ff0
namespace f4m_1422d5ff0 {
// DICommand's vtable (the image has no symbol for it)
extern const void* const DAT_142ee6ad0[];

namespace Scaleform {
namespace Render {
class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

namespace Render {
template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

template <class T>
struct Point
{
    T x, y;
};

struct DICommand
{
    ~DICommand() { vtable = DAT_142ee6ad0; }
    const void* const* vtable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : DICommand
{
    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class B>
struct DICommand_SourceRectImpl : DICommand_SourceRect
{
    ~DICommand_SourceRectImpl();
};

struct DICommand_ColorTransform;

// src: PC_PDB_2019 0x1422d5ff0
template <>
DICommand_SourceRectImpl<DICommand_ColorTransform>::~DICommand_SourceRectImpl()
{
}
}
}
}   // namespace f4m_1422d5ff0
