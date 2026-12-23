// src/f4staging/f4blk_1423d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <new>

// @f4 0x1423db090
namespace f4m_1423db090 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423db090(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423db090

// @f4 0x1423db0b0
namespace f4m_1423db0b0 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423db0b0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423db0b0

// @f4 0x1423db0d0
namespace f4m_1423db0d0 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423db0d0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423db0d0

// @f4 0x1423db0f0
namespace f4m_1423db0f0 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423db0f0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423db0f0

// @f4 0x1423db110
namespace f4m_1423db110 {
void FUN_1420be0d0(void*);

void* FUN_1423db110(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1423db110

// @f4 0x1423db130
namespace f4m_1423db130 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423db130(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423db130

// @f4 0x1423db150
namespace f4m_1423db150 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423db150(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423db150

// @f4 0x1423db170
namespace f4m_1423db170 {
extern "C" void FUN_142081560(void* self, void* obj);
extern "C" void FUN_1420c6790(void* self);

struct RefCounted_1423ba2c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

extern "C" void FUN_1423db170(void* self, RefCounted_1423ba2c0** objPtr)
{
    RefCounted_1423ba2c0* obj = *objPtr;
    if (obj != nullptr) {
        obj->flags = (obj->flags + 1) & 0x8fbfffff;
    }
    FUN_142081560(self, obj);
    if (obj != nullptr && (reinterpret_cast<uintptr_t>(obj) & 1) == 0) {
        uint32_t flags = obj->flags;
        if ((flags & 0x3fffff) != 0) {
            obj->flags = flags - 1;
            FUN_1420c6790(obj);
        }
    }
}
}   // namespace f4m_1423db170

// @f4 0x1423db4b0
namespace f4m_1423db4b0 {
// FUN_1423db4b0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db4b0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423db4b0 a_pred);

void FUN_1423db4b0(void* a_first, void* a_last, Less_1423db4b0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db4b0

// @f4 0x1423db4c0
namespace f4m_1423db4c0 {
// FUN_1423db4c0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db4c0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423db4c0 a_pred);

void FUN_1423db4c0(void* a_first, void* a_last, Less_1423db4c0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db4c0

// @f4 0x1423db4d0
namespace f4m_1423db4d0 {
// FUN_1423db4d0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db4d0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423db4d0 a_pred);

void FUN_1423db4d0(void* a_first, void* a_last, Less_1423db4d0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db4d0

// @f4 0x1423db4e0
namespace f4m_1423db4e0 {
// FUN_1423db4e0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db4e0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423db4e0 a_pred);

void FUN_1423db4e0(void* a_first, void* a_last, Less_1423db4e0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db4e0

// @f4 0x1423db4f0
namespace f4m_1423db4f0 {
// FUN_1423db4f0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db4f0 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423db4f0 a_pred);

void FUN_1423db4f0(void* a_first, void* a_last, Less_1423db4f0 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db4f0

// @f4 0x1423db500
namespace f4m_1423db500 {
// FUN_1423db500: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db500 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423db500 a_pred);

void FUN_1423db500(void* a_first, void* a_last, Less_1423db500 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db500

// @f4 0x1423db510
namespace f4m_1423db510 {
// FUN_1423db510: a sort entry point: passes the range and the (empty) comparison object on to FUN_1420be0d0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db510 {
};

void FUN_1420be0d0(void* a_first, void* a_last, Less_1423db510 a_pred);

void FUN_1423db510(void* a_first, void* a_last, Less_1423db510 a_pred)
{
    FUN_1420be0d0(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db510

// @f4 0x1423db520
namespace f4m_1423db520 {
struct Counted_1423db520
{
    char pad00[0x20];
    uint32_t refs;
};

struct Holder_1423db520 { char pad[1]; };
struct Target_1423db520 { char pad[1]; };

void FUN_142081560(Target_1423db520* target, Counted_1423db520* value);
void FUN_1420c6790(Counted_1423db520* value);

Holder_1423db520* FUN_1423db520(Holder_1423db520* self, Target_1423db520* target, Counted_1423db520** slot)
{
    FUN_142081560(target, *slot);
    Counted_1423db520* value = *slot;
    if (value)
    {
        if ((uintptr_t)value & 1)
        {
            *slot = (Counted_1423db520*)((uintptr_t)value - 1);
            return self;
        }
        if (value->refs & 0x3fffff)
        {
            --value->refs;
            FUN_1420c6790(value);
        }
    }
    return self;
}
}   // namespace f4m_1423db520

// @f4 0x1423db640
namespace f4m_1423db640 {
// Scaleform::RefCountImplCore vftable
extern const void* const DAT_142d274a0[];
// Scaleform::Render::BevelFilter vftable
extern const void* const DAT_142eeaf98[];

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

        // The game's Render::BevelFilter vftable (DAT_142eeaf98) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7BevelFilter.
        class __declspec(novtable) BevelFilter : public BlurFilterImpl
        {
        public:
            BevelFilter(float blurx = 4.0f, float blury = 4.0f, unsigned passes = 1);
        };
    }
}

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x1423db640
        BevelFilter::BevelFilter(float blurx, float blury, unsigned passes) : BlurFilterImpl(Filter_Bevel)
        {
    *reinterpret_cast<const void* const**>(this) = DAT_142eeaf98;
    Params.BlurX = blurx * 20.0f;
    Params.BlurY = blury * 20.0f;
    Params.Passes = passes;
    SetAngleDistance(0.7853982f, 80.0f);
    Params.Mode |= BlurFilterParams_Inner | BlurFilterParams_Highlight;
    Params.Colors[0].SetRGBA(0, 0, 0, 0xFF);
    Params.Colors[1].SetRGBA(0xFF, 0xFF, 0xFF, 0xFF);
        }
    }
}
}   // namespace f4m_1423db640

// @f4 0x1423db750
namespace f4m_1423db750 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e5c0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423db750();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423db750()
{
    FUN_142166e80(this);
    vftable = DAT_142f0e5c0;
    return this;
}
}   // namespace f4m_1423db750

// @f4 0x1423db780
namespace f4m_1423db780 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e540[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423db780();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423db780()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0e540;
    return this;
}
}   // namespace f4m_1423db780

// @f4 0x1423db7b0
namespace f4m_1423db7b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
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
    virtual void* vf10(int, int);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142f0e490[];
void FUN_14210ec90(void*);
void FUN_142166f40(void*);
void* FUN_1423db640(void*, float, float, int);

void* FUN_1423db7b0(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m40 = 0;
    (&apArg1->m0)[0] = DAT_142f0e490;
    void* result2 = DAT_146577eb0->vf10(0 + 0x48, 0);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = FUN_1423db640(result2, 4.0f, 4.0f, 0 + 1);
        value4 = result3;
    }
    if (apArg1->m40 != 0)
    {
        FUN_14210ec90(apArg1->m40);
    }
    apArg1->m40 = value4;
    return apArg1;
}
}   // namespace f4m_1423db7b0

// @f4 0x1423db830
namespace f4m_1423db830 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e430[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423db830();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423db830()
{
    FUN_142166e80(this);
    vftable = DAT_142f0e430;
    return this;
}
}   // namespace f4m_1423db830

// @f4 0x1423db860
namespace f4m_1423db860 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e3b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423db860();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423db860()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0e3b0;
    return this;
}
}   // namespace f4m_1423db860

// @f4 0x1423db890
namespace f4m_1423db890 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	volatile unsigned __int64 uiValue;
};
extern void* DAT_142f0e310[];
void FUN_142166f40(Object* apThis);

Object* FUN_1423db890(Object* apThis)
{
	FUN_142166f40(apThis);
	apThis->pVtable = DAT_142f0e310;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_1423db890

// @f4 0x1423db8c0
namespace f4m_1423db8c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e6c0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423db8c0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423db8c0()
{
    FUN_142166e80(this);
    vftable = DAT_142f0e6c0;
    return this;
}
}   // namespace f4m_1423db8c0

// @f4 0x1423db8f0
namespace f4m_1423db8f0 {
extern "C" void FUN_14205f840(void* self);
extern "C" void* DAT_142f0e720;

struct Cls_1423db8f0 {
    void* vtable;
    uint8_t unk08[0x48];
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
};

extern "C" Cls_1423db8f0* FUN_1423db8f0(Cls_1423db8f0* self)
{
    FUN_14205f840(self);
    self->vtable = &DAT_142f0e720;
    self->unk50 = 3;
    self->unk54 = 1;
    self->unk58 = 2;
    return self;
}
}   // namespace f4m_1423db8f0

// @f4 0x1423db930
namespace f4m_1423db930 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e7f0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423db930();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423db930()
{
    FUN_142166e80(this);
    vftable = DAT_142f0e7f0;
    return this;
}
}   // namespace f4m_1423db930

// @f4 0x1423db960
namespace f4m_1423db960 {
// Constructor: runs the base constructor, installs the vtable and names the three modes "full", "inner", "outer".
// src: reasoned name unknown; kept as the placeholder.

struct Object1423db960 {
    const void* vtable;
    uint8_t unk08[0x48];
    const char* fullName;
    const char* innerName;
    const char* outerName;
};

extern uint8_t DAT_142f0e850[];   // the class vtable

void FUN_14205f840(Object1423db960* object);   // base constructor

Object1423db960* FUN_1423db960(Object1423db960* object)
{
    FUN_14205f840(object);
    object->vtable = DAT_142f0e850;
    object->fullName = "full";
    object->innerName = "inner";
    object->outerName = "outer";
    return object;
}
}   // namespace f4m_1423db960

// @f4 0x1423db9b0
namespace f4m_1423db9b0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ea40[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423db9b0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423db9b0()
{
    FUN_142166e80(this);
    vftable = DAT_142f0ea40;
    return this;
}
}   // namespace f4m_1423db9b0

// @f4 0x1423db9e0
namespace f4m_1423db9e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e9c0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423db9e0();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423db9e0()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0e9c0;
    return this;
}
}   // namespace f4m_1423db9e0

// @f4 0x1423dba10
namespace f4m_1423dba10 {
// Scaleform::RefCountImplCore vftable
extern const void* const DAT_142d274a0[];
// Scaleform::Render::BlurFilter vftable
extern const void* const DAT_142ee01e8[];
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter vftable
extern const void* const DAT_142f0e920[];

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
            BlurFilterParams_FilterTypeMask = 7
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

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        // The game's Render::BlurFilter vftable (DAT_142ee01e8) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7BlurFilter.
        class __declspec(novtable) BlurFilter : public BlurFilterImpl
        {
        public:
            __forceinline BlurFilter(float blurx = 80.0f, float blury = 80.0f, unsigned passes = 1) : BlurFilterImpl(Filter_Blur)
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142ee01e8;
                Params.BlurX = blurx;
                Params.BlurY = blury;
                Params.Passes = passes;
            }
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            namespace InstanceTraits
            {
                class Traits;
            }

            // Stand-in without virtuals: the AS3 vftables have no symbol-map names,
            // so the BlurFilter ctor stores its vftable (DAT_142f0e920) by hand.
            class GASRefCountBase
            {
            public:
                const void* const* vfptr;
                void* pRCCRaw;
                unsigned __int64 RefCountRaw;
                void* pNextRoot;
                unsigned int RefCount;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public GASRefCountBase
                    {
                    protected:
                        Object(InstanceTraits::Traits& t);

                    public:
                        void* pTraits;
                        void* pDynAttrsTable;
                        void* pUserDataHolder;
                    };
                }

                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    protected:
                        BitmapFilter(InstanceTraits::Traits& t) : fl::Object(t) {}

                    public:
                        Ptr<Render::Filter> FilterData;
                    };

                    class BlurFilter : public BitmapFilter
                    {
                    protected:
                        BlurFilter(InstanceTraits::Traits& t);
                    };

                    // src: PC_PDB_2019 0x1423dba10
                    BlurFilter::BlurFilter(InstanceTraits::Traits& t) : BitmapFilter(t)
                    {
                        vfptr = DAT_142f0e920;
                        FilterData = new Render::BlurFilter();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423dba10

// @f4 0x1423dbb00
namespace f4m_1423dbb00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ebc0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423dbb00();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423dbb00()
{
    FUN_142166e80(this);
    vftable = DAT_142f0ebc0;
    return this;
}
}   // namespace f4m_1423dbb00

// @f4 0x1423dbb30
namespace f4m_1423dbb30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0eb40[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423dbb30();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423dbb30()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0eb40;
    return this;
}
}   // namespace f4m_1423dbb30

// @f4 0x1423dbb60
namespace f4m_1423dbb60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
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
    virtual void* vf10(int, int);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142f0eaa0[];
void FUN_14210ec90(void*);
void FUN_142166f40(void*);
void* FUN_142327a50(void*);

void* FUN_1423dbb60(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m40 = 0;
    (&apArg1->m0)[0] = DAT_142f0eaa0;
    void* result2 = DAT_146577eb0->vf10(0 + 0x68, 0);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = FUN_142327a50(result2);
        value4 = result3;
    }
    if (apArg1->m40 != 0)
    {
        FUN_14210ec90(apArg1->m40);
    }
    apArg1->m40 = value4;
    return apArg1;
}
}   // namespace f4m_1423dbb60

// @f4 0x1423dbbd0
namespace f4m_1423dbbd0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142166e80(ConstructedObject* object);

extern const char DAT_142f0ec20;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1423dbbd0(ConstructedObject* object)
{
    FUN_142166e80(object);
    object->vtable = &DAT_142f0ec20;
    return object;
}
}   // namespace f4m_1423dbbd0

// @f4 0x1423dbc00
namespace f4m_1423dbc00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0eda0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423dbc00();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423dbc00()
{
    FUN_142166e80(this);
    vftable = DAT_142f0eda0;
    return this;
}
}   // namespace f4m_1423dbc00

