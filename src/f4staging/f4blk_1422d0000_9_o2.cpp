// src/f4staging/f4blk_1422d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422d9190
namespace f4m_1422d9190 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d9190() {
}
}   // namespace f4m_1422d9190

// @f4 0x1422d91a0
namespace f4m_1422d91a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace Render
{

struct DrawableImage
{
    virtual void unknown000(int);
};

struct DestroyDrawableImageThreadCommand
{
    uint8_t unknown000[0x10];
    DrawableImage* unknown010;
};

}
}

void FUN_1422d91a0(Scaleform::Render::DestroyDrawableImageThreadCommand* object)
{
    Scaleform::Render::DrawableImage* image = object->unknown010;
    if (image != NULL)
        image->unknown000(1);
}
}   // namespace f4m_1422d91a0

// @f4 0x1422d91c0
namespace f4m_1422d91c0 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d91c0() {
}
}   // namespace f4m_1422d91c0

// @f4 0x1422d91d0
namespace f4m_1422d91d0 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d91d0() {
}
}   // namespace f4m_1422d91d0

// @f4 0x1422d91e0
namespace f4m_1422d91e0 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d91e0() {
}
}   // namespace f4m_1422d91e0

// @f4 0x1422d91f0
namespace f4m_1422d91f0 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d91f0() {
}
}   // namespace f4m_1422d91f0

// @f4 0x1422d9200
namespace f4m_1422d9200 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d9200() {
}
}   // namespace f4m_1422d9200

// @f4 0x1422d9210
namespace f4m_1422d9210 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d9210() {
}
}   // namespace f4m_1422d9210

// @f4 0x1422d9220
namespace f4m_1422d9220 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d9220() {
}
}   // namespace f4m_1422d9220

// @f4 0x1422d9230
namespace f4m_1422d9230 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d9230() {
}
}   // namespace f4m_1422d9230

// @f4 0x1422d9240
namespace f4m_1422d9240 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d9240() {
}
}   // namespace f4m_1422d9240

// @f4 0x1422d9250
namespace f4m_1422d9250 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d9250() {
}
}   // namespace f4m_1422d9250

// @f4 0x1422d9260
namespace f4m_1422d9260 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d9260() {
}
}   // namespace f4m_1422d9260

// @f4 0x1422d9270
namespace f4m_1422d9270 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9270
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_ApplyFilter;
        template void DICommand_SourceRectImpl<DICommand_ApplyFilter>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d9270

// @f4 0x1422d9300
namespace f4m_1422d9300 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9300
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_ColorTransform;
        template void DICommand_SourceRectImpl<DICommand_ColorTransform>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d9300

// @f4 0x1422d9390
namespace f4m_1422d9390 {
namespace Scaleform { namespace Render {

class DrawableImage;

// Width/Height pair as used for image sizes.
template<class T>
class Size
{
public:
    T Width;
    T Height;
};

// Command base: the interface slots the derived drawable-image commands are
// entered through. Only the query slot used below is called from this file.
class DICommand
{
public:
    virtual ~DICommand();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    // True when the command holds two source rectangles instead of one.
    virtual bool HasSecondSourceRect() const;
};

// A source-rectangle drawable-image command: the two images it draws from and
// the size each of them is read back as.
class DICommand_SourceRect : public DICommand
{
public:
    DrawableImage* pImageFirst;   // 0x08
    DrawableImage* pImageSecond;  // 0x10
    Size<int>      SecondSize;    // 0x18
    int            Reserved0;     // 0x20
    int            Reserved1;     // 0x24
    Size<int>      FirstSize;     // 0x28
};

struct DICommand_Compare
{
};

template<class T>
class DICommand_SourceRectImpl : public DICommand_SourceRect
{
public:
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
};

// src: PC_PDB_2019 0x1422d9390
template<class T>
void DICommand_SourceRectImpl<T>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
{
    Size<float>* __restrict offsets = readOffsets;
    unsigned index = 0;

    // A command with two source rectangles yields its first image first.
    if (HasSecondSourceRect())
    {
        images[0] = pImageFirst;
        offsets[0].Width = (float)FirstSize.Width;
        offsets[0].Height = (float)FirstSize.Height;
        index = 1;
    }
    images[index] = pImageSecond;
    offsets[index].Width = (float)SecondSize.Width;
    offsets[index].Height = (float)SecondSize.Height;
}

template class DICommand_SourceRectImpl<DICommand_Compare>;

}}
}   // namespace f4m_1422d9390

