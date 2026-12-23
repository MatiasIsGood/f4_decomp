// src/f4staging/f4blk_1422d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422d97b0
namespace f4m_1422d97b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::FillRect (and addCommand)
// src: PC_PDB_2019 0x1422d97b0
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).

namespace Scaleform {

class Lock { public: char pad[0x28]; };

template<class T> class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(T* p) { if (p) p->AddRef(); pObject = p; }
    Ptr(const Ptr<T>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

namespace Render {

template<class T> class RectData
{
public:
    T x1, y1, x2, y2;
};

template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect() { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T>& rc) { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
};

class Color
{
public:
    unsigned long Raw;
    Color(const Color& c) : Raw(c.Raw) {}
};

class DrawableImage;
struct DICommandContext;
struct DISourceImages;
struct ImageData;

enum DICommandType { DICommandType_FillRect = 0 };

struct DICommand
{
    enum RenderCaps { RC_CPU_Return = 0x10 };

    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const = 0;
    virtual unsigned GetSourceImages(DISourceImages*) const { return 0; }
    bool FUN_1423f5a40(DrawableImage* i) const;
    virtual void ExecuteHW(DICommandContext&) const { }
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc = 0) const { }
    virtual void ExecuteDiscard() { }

protected:
    Ptr<DrawableImage> pImage;
};

template <class D, class B = DICommand>
struct DICommandImpl : public B
{
    DICommandImpl() {}
    DICommandImpl(DrawableImage* image) : B(image) { }
    virtual unsigned GetSize() const { return sizeof(D); }
};

struct DICommand_FillRect : public DICommandImpl<DICommand_FillRect>
{
    Rect<long> ApplyRect;
    Color      FillColor;

    DICommand_FillRect(DrawableImage* image, const Rect<long>& rect, Color color)
        : DICommandImpl<DICommand_FillRect>(image), ApplyRect(rect), FillColor(color)
    { }

    virtual DICommandType GetType() const { return DICommandType_FillRect; }
    virtual unsigned GetCPUCaps() const { return 1; }
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src = 0) const;
    virtual void ExecuteHW(DICommandContext& context) const;
};

class DICommandQueue
{
public:
    char   pad0[0x70];
    Lock   QueueLock;

    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            ::new(buffer) C(src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src) { return AddCommand_NTS(src); }

    void ExecuteCommandsAndWait();
protected:
    void* allocCommandFromPage(unsigned size, Lock* locked);
};

class ControlContext
{
public:
    char pad[0x93];
    volatile bool DIChangesRequired;
    void SetDIChangesRequired() { DIChangesRequired = true; }
};

class DrawableImageContext
{
public:
    char pad[0x148];
    ControlContext* pControlContext;
    ControlContext* GetControlContext() const { return pControlContext; }
};

class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
    char pad[0x48];
};

class DrawableImage : public Image
{
public:
    Ptr<DICommandQueue>        pQueue;
    char                       pad2[0xb0 - 0x58];
    Ptr<DrawableImageContext>  pContext;

    void FillRect(const Rect<long>& rect, Color color);
    template<class C> void addCommand(const C& cmd);
};

template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();

    if (cmd.FUN_1423f5a40(this))
        return;

    pQueue->AddCommand(cmd);

    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}

void DrawableImage::FillRect(const Rect<long>& rect, Color color)
{
    addCommand(DICommand_FillRect(this, rect, color));
}

}}
}   // namespace f4m_1422d97b0