// @f4 0x1423dbc30
namespace f4m_1423dbc30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ed20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423dbc30();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423dbc30()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0ed20;
    return this;
}
}   // namespace f4m_1423dbc30

// @f4 0x1423dbc60
namespace f4m_1423dbc60 {
// src: PC_PDB_2019 0x1423dbc60

extern "C" void  FUN_14210ec90(void* p);
extern "C" void* DAT_146577eb0;
extern "C" char  DAT_142f0ec80[];   // fl_filters::DisplacementMapFilter vftable

// -------------------- AS3 side --------------------
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits {};
}
namespace Instances {
namespace fl {
class Object {
    void* m_vptr;
protected:
    Object(InstanceTraits::Traits& t);
};
}
namespace fl_filters {

class DisplacementMapFilter : public fl::Object {
public:
    char   pad[0x40 - 0x08];
    void*  m_pFilter;   // +0x40
    void*  MapBitmap;   // +0x48

    // ??0DisplacementMapFilter@fl_filters@Instances@AS3@GFx@Scaleform@@IEAA@AEAVTraits@InstanceTraits@345@@Z
    DisplacementMapFilter(InstanceTraits::Traits& t);
};

}
}
}
}
}

// -------------------- Render side --------------------
namespace Scaleform {
namespace Render {

class Image;

template <class T> class Point {
public:
    Point() : X(T(0)), Y(T(0)) {}
    Point(const Point& o) : X(o.X), Y(o.Y) {}
    T X, Y;
};

namespace DrawableImage { enum ChannelBits { CH_0 = 0, CH_1 = 1 }; }

class Color {
public:
    Color() : value(0) {}
    Color(const Color& o) : value(o.value) {}
    unsigned int value;
};

class DisplacementMapFilter {
public:
    enum DisplacementMode { DM_WRAP = 0, DM_CLAMP = 1 };
    // ??0DisplacementMapFilter@Render@Scaleform@@QEAA@PEAVImage@12@V?$Point@M@12@W4ChannelBits@DrawableImage@12@2W4DisplacementMode@012@MMVColor@12@@Z
    DisplacementMapFilter(Image*, Point<float>, DrawableImage::ChannelBits,
                          DrawableImage::ChannelBits, DisplacementMode, float, float, Color) throw();
};

}
}