// @f4 0x1422d9420
namespace f4m_1422d9420 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9420
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_CopyChannel;
        template void DICommand_SourceRectImpl<DICommand_CopyChannel>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d9420

// @f4 0x1422d94b0
namespace f4m_1422d94b0 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d94b0
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_CopyPixels;
        template void DICommand_SourceRectImpl<DICommand_CopyPixels>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d94b0

// @f4 0x1422d9540
namespace f4m_1422d9540 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d9540
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_Merge;
        template void DICommand_SourceRectImpl<DICommand_Merge>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d9540

// @f4 0x1422d95d0
namespace f4m_1422d95d0 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d95d0
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_PaletteMap;
        template void DICommand_SourceRectImpl<DICommand_PaletteMap>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d95d0

// @f4 0x1422d9660
namespace f4m_1422d9660 {
namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template <class T>
        class Size
        {
        public:
            Size(T width, T height) : Width(width), Height(height) {}
            Size& operator=(const Size& other)
            {
                Width = other.Width;
                Height = other.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        template <class T>
        class Rect
        {
        public:
            T x1, y1, x2, y2;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VSlot01();
            virtual void VSlot02();
            virtual void VSlot03();
            virtual void VSlot04();
            virtual void VSlot05();
            virtual void VSlot06();
            virtual void VSlot07();
            virtual void VSlot08();
            virtual void VSlot09();
            virtual void VSlot10();
            virtual bool RequiresSourceImage() const;
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;

            Ptr<DrawableImage> pImage;  // +0x08
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;  // +0x10
            Rect<int> SourceRect;        // +0x18
            Point<int> DestPoint;        // +0x28
        };

        struct DICommand_Scroll;

        template <class T>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // src: PC_PDB_2019 0x1422d9660
        template <>
        void DICommand_SourceRectImpl<DICommand_Scroll>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned int index = 0;
            if (RequiresSourceImage())
            {
                images[0] = pImage.GetPtr();
                readOffsets[0] = Size<float>(static_cast<float>(DestPoint.x), static_cast<float>(DestPoint.y));
                index = 1;
            }
            images[index] = pSource.GetPtr();
            readOffsets[index] = Size<float>(static_cast<float>(SourceRect.x1), static_cast<float>(SourceRect.y1));
        }
    }
}
}   // namespace f4m_1422d9660

// @f4 0x1422d96f0
namespace f4m_1422d96f0 {
namespace Scaleform
{
    typedef int SInt32;

    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class DrawableImage;

        template<class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}

            const Size& operator=(const Size& sz)
            {
                Width = sz.Width;
                Height = sz.Height;
                return *this;
            }

            T Width;
            T Height;
        };

        template<class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template<class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        struct DICommand
        {
            virtual ~DICommand();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void VirtualSlot03();
            virtual void VirtualSlot04();
            virtual void VirtualSlot05();
            virtual void VirtualSlot06();
            virtual void VirtualSlot07();
            virtual void VirtualSlot08();
            virtual void VirtualSlot09();
            virtual void VirtualSlot10();
            virtual bool GetRequireSourceRead() const;

            Ptr<DrawableImage> pImage;
        };

        struct DICommand_SourceRect : public DICommand
        {
            Ptr<DrawableImage> pSource;
            Rect<SInt32> SourceRect;
            Point<SInt32> DestPoint;
        };

        template<class B>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
        };

        // The destination image is read first when the command needs it, then the source image.
        // src: PC_PDB_2019 0x1422d96f0
        template<class B>
        void DICommand_SourceRectImpl<B>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const
        {
            unsigned i = 0;
            if (GetRequireSourceRead())
            {
                images[i] = pImage.GetPtr();
                readOffsets[i] = Size<float>((float)DestPoint.x, (float)DestPoint.y);
                i++;
            }
            images[i] = pSource.GetPtr();
            readOffsets[i] = Size<float>((float)SourceRect.x1, (float)SourceRect.y1);
        }

        struct DICommand_Threshold;
        template void DICommand_SourceRectImpl<DICommand_Threshold>::ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const;
    }
}
}   // namespace f4m_1422d96f0

