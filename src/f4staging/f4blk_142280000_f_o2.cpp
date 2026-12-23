// src/f4staging/f4blk_142280000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14228f110
namespace f4m_14228f110 {
// src: PC_PDB_2019 0x14228f110
// Scaleform hash-set cached entry for a case-insensitive StringLH -> image-descriptor pointer node: stores the chain
// link and copies the node (adding a reference to the image; the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace Render
{
namespace Text
{
class ImageDesc
{
public:
    void AddRef() { ++RefCount; }

    void* pVTable;
    int RefCount;
};
}
}

template <class C>
class Ptr
{
public:
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }

    C* pObject;
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor> StringLHImageNode;

template <>
HashsetCachedNodeEntry<StringLHImageNode, StringLHImageNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHImageNode& key, __int64 next)
    : NextInChain(next), Value(key)
{
}
}
}   // namespace f4m_14228f110

// @f4 0x14228f160
namespace f4m_14228f160 {
// src: PC_PDB_2019 0x14228f160
// Scaleform hash-set cached entry for a case-insensitive StringLH -> image-descriptor pointer node, built from a node reference:
// stores the chain link and copies the referenced key and value (adding a reference to the image; the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace Render
{
namespace Text
{
class ImageDesc
{
public:
    void AddRef() { ++RefCount; }

    void* pVTable;
    int RefCount;
};
}
}

template <class C>
class Ptr
{
public:
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }

    C* pObject;
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor> StringLHImageNode;

template <>
HashsetCachedNodeEntry<StringLHImageNode, StringLHImageNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHImageNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace f4m_14228f160

// @f4 0x14228f1b0
namespace f4m_14228f1b0 {
// src: PC_PDB_2019 0x14228f1b0
// Scaleform hash-set cached entry for a case-insensitive StringLH -> image-descriptor pointer node: copy constructor (chain
// link, cached hash value and node, adding a reference to the image).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace Render
{
namespace Text
{
class ImageDesc
{
public:
    void AddRef() { ++RefCount; }

    void* pVTable;
    int RefCount;
};
}
}

template <class C>
class Ptr
{
public:
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }

    C* pObject;
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<Ptr<Render::Text::ImageDesc>, String::NoCaseHashFunctor> StringLHImageNode;

template <>
HashsetCachedNodeEntry<StringLHImageNode, StringLHImageNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace f4m_14228f1b0

// @f4 0x14228f220
namespace f4m_14228f220 {
void FUN_1421281b0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14228f220(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_1421281b0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14228f220

// @f4 0x14228f260
namespace f4m_14228f260 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14228f260(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14228f260

// @f4 0x14228f2b0
namespace f4m_14228f2b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ebf0(void*);

void* FUN_14228f2b0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_14228f2b0

// @f4 0x14228f440
namespace f4m_14228f440 {
extern void FUN_142124880(void);

int64_t FUN_14228f440(int64_t argument1,int64_t argument2)
{
  int *value1;

  FUN_142124880();
  if (*(int64_t *)(argument2 + 8) != 0) {
    value1 = (int *)(*(int64_t *)(argument2 + 8) + 8);
    *value1 = *value1 + 1;
  }
  *(uint64_t *)(argument1 + 8) = *(uint64_t *)(argument2 + 8);
  return argument1;
}
}   // namespace f4m_14228f440

// @f4 0x14228f480
namespace f4m_14228f480 {
extern void FUN_142124880(uint64_t, uint64_t);

int64_t FUN_14228f480(int64_t argument1,uint64_t *argument2)
{
  int *value1;
  int64_t *value2;
  int64_t value3;

  FUN_142124880((uint64_t)(argument1), (uint64_t)(*argument2));
  value2 = (int64_t *)argument2[1];
  value3 = *value2;
  if (value3 != 0) {
    value1 = (int *)(value3 + 8);
    *value1 = *value1 + 1;
  }
  *(int64_t *)(argument1 + 8) = *value2;
  return argument1;
}
}   // namespace f4m_14228f480

// @f4 0x14228f610
namespace f4m_14228f610 {
struct Object;

struct Object
{
    int m0; // +0x0
};

void FUN_1423f28c0(Object*);

void* FUN_14228f610(Object* apArg1)
{
    apArg1->m0 = 0;
    FUN_1423f28c0(apArg1);
    return apArg1;
}
}   // namespace f4m_14228f610

// @f4 0x14228f630
namespace f4m_14228f630 {
// Scaleform::RefCountImplCore vftable
extern const void* const DAT_142d274a0[];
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

        class BlurFilterImpl : public Filter
        {
        public:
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

        // The game's Render::GlowFilter vftable (DAT_142ee0228) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7GlowFilter.
        class __declspec(novtable) GlowFilter : public BlurFilterImpl
        {
        public:
            GlowFilter(float blurx = 6.0f, float blury = 6.0f, unsigned passes = 1);
        };
    }
}

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x14228f630
        GlowFilter::GlowFilter(float blurx, float blury, unsigned passes) : BlurFilterImpl(Filter_Glow)
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ee0228;
            Params.BlurX = blurx * 20.0f;
            Params.BlurY = blury * 20.0f;
            Params.Passes = passes;
            Params.Offset = Point<float>(0, 0);
            Params.Colors[0].SetRGBA(0xFF, 0, 0, 0xFF);
            Params.Strength = 2.0f;
        }
    }
}
}   // namespace f4m_14228f630

// @f4 0x14228f6d0
namespace f4m_14228f6d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_14228f6d0(Object* apArg1, void* apArg2)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace f4m_14228f6d0

// @f4 0x14228f6e0
namespace f4m_14228f6e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* FUN_14228f6e0(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_14228f6e0

// @f4 0x14228f700
namespace f4m_14228f700 {
struct Object;

struct Object
{
    void* m0; // +0x0
    __int64 m8; // +0x8
};


Object* FUN_14228f700(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = -1;
    return apArg1;
}
}   // namespace f4m_14228f700

// @f4 0x14228f720
namespace f4m_14228f720 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_14228f720(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace f4m_14228f720

// @f4 0x14228f730
namespace f4m_14228f730 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* FUN_14228f730(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_14228f730

// @f4 0x14228f750
namespace f4m_14228f750 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* FUN_14228f750(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace f4m_14228f750

// @f4 0x14228f760
namespace f4m_14228f760 {
// Scaleform::RefCountImplCore vftable
extern const void* const DAT_142d274a0[];
// Scaleform::Render::ShadowFilter vftable
extern const void* const DAT_142ee0208[];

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

        class BlurFilterImpl : public Filter
        {
        public:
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

        // The game's Render::ShadowFilter vftable (DAT_142ee0208) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7ShadowFilter.
        class __declspec(novtable) ShadowFilter : public BlurFilterImpl
        {
        public:
            ShadowFilter(float angle, float dist, float blurx, float blury, unsigned passes);
        };
    }
}

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x14228f760
        ShadowFilter::ShadowFilter(float angle, float dist, float blurx, float blury, unsigned passes) : BlurFilterImpl(Filter_Shadow)
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ee0208;
            Params.BlurX = blurx * 20.0f;
            Params.BlurY = blury * 20.0f;
            Params.Passes = passes;
            SetAngleDistance(angle, dist * 20.0f);
            Params.Colors[0].SetRGBA(0, 0, 0, 0xFF);
        }
    }
}
}   // namespace f4m_14228f760

// @f4 0x14228fed0
namespace f4m_14228fed0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_142292a20(void*, void*);

void FUN_14228fed0(Object* apArg1)
{
    FUN_142292a20(apArg1->m0, apArg1->m8);
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_14228fed0

// @f4 0x14228ff00
namespace f4m_14228ff00 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_142292a20(void*, void*);

void FUN_14228ff00(Object* apArg1)
{
    FUN_142292a20(apArg1->m0, apArg1->m8);
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_14228ff00

// @f4 0x14228ff50
namespace f4m_14228ff50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_142292a20(void*, void*);

void FUN_14228ff50(Object* apArg1)
{
    FUN_142292a20(apArg1->m0, apArg1->m8);
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_14228ff50

// @f4 0x14228ffa0
namespace f4m_14228ffa0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
void FUN_142292a20(void*, void*);

void FUN_14228ffa0(Object* apArg1)
{
    FUN_142292a20(apArg1->m0, apArg1->m8);
    DAT_146577eb0->vf12(apArg1->m0);
}
}   // namespace f4m_14228ffa0

// @f4 0x14228fff0
namespace f4m_14228fff0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    virtual void vf0(int);
};


void FUN_14228fff0(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        if (apArg1->m8 != 0)
        {
            Object2* value = apArg1->m0;
            apArg1->m8 = 0;
            value->vf0(1);
        }
        apArg1->m0 = 0;
    }
    apArg1->m8 = 0;
}
}   // namespace f4m_14228fff0