// -------------------- target --------------------
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_filters {

DisplacementMapFilter::DisplacementMapFilter(InstanceTraits::Traits& t)
    : fl::Object(t)
{
    m_pFilter = 0;
    *(void**)this = DAT_142f0ec80;
    void** pMap = &MapBitmap;
    *pMap = 0;

    void* heap = DAT_146577eb0;
    typedef void* (__fastcall *AllocFn)(void*, unsigned, unsigned);
    void* mem = ((AllocFn)(*(void***)heap)[0x50/8])(heap, 0x40, 0);

    void* newFilter = 0;
    if (mem) {
        Scaleform::Render::Point<float> pt;
        Scaleform::Render::Color col;
        newFilter = new (mem) Scaleform::Render::DisplacementMapFilter(
            (Scaleform::Render::Image*)0, pt,
            Scaleform::Render::DrawableImage::CH_1,
            Scaleform::Render::DrawableImage::CH_1,
            Scaleform::Render::DisplacementMapFilter::DM_WRAP, 0.0f, 0.0f, col);
    }

    void* old = m_pFilter;
    if (old) FUN_14210ec90(old);
    m_pFilter = newFilter;
}

}
}
}
}
}
}   // namespace f4m_1423dbc60

// @f4 0x1423dbd10
namespace f4m_1423dbd10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ee00[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423dbd10();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423dbd10()
{
    FUN_142166e80(this);
    vftable = DAT_142f0ee00;
    return this;
}
}   // namespace f4m_1423dbd10