// @f4 0x1422d9780
namespace f4m_1422d9780 {
struct Holder_1422d9780
{
    uint8_t unk00[0x30];
    void* ptr;
};

void FUN_1421400b0(void* ptr, void* arg, int flags);

void FUN_1422d9780(Holder_1422d9780* holder, void* arg)
{
    void* ptr = holder->ptr;
    if (ptr != 0)
        FUN_1421400b0(ptr, arg, 0);
}
}   // namespace f4m_1422d9780

// @f4 0x1422d97a0
namespace f4m_1422d97a0 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d97a0() {
}
}   // namespace f4m_1422d97a0

// @f4 0x1422d9a30
namespace f4m_1422d9a30 {
void* FUN_1422d9a30(void* value)
{
    return value;
}
}   // namespace f4m_1422d9a30

// @f4 0x1422d9a40
namespace f4m_1422d9a40 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1422d9a40();
};

int BGSActionData::FUN_1422d9a40() {
    return 0;
}
}   // namespace f4m_1422d9a40

// @f4 0x1422d9a50
namespace f4m_1422d9a50 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9a50()
{
    return 1;
}
}   // namespace f4m_1422d9a50

// @f4 0x1422d9a60
namespace f4m_1422d9a60 {
namespace Scaleform { namespace Render {
struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetCPUCaps() const;
};
template <class T>
struct DICommand_SourceRectImpl : public DICommand {
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
struct DICommand_ColorTransform : public DICommand_SourceRectImpl<DICommand_ColorTransform> {
    virtual unsigned GetCPUCaps() const;
};
}}

// src: PC_PDB_2019 0x1422d9a60
unsigned Scaleform::Render::DICommand_ColorTransform::GetCPUCaps() const {
    return 1;
}
}   // namespace f4m_1422d9a60

// @f4 0x1422d9a70
namespace f4m_1422d9a70 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9a70()
{
    return 1;
}
}   // namespace f4m_1422d9a70

// @f4 0x1422d9a80
namespace f4m_1422d9a80 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9a80()
{
    return 1;
}
}   // namespace f4m_1422d9a80

// @f4 0x1422d9a90
namespace f4m_1422d9a90 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9a90()
{
    return 1;
}
}   // namespace f4m_1422d9a90

// @f4 0x1422d9aa0
namespace f4m_1422d9aa0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1422d9aa0();
};

int BGSActionData::FUN_1422d9aa0() {
    return 0;
}
}   // namespace f4m_1422d9aa0

// @f4 0x1422d9ab0
namespace f4m_1422d9ab0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1422d9ab0();
};

int BGSActionData::FUN_1422d9ab0() {
    return 0;
}
}   // namespace f4m_1422d9ab0

// @f4 0x1422d9ac0
namespace f4m_1422d9ac0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9ac0()
{
    return 1;
}
}   // namespace f4m_1422d9ac0

// @f4 0x1422d9ad0
namespace f4m_1422d9ad0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9ad0()
{
    return 1;
}
}   // namespace f4m_1422d9ad0

// @f4 0x1422d9ae0
namespace f4m_1422d9ae0 {
namespace Scaleform { namespace Render {
class DICommand_GetPixels { public: virtual unsigned int GetCPUCaps() const; };
// src: PC_PDB_2019 0x1422d9ae0
unsigned int DICommand_GetPixels::GetCPUCaps() const { return 0x31; }
} }
}   // namespace f4m_1422d9ae0

// @f4 0x1422d9af0
namespace f4m_1422d9af0 {
namespace Scaleform { namespace Render {
class DICommand_GetPixel32 { public: virtual unsigned int GetCPUCaps() const; };
// src: PC_PDB_2019 0x1422d9af0
unsigned int DICommand_GetPixel32::GetCPUCaps() const { return 0x31; }
} }
}   // namespace f4m_1422d9af0

