// src/f4staging/f4blk_142130000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142136d10
namespace f4m_142136d10 {
// Scaleform::Render::TextureGlyph vftable
extern const void* const DAT_142eba348[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        RefCountImplCore(const RefCountImplCore&) : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr(const Ptr& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }

        C* pObject;
    };

    namespace Render
    {
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
        };

        template <class T>
        class __declspec(align(16)) Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}
            Rect(const Rect& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }

            T x1, y1, x2, y2;
        };

        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(const Point& pt) { SetPoint(pt.x, pt.y); }
            void SetPoint(T x_, T y_) { x = x_; y = y_; }

            T x, y;
        };

        // The game's TextureGlyph vftable (DAT_142eba348) has no symbol-map name,
        // so the copy ctor stores it by hand.
        struct __declspec(novtable) TextureGlyph : public RefCountBase<TextureGlyph, 2>
        {
            TextureGlyph() : pImage((*reinterpret_cast<const void* const**>(this) = DAT_142eba348, (Image*)0)), BindIndex(~0u) {}
            TextureGlyph(const TextureGlyph& __that);

            Ptr<Image> pImage;
            Rect<float> UvBounds;
            Point<float> UvOrigin;
            unsigned int BindIndex;
        };

    }

    typedef unsigned __int64 UPInt;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Construct(void* p) { ::new (p) T(); }
        static void ConstructArray(void* p, UPInt count)
        {
            unsigned char* pdata = (unsigned char*)p;
            for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
                Construct(pdata);
        }
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(UPInt newSize);
    };

    // src: PC_PDB_2019 0x142136d10
    template <>
    void ArrayData<Render::TextureGlyph, AllocatorLH<Render::TextureGlyph, 261>, ArrayDefaultPolicy>::Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            AllocatorLH<Render::TextureGlyph, 261>::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
}
}   // namespace f4m_142136d10