// @f4 0x1423dbd40
namespace f4m_1423dbd40 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
};
extern void* DAT_142f0ee60[];
void FUN_14205f840(Object* apThis);
extern void* DAT_142dfe890[];
extern void* DAT_142dd92dc[];
extern void* DAT_142f0ef28[];
extern void* DAT_142df56c8[];

Object* FUN_1423dbd40(Object* apThis)
{
	FUN_14205f840(apThis);
	apThis->pVtable = DAT_142f0ee60;
	apThis->pVtable50 = DAT_142dfe890;
	apThis->pVtable58 = DAT_142dd92dc;
	apThis->pVtable60 = DAT_142f0ef28;
	apThis->pVtable68 = DAT_142df56c8;
	return apThis;
}
}   // namespace f4m_1423dbd40

// @f4 0x1423dbd90
namespace f4m_1423dbd90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0f050[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423dbd90();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423dbd90()
{
    FUN_142166e80(this);
    vftable = DAT_142f0f050;
    return this;
}
}   // namespace f4m_1423dbd90

// @f4 0x1423dbdc0
namespace f4m_1423dbdc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0efd0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423dbdc0();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423dbdc0()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0efd0;
    return this;
}
}   // namespace f4m_1423dbdc0

// @f4 0x1423dbdf0
namespace f4m_1423dbdf0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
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
    virtual void* vf10(int, int);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142f0ef30[];