// @f4 0x1422d9f10
namespace f4m_1422d9f10 {
// src: PC_PDB_2019 0x1422d9f10 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source (DrawableImage::GetPixels, addCommand), in our own words.
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, the smart pointer: the constructor from a pointer and the copy
    // constructor count a reference)
    template <class Pointee>
    class Ptr
    {
    public:
        Ptr(Pointee* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        Ptr(const Ptr<Pointee>& other)
        {
            if (other.pObject)
                other.pObject->AddRef();
            pObject = other.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        Pointee* operator->() const { return pObject; }
        operator Pointee*() const { return pObject; }

        Pointee* pObject;
    };

    // src: PDB 1.10.155 (class, member cs, the size 0x28)
    class Lock
    {
        unsigned char unknown000[0x28];
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template Size, written after the Scaleform GFx 4.3 source)
        template <class Element>
        class Size
        {
        public:
            Size() {}
            Size(Element width, Element height) { Width = width; Height = height; }
            Size(const Size<Element>& sz) { Width = sz.Width; Height = sz.Height; }

            Element Width;
            Element Height;
        };

        // src: PDB 1.10.155 (class template Rect on its RectData base, written after the Scaleform GFx 4.3 source)
        template <class Element>
        class RectData
        {
        public:
            Element x1, y1, x2, y2;
        };

        // src: PDB 1.10.155 (class template Rect, derived from RectData)
        template <class Element>
        class Rect : public RectData<Element>
        {
        public:
            using RectData<Element>::x1;
            using RectData<Element>::y1;
            using RectData<Element>::x2;
            using RectData<Element>::y2;

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(const Rect<Element>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
            Rect(const Size<Element>& sz) { SetRect(0, 0, sz.Width, sz.Height); }
            Rect(Element left, Element top, Element right, Element bottom) { SetRect(left, top, right, bottom); }

            bool Contains(const Rect<Element>& r) const { return (x2 >= r.x2) && (y2 >= r.y2) && (x1 <= r.x1) && (y1 <= r.y1); }
            void SetRect(Element l, Element t, Element r, Element b) { x1 = l; y1 = t; x2 = r; y2 = b; }
        };

        class DIPixelProvider;
        class DrawableImage;
        class DICommandQueue;
        class DrawableImageContext;
        struct DICommandContext;
        struct DISourceImages;
        enum DICommandType
        {
            DICommandType_Unknown = 0
        };
        class ImageData;

        // src: PDB 1.10.155 (class: the fields used here; the virtual slots up to Release)
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
            virtual void Release();

            bool GetPixels(DIPixelProvider& provider, const Rect<long>& sourceRect);

            unsigned char unknown008[0x34];
            Size<unsigned long> ISize;              // +0x3c
            unsigned char unknown044[0xc];
            Ptr<DICommandQueue> pQueue;             // +0x50
            unsigned char unknown058[0x58];
            Ptr<DrawableImageContext> pContext;     // +0xb0
            unsigned char unknown0b8[0x10];

        protected:
            template <class Command>
            void addCommand(const Command& cmd);
        };

        // src: PDB 1.10.155 (class: the first member of the reserve of command pages; named by offset)
        class DICommandQueue
        {
        public:
            template <class Command>
            bool AddCommand(const Command& command)
            {
                void* slot = allocCommandFromPage(sizeof(Command), &QueueLock);
                if (slot)
                {
                    ::new (slot) Command(command);
                    return true;
                }
                return false;
            }

            void ExecuteCommandsAndWait();

            unsigned char unknown000[0x70];
            Lock QueueLock;                         // +0x70

        protected:
            void* allocCommandFromPage(unsigned size, Lock* locked);
        };

        // src: PDB 1.10.155 (class, the render context: the flag is volatile in the PDB)
        namespace ContextImpl
        {
            // src: PDB 1.10.155 (class, the render context)
            class Context
            {
            public:
                void SetDIChangesRequired() { DIChangesRequired = true; }

                unsigned char unknown000[0x93];
                volatile bool DIChangesRequired;    // +0x93
            };
        }

        // src: PDB 1.10.155 (class, the drawable image context: its control context)
        class DrawableImageContext
        {
        public:
            ContextImpl::Context* GetControlContext() const { return pControlContext; }

            unsigned char unknown000[0x148];
            ContextImpl::Context* pControlContext;
        };

        // src: PDB 1.10.155 (struct, the base of the queued commands)
        struct DICommand
        {
            enum RenderCaps
            {
                RC_CPU_Return = 0x10
            };

            explicit DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand() {}
            virtual DICommandType GetType() const = 0;
            virtual unsigned GetCPUCaps() const = 0;
            virtual unsigned GetRenderCaps() const;
            virtual unsigned GetSize() const = 0;
            virtual unsigned GetSourceImages(DISourceImages* images) const;
            virtual void ExecuteHW(DICommandContext& context) const;
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** sources) const;
            virtual void ExecuteDiscard();

            bool ExecuteSWOnAddCommand(DrawableImage* image) const;

            Ptr<DrawableImage> pImage;
        };

        // src: PDB 1.10.155 (struct template, the size slot of each command)
        template <class Self, class Parent>
        struct DICommandImpl : public Parent
        {
            DICommandImpl(DrawableImage* image) : Parent(image) {}
            virtual unsigned GetSize() const { return sizeof(Self); }
        };

        // src: PDB 1.10.155 (struct, members SourceRect, Provider, Result)
        struct DICommand_GetPixels : public DICommandImpl<DICommand_GetPixels, DICommand>
        {
            DICommand_GetPixels(DrawableImage* image, Rect<long> srcRect, DIPixelProvider& provider, bool* result)
                : DICommandImpl<DICommand_GetPixels, DICommand>(image), SourceRect(srcRect), Provider(provider),
                  Result(result)
            {
            }
            virtual DICommandType GetType() const;
            virtual unsigned GetCPUCaps() const;
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** sources) const;

            Rect<long> SourceRect;
            DIPixelProvider& Provider;
            bool* Result;
        };

        template <class Command>
        void DrawableImage::addCommand(const Command& cmd)
        {
            if (pContext && pContext->GetControlContext())
                pContext->GetControlContext()->SetDIChangesRequired();

            if (cmd.ExecuteSWOnAddCommand(this))
                return;

            pQueue->AddCommand(cmd);

            if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
                pQueue->ExecuteCommandsAndWait();
        }

        // src: PC_PDB_2019 0x1422d9f10
        bool DrawableImage::GetPixels(DIPixelProvider& provider, const Rect<long>& sourceRect)
        {
            if (!Rect<long>(Size<long>(ISize.Width, ISize.Height)).Contains(sourceRect))
                return false;

            bool result;
            DICommand_GetPixels cmd(this, sourceRect, provider, &result);
            addCommand(cmd);

            return result;
        }
    }
}
}   // namespace f4m_1422d9f10
