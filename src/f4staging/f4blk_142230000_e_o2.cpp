// src/f4staging/f4blk_142230000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14223e370
namespace f4m_14223e370 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display { 
class BitmapData
{
};
}}

// src: PC_PDB_2019 0x14223e370
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::BitmapData, 20, 2, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223e370

// @f4 0x14223e5b0
namespace f4m_14223e5b0 {
struct ResultHolder140000000_14223e5b0
{
    void* unk00;
};

struct SourceObject140000000_14223e5b0
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    void* handler;
};

struct CreatedObject140000000_14223e5b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

void* FUN_1421abe60(void* arg0, const char* name, uint32_t flags, uint32_t unk);

ResultHolder140000000_14223e5b0* FUN_14223e5b0(ResultHolder140000000_14223e5b0* result, SourceObject140000000_14223e5b0* source)
{
    void* handler = source->handler;
    void* object = FUN_1421abe60(handler, "null", 4, 0);
    result->unk00 = object;
    ++((CreatedObject140000000_14223e5b0*)object)->refCount;
    return result;
}
}   // namespace f4m_14223e5b0

// @f4 0x14223e740
namespace f4m_14223e740 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class StringManager;
			namespace Instances { namespace fl_display { class DisplayObject; } }

			class Value
			{
			public:
				Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
				{
					uint32_t f = other.Flags;
					if (static_cast<int32_t>(f & 0x1F) > 9) {
						if (other.IsWeakRef())
							other.AddRefWeakRef();
						else
							other.AddRefInternal();
					}
				}

				static const Value& GetUndefined();

				int8_t GetKind() const { return static_cast<int8_t>(Flags & 0x1F); }
				static bool IsRefCounted(int8_t kind) { return kind > 9; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

				struct VU { void* first; void* second; };

				uint32_t Flags;  // 00
				void* Bonus;     // 08
				VU value;        // 10

			private:
				void AddRefWeakRef() const;
				void AddRefInternal() const;
			};

			namespace Impl
			{
				template <class T, size_t N, size_t M, class R> Value GetMethodDefArg(StringManager& sm);

				// src: PC_PDB_2019 0x14223e740
				template <>
				Value GetMethodDefArg<Instances::fl_display::DisplayObject, 20, 0, const Value&>(StringManager&)
				{
					return Value::GetUndefined();
				}
			}
		}
	}
}
}   // namespace f4m_14223e740

// @f4 0x14223eb90
namespace f4m_14223eb90 {
// addr: 0x14223eb90
// src: Fallout symbol name and disassembly

struct ASString_14223eb90
{
    void* value;
    ASString_14223eb90(void* p) : value(p) {}
    ASString_14223eb90(const ASString_14223eb90& o) : value(o.value) {}
};

struct StringManager_14223eb90
{
    uint8_t unk00[0x208];
    void* unk208;
};

extern "C" void* FUN_1421abe60(void* a, const char* b, uint32_t c, void* d);

struct Holder_14223eb90
{
    static ASString_14223eb90 FUN_14223eb90(StringManager_14223eb90& mgr);
};

ASString_14223eb90 Holder_14223eb90::FUN_14223eb90(StringManager_14223eb90& mgr)
{
    void* m = mgr.unk208;
    ASString_14223eb90 s(FUN_1421abe60(m, "evenOdd", 7, 0));
    ++(*(uint32_t*)((char*)s.value + 0x18));
    return s;
}
}   // namespace f4m_14223eb90

// @f4 0x14223ee40
namespace f4m_14223ee40 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    struct HashFunctor {};
    union VU { struct { void* _1; void* _2; } VS; };
    Value(const Value& v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.IsRefCounted())
            v.AddRef();
    }
    static const Value& GetNull();
    static const Value& GetUndefined();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}
namespace GFx { namespace AS3 {
class StringManager;
namespace Instances { namespace fl_display { class InteractiveObject; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14223ee40
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::InteractiveObject, 1, 0, const Value&>(StringManager&) {
    return Value::GetUndefined();
}
}   // namespace f4m_14223ee40

// @f4 0x14223eeb0
namespace f4m_14223eeb0 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display { 
class InteractiveObject
{
};
}}

// src: PC_PDB_2019 0x14223eeb0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::InteractiveObject, 5, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223eeb0

// @f4 0x14223ef90
namespace f4m_14223ef90 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Classes { namespace fl_display { class LoaderInfo; } }

namespace Impl {

// src: PC_PDB_2019 0x14223ef90
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Classes::fl_display::LoaderInfo, 0, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace f4m_14223ef90

// @f4 0x14223eff0
namespace f4m_14223eff0 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display { 
class LoaderInfo
{
};
}}

// src: PC_PDB_2019 0x14223eff0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::LoaderInfo, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223eff0