void FUN_14210ec90(void*);
void FUN_142166f40(void*);
void* FUN_14228f760(void*, float, float, float, float, int);

void* FUN_1423dbdf0(Object* apArg1)
{
    FUN_142166f40(apArg1);
    apArg1->m40 = 0;
    (&apArg1->m0)[0] = DAT_142f0ef30;
    void* result2 = DAT_146577eb0->vf10(0 + 0x48, 0);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = FUN_14228f760(result2, 0.7853982f, 4.0f, 4.0f, 4.0f, 1);
        value4 = result3;
    }
    if (apArg1->m40 != 0)
    {
        FUN_14210ec90(apArg1->m40);
    }
    apArg1->m40 = value4;
    return apArg1;
}
}   // namespace f4m_1423dbdf0

// @f4 0x1423dbe80
namespace f4m_1423dbe80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0f1d0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423dbe80();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423dbe80()
{
    FUN_142166e80(this);
    vftable = DAT_142f0f1d0;
    return this;
}
}   // namespace f4m_1423dbe80

// @f4 0x1423dbeb0
namespace f4m_1423dbeb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0f150[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423dbeb0();
};
// Base class constructor.
void FUN_142166ee0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423dbeb0()
{
    FUN_142166ee0(this);
    vftable = DAT_142f0f150;
    return this;
}
}   // namespace f4m_1423dbeb0

