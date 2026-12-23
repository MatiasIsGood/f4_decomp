// src/f4staging/f4blk_142320000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <string.h>
#include <new>

// @f4 0x1423284b0
namespace f4m_1423284b0 {
// Scaleform::RefCountImplCore vftable
extern const void* const DAT_142d274a0[];
// Scaleform::Render::BlurFilterImpl vftable
extern const void* const DAT_142ee01c8[];
// Scaleform::Render::BlurFilter vftable
extern const void* const DAT_142ee01e8[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void vf70();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile  int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
        void operator delete(void* p);
        void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        void operator delete(void* p, MemoryHeap* heap);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() : x(0), y(0) {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point(const Point& o) { SetPoint(o.x, o.y); }
            void SetPoint(T x_, T y_) { x = x_; y = y_; }
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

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

            Color() {}
            Color(const Color& c) { Raw = c.Raw; }
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_Blur,
            Filter_Shadow,
            Filter_Glow,
            Filter_Bevel
        };

        enum
        {
            BlurFilterParams_FilterTypeMask = 7,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_Highlight = 0x80
        };

        struct BlurFilterParams
        {
            BlurFilterParams(unsigned mode = Filter_Blur, unsigned passes = 1, float blurx = 100, float blury = 100, float strength = 1.0f)
                : Mode(mode), Passes(passes), BlurX(blurx), BlurY(blury), Strength(strength)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        class __declspec(novtable) BlurFilterImpl : public Filter
        {
        public:
            // DAT_142ee01c8 (BlurFilterImpl vftable) has no symbol-map name: it is stored by hand before Params is copied.
            BlurFilterImpl(FilterType type, const BlurFilterParams& params) : Filter(type), Params((*reinterpret_cast<const void* const**>(this) = DAT_142ee01c8, params)), Distance(0), Angle(0)
            {
            }
            BlurFilterImpl(FilterType type) : Filter(type), Params(), Distance(0), Angle(0)
            {
                Params.Mode = (Params.Mode & ~BlurFilterParams_FilterTypeMask) | type;
            }

            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        class Filter;

        // The game's Render::BlurFilter vftable (DAT_142ee01e8) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7BlurFilter.
        class __declspec(novtable) BlurFilter : public BlurFilterImpl
        {
        public:
            BlurFilter(const BlurFilterParams& params) : BlurFilterImpl(Filter_Blur, params)
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142ee01e8;
            }

            virtual Filter* Clone(MemoryHeap* heap) const;
        };
    }
}

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x1423284b0
        Filter* BlurFilter::Clone(MemoryHeap* heap) const
        {
            if (!heap)
                heap = DAT_146577eb0->GetAllocHeap(this);
            return new (heap) BlurFilter(Params);
        }
    }
}
}   // namespace f4m_1423284b0

// @f4 0x142328710
namespace f4m_142328710 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(size_t size, void* info = 0) = 0;
    virtual void V11() = 0;
    virtual void V12() = 0;
    virtual void V13() = 0;
    virtual void V14() = 0;
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr) = 0;
};

template <class T>
class Ptr {
public:
    T* pObject;
};

template <class T, int Stat>
class RefCountBase {
public:
    virtual ~RefCountBase() {}
    uint32_t RefCount;
    uint32_t pad0C;
};

namespace Render {

class Image;

template <class T>
class Point {
public:
    Point(const Point& other) : x(other.x), y(other.y) {}
    T x;
    T y;
};

class Color {
public:
    Color(const Color& other) : Raw(other.Raw) {}
    uint32_t Raw;
};

class DrawableImage {
public:
    enum ChannelBits {
        Channel_Red = 1
    };
};

enum FilterType {
    Filter_DisplacementMap = 0
};

class Filter : public RefCountBase<Filter, 2> {
public:
    virtual Filter* Clone(MemoryHeap* heap) const = 0;

    FilterType Type;
    bool Frozen;
};

class DisplacementMapFilter : public Filter {
public:
    enum DisplacementMode {
        Displacement_Wrap = 0
    };

    DisplacementMapFilter(
        Image* map,
        Point<float> mapPoint,
        DrawableImage::ChannelBits compx,
        DrawableImage::ChannelBits compy,
        DisplacementMode mode,
        float scalex,
        float scaley,
        Color color);

    virtual Filter* Clone(MemoryHeap* heap) const;

    static void* operator new(size_t size, MemoryHeap* heap) {
        return heap->Alloc(size, 0);
    }
    static void operator delete(void*, MemoryHeap*) {}

    Ptr<Image> DisplacementMap;
    Point<float> MapPoint;
    DrawableImage::ChannelBits ComponentX;
    DrawableImage::ChannelBits ComponentY;
    DisplacementMode Mode;
    float ScaleX;
    float ScaleY;
    Color ColorValue;
};

} // namespace Render
} // namespace Scaleform