// @f4 0x1422d9b00
namespace f4m_1422d9b00 {
namespace Scaleform
{
namespace Render
{

// Hit-test command of the drawable-image command queue; declares only what this file needs.
struct DICommand_HitTest
{
    virtual unsigned int GetCPUCaps() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x1422d9b00
unsigned int Scaleform::Render::DICommand_HitTest::GetCPUCaps() const
{
    return 0x31;
}
}   // namespace f4m_1422d9b00

// @f4 0x1422d9b10
namespace f4m_1422d9b10 {
// src: PC_PDB_2019 0x1422d9b10
// Returns the CPU capability mask (constant for this build).
unsigned int FUN_1422d9b10()
{
    return 0x31u;
}
}   // namespace f4m_1422d9b10

// @f4 0x1422d9b20
namespace f4m_1422d9b20 {
// src: PC_PDB_2019 0x1422d9b20
// Scaleform::Render::DICommand_Noise::GetCPUCaps() const
unsigned int FUN_1422d9b20()
{
    return 0x31u;
}
}   // namespace f4m_1422d9b20

// @f4 0x1422d9b30
namespace f4m_1422d9b30 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9b30()
{
    return 1;
}
}   // namespace f4m_1422d9b30

// @f4 0x1422d9b40
namespace f4m_1422d9b40 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9b40()
{
    return 1;
}
}   // namespace f4m_1422d9b40

// @f4 0x1422d9b50
namespace f4m_1422d9b50 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9b50()
{
    return 1;
}
}   // namespace f4m_1422d9b50

// @f4 0x1422d9b60
namespace f4m_1422d9b60 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9b60()
{
    return 1;
}
}   // namespace f4m_1422d9b60

// @f4 0x1422d9b70
namespace f4m_1422d9b70 {
// src: PC_PDB_2019 0x1422d9b70
// Returns the CPU capability mask reported by the pixel-dissolve draw command.
unsigned int FUN_1422d9b70()
{
    return 0x11u;
}
}   // namespace f4m_1422d9b70

// @f4 0x1422d9b80
namespace f4m_1422d9b80 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9b80()
{
    return 1;
}
}   // namespace f4m_1422d9b80

// @f4 0x1422d9b90
namespace f4m_1422d9b90 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9b90()
{
    return 1;
}
}   // namespace f4m_1422d9b90

// @f4 0x1422d9ba0
namespace f4m_1422d9ba0 {
// Scaleform::Render::DICommand_Threshold::GetCPUCaps
// Returns the CPU capability mask reported to the Scaleform renderer.
unsigned int FUN_1422d9ba0() // src: PC_PDB_2019 0x1422d9ba0
{
    return 0x11;
}
}   // namespace f4m_1422d9ba0

// @f4 0x1422d9bb0
namespace f4m_1422d9bb0 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9bb0()
{
    return 1;
}
}   // namespace f4m_1422d9bb0

// @f4 0x1422d9bc0
namespace f4m_1422d9bc0 {
// FUN_1422d9bc0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1422d9bc0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422d9bc0

// @f4 0x1422d9d40
namespace f4m_1422d9d40 {
struct Record_1422d9d40
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    int value;
};
int FUN_1422d9d40(const Record_1422d9d40* record)
{
    return record->value;
}
}   // namespace f4m_1422d9d40

// @f4 0x1422d9d50
namespace f4m_1422d9d50 {
// src: PC_PDB_2019 0x1422d9d50
namespace Scaleform {
namespace Render {
class HAL {
public:
    unsigned int GetHALState() const;
};
}
}

unsigned int Scaleform::Render::HAL::GetHALState() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x10);
}
}   // namespace f4m_1422d9d50

// @f4 0x1422d9d60
namespace f4m_1422d9d60 {
namespace Scaleform {
namespace Render {

class DrawableImage
{
public:
    virtual unsigned int GetMipmapCount() const;
};

// src: PC_PDB_2019 0x1422d9d60
unsigned int DrawableImage::GetMipmapCount() const
{
    return 6;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1422d9d60

// @f4 0x1422d9d70
namespace f4m_1422d9d70 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int FUN_1422d9d70()
{
    return 1;
}
}   // namespace f4m_1422d9d70

// @f4 0x1422d9ef0
namespace f4m_1422d9ef0 {
struct Object;

struct Object
{
    uint8_t pad0[0x3];
    unsigned char m3; // +0x3
};

void FUN_1422d9d80(void*, void*);

void* FUN_1422d9ef0(void* apArg1, Object* apArg2)
{
    FUN_1422d9d80(apArg1, apArg2);
    apArg2->m3 = 0;
    return apArg2;
}
}   // namespace f4m_1422d9ef0