// @f4 0x1423dbee0
namespace f4m_1423dbee0 {
// Scaleform::RefCountImplCore vftable
extern const void* const DAT_142d274a0[];
// Scaleform::Render::GlowFilter vftable
extern const void* const DAT_142ee0228[];
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter vftable
extern const void* const DAT_142f0f0b0[];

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
            BlurFilterParams_FilterTypeMask = 7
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

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        // The game's Render::GlowFilter vftable (DAT_142ee0228) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7GlowFilter.
        class __declspec(novtable) GlowFilter : public BlurFilterImpl
        {
        public:
            __forceinline GlowFilter(float blurx = 120.0f, float blury = 120.0f, float strength = 2.0f, unsigned passes = 1) : BlurFilterImpl(Filter_Glow)
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142ee0228;
                Params.BlurX = blurx;
                Params.BlurY = blury;
                Params.Passes = passes;
                Params.Offset = Point<float>(0, 0);
                Params.Colors[0].SetRGBA(0xFF, 0, 0, 0xFF);
                Params.Strength = strength;
            }
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            namespace InstanceTraits
            {
                class Traits;
            }

            // Stand-in without virtuals: the AS3 vftables have no symbol-map names,
            // so the GlowFilter ctor stores its vftable (DAT_142f0f0b0) by hand.
            class GASRefCountBase
            {
            public:
                const void* const* vfptr;
                void* pRCCRaw;
                unsigned __int64 RefCountRaw;
                void* pNextRoot;
                unsigned int RefCount;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public GASRefCountBase
                    {
                    protected:
                        Object(InstanceTraits::Traits& t);

                    public:
                        void* pTraits;
                        void* pDynAttrsTable;
                        void* pUserDataHolder;
                    };
                }

                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    protected:
                        BitmapFilter(InstanceTraits::Traits& t) : fl::Object(t) {}

                    public:
                        Ptr<Render::Filter> FilterData;
                    };

                    class GlowFilter : public BitmapFilter
                    {
                    protected:
                        GlowFilter(InstanceTraits::Traits& t);
                    };

                    // src: PC_PDB_2019 0x1423dbee0
                    GlowFilter::GlowFilter(InstanceTraits::Traits& t) : BitmapFilter(t)
                    {
                        vfptr = DAT_142f0f0b0;
                        FilterData = new Render::GlowFilter();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423dbee0

// @f4 0x1423dbff0
namespace f4m_1423dbff0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0f230[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1423dbff0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1423dbff0()
{
    FUN_142166e80(this);
    vftable = DAT_142f0f230;
    return this;
}
}   // namespace f4m_1423dbff0