extern "C" {
extern Scaleform::MemoryHeap* DAT_146577eb0;
}

// src: PC_PDB_2019 0x142328710
Scaleform::Render::Filter* Scaleform::Render::DisplacementMapFilter::Clone(Scaleform::MemoryHeap* heap) const {
    if (!heap) {
        heap = DAT_146577eb0->GetAllocHeap(this);
    }
    return new (heap) DisplacementMapFilter(
        DisplacementMap.pObject,
        MapPoint,
        ComponentX,
        ComponentY,
        Mode,
        ScaleX,
        ScaleY,
        ColorValue);
}
}   // namespace f4m_142328710

// @f4 0x1423287c0
namespace f4m_1423287c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Filters.cpp, FilterSet::Clone
// src: PC_PDB_2019 0x1423287c0
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void  Slot9() {}
    virtual void* Alloc(UPInt size, void* info);
    virtual void  Slot11() {}
    virtual void  Free(void* p);
    virtual void  Slot13() {}
    virtual void  Slot14() {}
    virtual MemoryHeap* GetHeapByAddress(const void* p);
};

class RefCountImplCore
{
protected:
    volatile int RefCount;
public:
    virtual ~RefCountImplCore() {}
    RefCountImplCore() : RefCount(1) {}
};

class RefCountVImpl : public RefCountImplCore
{
public:
    void Release();
};

namespace Render {

class Filter : public RefCountVImpl
{
public:
    virtual ~Filter() {}
    virtual Filter* Clone(MemoryHeap* heap) const = 0;
};

class CacheAsBitmapFilter;

template<class T>
class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(T& r) : pObject(&r) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

class FilterSet : public RefCountImplCore
{
public:
    struct ArrayData { Filter** Data; UPInt Size; UPInt Capacity; ArrayData() : Data(0), Size(0), Capacity(0) {} };
    ArrayData Filters;
    bool Frozen;
    bool CacheAsBitmap;
    CacheAsBitmapFilter* pCacheAsBitmapFilter;

    FilterSet() : Frozen(false), CacheAsBitmap(false), pCacheAsBitmapFilter(0) {}
    void AddFilter(Filter* f);
    FilterSet* Clone(bool deepCopy, MemoryHeap* heap) const;
};

}}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform { namespace Render {

FilterSet* FilterSet::Clone(bool deepCopy, MemoryHeap* heap) const
{
    if (!heap)
        heap = DAT_146577eb0->GetHeapByAddress(this);

    FilterSet* newSet = (FilterSet*)heap->Alloc(sizeof(FilterSet), 0);
    if (newSet)
        new (newSet) FilterSet;
    if (!newSet)
        return 0;

    newSet->CacheAsBitmap = CacheAsBitmap;

    for (UPInt i = 0; i < Filters.Size; i++)
    {
        if (deepCopy)
        {
            Ptr<Filter> newFilter = *Filters.Data[i]->Clone(heap);
            newSet->AddFilter(newFilter);
        }
        else
        {
            newSet->AddFilter(Filters.Data[i]);
        }
    }
    return newSet;
}

}}
}   // namespace f4m_1423287c0

// @f4 0x1423288d0
namespace f4m_1423288d0 {
// Scaleform::RefCountImplCore vftable
extern const void* const DAT_142d274a0[];
// Scaleform::Render::BlurFilterImpl vftable
extern const void* const DAT_142ee01c8[];
// Scaleform::Render::GlowFilter vftable
extern const void* const DAT_142ee0228[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void vf70();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile  int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
        void operator delete(void* p);
        void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
        void operator delete(void* p, MemoryHeap* heap);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() : x(0), y(0) {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point(const Point& o) { SetPoint(o.x, o.y); }
            void SetPoint(T x_, T y_) { x = x_; y = y_; }
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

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

            Color() {}
            Color(const Color& c) { Raw = c.Raw; }
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_Blur,
            Filter_Shadow,
            Filter_Glow,
            Filter_Bevel
        };

        enum
        {
            BlurFilterParams_FilterTypeMask = 7,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_Highlight = 0x80
        };

        struct BlurFilterParams
        {
            BlurFilterParams(unsigned mode = Filter_Blur, unsigned passes = 1, float blurx = 100, float blury = 100, float strength = 1.0f)
                : Mode(mode), Passes(passes), BlurX(blurx), BlurY(blury), Strength(strength)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        class __declspec(novtable) BlurFilterImpl : public Filter
        {
        public:
            // DAT_142ee01c8 (BlurFilterImpl vftable) has no symbol-map name: it is stored by hand before Params is copied.
            BlurFilterImpl(FilterType type, const BlurFilterParams& params) : Filter(type), Params((*reinterpret_cast<const void* const**>(this) = DAT_142ee01c8, params)), Distance(0), Angle(0)
            {
            }
            BlurFilterImpl(FilterType type) : Filter(type), Params(), Distance(0), Angle(0)
            {
                Params.Mode = (Params.Mode & ~BlurFilterParams_FilterTypeMask) | type;
            }

            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        class Filter;

        // The game's Render::GlowFilter vftable (DAT_142ee0228) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7GlowFilter.
        class __declspec(novtable) GlowFilter : public BlurFilterImpl
        {
        public:
            GlowFilter(const BlurFilterParams& params) : BlurFilterImpl(Filter_Glow, params)
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142ee0228;
            }

            virtual Filter* Clone(MemoryHeap* heap) const;
        };
    }
}

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x1423288d0
        Filter* GlowFilter::Clone(MemoryHeap* heap) const
        {
            if (!heap)
                heap = DAT_146577eb0->GetAllocHeap(this);
            return new (heap) GlowFilter(Params);
        }
    }
}
}   // namespace f4m_1423288d0

// @f4 0x142328ba0
namespace f4m_142328ba0 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array (SF_Array.h): inserting one element; later elements move up by one.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

class RefCountVImpl
{
public:
    // RefCountVImpl::AddRef and Release; the shared symbol list does not name these two yet.
    void FUN_14210ebf0();
    void FUN_14210ec90();
    void AddRef() { FUN_14210ebf0(); }
    void Release() { FUN_14210ec90(); }
};

namespace Render {
class Filter : public RefCountVImpl
{
};
}

// src: PC_PDB_2019 0x142328ba0
template void ArrayBase<ArrayData<Ptr<Render::Filter>, AllocatorGH<Ptr<Render::Filter>, 2>, ArrayDefaultPolicy> >::InsertAt(UPInt index, const ValueType& val);

}
}   // namespace f4m_142328ba0

// @f4 0x142328fa0
namespace f4m_142328fa0 {
// memmove (the game calls it through this unnamed CRT thunk)
extern "C" void* FUN_142936d6e(void* dest, const void* src, unsigned __int64 count);

// Scaleform::Render::CacheAsBitmapFilter vftable
extern const void* const DAT_142eeafd8[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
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

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return DAT_146577eb0->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
        template <class R>
        Ptr(const Ptr<R>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
        ~Ptr() { if (pObject) pObject->Release(); }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        operator C*() const { return pObject; }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorGH
    {
        static void Destruct(T* p) { p->~T(); }
        static void Construct(void* p, const T& source) { ::new (p) T(source); }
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
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        void Clear() { Data.ResizeNoConstruct(&Data, 0); }
        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        void PushBack(const ValueType& val)
        {
            Data.ResizeNoConstruct(&Data, Data.Size + 1);
            ArrayData::AllocatorType::Construct(&Data.Data[Data.Size - 1], val);
        }
        void RemoveAt(UPInt index)
        {
            if (Data.Size == 1)
                Clear();
            else
            {
                ArrayData::AllocatorType::Destruct(Data.Data + index);
                FUN_142936d6e(Data.Data + index, Data.Data + 1 + index, sizeof(ValueType) * (Data.Size - 1 - index));
                --Data.Size;
            }
        }

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    struct ArrayDataGH : public ArrayData<T, AllocatorGH<T, SID>, SizePolicy>
    {
        typedef T ValueType;
        typedef AllocatorGH<T, SID> AllocatorType;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class Array : public ArrayBase<ArrayDataGH<T, SID, SizePolicy> >
    {
    };

    namespace Render
    {
        enum FilterType
        {
            Filter_None,
            Filter_CacheAsBitmap = 11
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        // The game's CacheAsBitmapFilter vftable (DAT_142eeafd8) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) CacheAsBitmapFilter : public Filter
        {
        public:
            CacheAsBitmapFilter() : Filter(Filter_CacheAsBitmap) { *reinterpret_cast<const void* const**>(this) = DAT_142eeafd8; }
        };

        class FilterSet : public RefCountBaseV<FilterSet, 2>
        {
        public:
            void RemoveFilter(Filter* filter);

            Array<Ptr<Filter>, 2, ArrayDefaultPolicy> Filters;
            bool Frozen;
            bool CacheAsBitmap;
            Ptr<CacheAsBitmapFilter> pCacheAsBitmapFilter;
        };

        // src: PC_PDB_2019 0x142328fa0
        void FilterSet::RemoveFilter(Filter* filter)
        {
            for (UPInt i = 0; i < Filters.GetSize(); i++)
            {
                if (Filters[i] == filter)
                {
                    Filters.RemoveAt(i);
                    i--;
                }
            }
            if (Filters.GetSize() == 0 && CacheAsBitmap)
            {
                if (!pCacheAsBitmapFilter)
                    pCacheAsBitmapFilter = *new CacheAsBitmapFilter();
                Filters.PushBack(pCacheAsBitmapFilter);
            }
        }
    }
}
}   // namespace f4m_142328fa0
