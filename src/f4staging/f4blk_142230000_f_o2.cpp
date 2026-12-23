// src/f4staging/f4blk_142230000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14223f050
namespace f4m_14223f050 {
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
namespace Instances { namespace fl_display { class LoaderInfo; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14223f050
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::LoaderInfo, 17, 0, const Value&>(StringManager&) {
    return Value::GetUndefined();
}
}   // namespace f4m_14223f050

// @f4 0x14223f0d0
namespace f4m_14223f0d0 {
namespace Scaleform { namespace GFx { namespace AS3
{
    typedef uint32_t UInt32;

    class StringManager;

    namespace Instances { namespace fl_display
    {
        class MovieClip;
    } }

    class Value
    {
    public:
        enum KindType
        {
            kUndefined,
            kBoolean,
            kInt,
            kUInt,
            kNumber,
            kThunk,
            kVTableInd,
            kVTableIndClosure,
            kInstanceTraits,
            kClassTraits,
            kString
        };

        enum { kKindMask = 0x1F, kWeakRef = 9 };

        Value(const Value& other)
            : Flags(other.Flags)
            , Bonus(other.Bonus)
            , value(other.value)
        {
            if (other.IsRefCounted())
                other.AddRef();
        }

        static const Value& GetNull();

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > kClassTraits; }
        bool IsWeakRef() const { return ((Flags >> kWeakRef) & 1) != 0; }

    private:
        void AddRef() const
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }

        void AddRefWeakRef() const;
        void AddRefInternal() const;

        struct ValueUnion
        {
            void* VS1;
            void* VS2;
        };

        UInt32     Flags;
        void*      Bonus;
        ValueUnion value;
    };

    namespace Impl
    {
        // src: PC_PDB_2019 0x14223f0d0
        template <typename T, int N, int M, typename R>
        Value GetMethodDefArg(StringManager&)
        {
            return Value::GetNull();
        }

        template Value GetMethodDefArg<Instances::fl_display::MovieClip, 13, 1, const Value&>(StringManager&);
    }
} } }
}   // namespace f4m_14223f0d0

// @f4 0x14223f130
namespace f4m_14223f130 {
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
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f130
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 13, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223f130

// @f4 0x14223f190
namespace f4m_14223f190 {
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
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f190
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace f4m_14223f190

// @f4 0x14223f1f0
namespace f4m_14223f1f0 {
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
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f1f0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223f1f0

// @f4 0x14223f4b0
namespace f4m_14223f4b0 {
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
class Stage
{
};
}}

// src: PC_PDB_2019 0x14223f4b0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::Stage, 40, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223f4b0

// @f4 0x14223f5d0
namespace f4m_14223f5d0 {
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

namespace Instances { namespace fl_display { class Stage; } }

namespace Impl {

// src: PC_PDB_2019 0x14223f5d0
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl_display::Stage, 47, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace f4m_14223f5d0

// @f4 0x14223f800
namespace f4m_14223f800 {
// src: reasoned 0x14223f800
struct Descr_x { char pad[40]; };
struct DescrArray_x { Descr_x* data; };
typedef bool (*Less_x)(const Descr_x&, const void*);
unsigned __int64 FUN_14223f800(DescrArray_x* arr, unsigned __int64 start, unsigned __int64 end, const void* val, Less_x less) {
    __int64 len = end - start;
    while (len > 0) {
        __int64 half = len >> 1;
        unsigned __int64 mid = start + half;
        if (less(arr->data[mid], val)) {
            start = mid + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return start;
}
}   // namespace f4m_14223f800

// @f4 0x14223f8a0
namespace f4m_14223f8a0 {
// src: PC_PDB_2019 0x14223f8a0 (Scaleform::Alg::LowerBoundSliced<const Descr*, Descr, bool (*)(const Descr&, const Descr&)>,
// Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp): binary search for the first frame script not less than val.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    namespace GFx
    {
        namespace AS3
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, 32 bytes)
            class Value
            {
            public:
                unsigned int Flags;     // 00
                unsigned int Bonus;     // 04
                void* VS1;              // 08
                void* VS2;              // 10
                void* VS3;              // 18
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class MovieClip
                    {
                    public:
                        class FrameScript
                        {
                        public:
                            // src: PC_PDB_2019 (MovieClip::FrameScript::Descr)
                            struct Descr
                            {
                                Value Method;          // 00
                                unsigned int Frame;    // 20
                            };
                        };
                    };
                }
            }
        }
    }

    namespace Alg
    {
        // src: Scaleform SDK (Alg::LowerBoundSliced)
        template <class Array, class Value, class Less>
        UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
        {
            SPInt first = (SPInt)start;
            SPInt len = (SPInt)(end - start);
            SPInt half;
            SPInt middle;
            while (len > 0) {
                half = len >> 1;
                middle = first + half;
                if (less(arr[middle], val)) {
                    first = middle + 1;
                    len = len - half - 1;
                } else {
                    len = half;
                }
            }
            return (UPInt)first;
        }
    }
}

typedef Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr FrameScriptDescr;

template Scaleform::UPInt Scaleform::Alg::LowerBoundSliced<const FrameScriptDescr*, FrameScriptDescr,
    bool (*)(const FrameScriptDescr&, const FrameScriptDescr&)>(const FrameScriptDescr* const& arr, Scaleform::UPInt start,
    Scaleform::UPInt end, const FrameScriptDescr& val, bool (*less)(const FrameScriptDescr&, const FrameScriptDescr&));
}   // namespace f4m_14223f8a0

// @f4 0x14223f940
namespace f4m_14223f940 {
// src: PC_PDB_2019 0x14223f940
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class BitmapData : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::BitmapData>(
    Pickable<GFx::AS3::Instances::fl_display::BitmapData> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14223f940

// @f4 0x14223f950
namespace f4m_14223f950 {
// src: PC_PDB_2019 0x14223f950
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Bitmap>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class Bitmap : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::Bitmap>(
    Pickable<GFx::AS3::Instances::fl_display::Bitmap> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14223f950

// @f4 0x14223f960
namespace f4m_14223f960 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14223f960
void FUN_14223f960(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace f4m_14223f960

// @f4 0x14223f970
namespace f4m_14223f970 {
namespace Scaleform
{

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_display
{
class DisplayObject : public Object
{
};
}
}

class Value
{
public:
    void Pick(Object* v);

    template <class T>
    void Pick(Pickable<T> v);
};

// src: PC_PDB_2019 0x14223f970
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_display::DisplayObject>(Pickable<Instances::fl_display::DisplayObject>);

}
}
}
}   // namespace f4m_14223f970

// @f4 0x14223f980
namespace f4m_14223f980 {
// src: PC_PDB_2019 0x14223f980
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Graphics>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class Graphics : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::Graphics>(
    Pickable<GFx::AS3::Instances::fl_display::Graphics> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14223f980

// @f4 0x14223f990
namespace f4m_14223f990 {
namespace Scaleform
{

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_display
{
class FrameLabel : public Object
{
};
}
}

class Value
{
public:
    void Pick(Object* v);

    template <class T>
    void Pick(Pickable<T> v);
};

// src: PC_PDB_2019 0x14223f990
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_display::FrameLabel>(Pickable<Instances::fl_display::FrameLabel>);

}
}
}
}   // namespace f4m_14223f990

// @f4 0x14223f9a0
namespace f4m_14223f9a0 {
// src: PC_PDB_2019 0x14223f9a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class InteractiveObject : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::InteractiveObject>(
    Pickable<GFx::AS3::Instances::fl_display::InteractiveObject> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14223f9a0

// @f4 0x14223f9b0
namespace f4m_14223f9b0 {
// src: PC_PDB_2019 0x14223f9b0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>
// Forwards a pickable AS3 instance to the generic Pick.

namespace Scaleform
{

// A pointer wrapper the AS3 instance types are passed in.
template <class T>
class Pickable
{
public:
	Pickable(T* a_ptr) : m_ptr(a_ptr) {}

	T* m_ptr;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_display
{

class GraphicsPath : public Object
{
};

}   // namespace fl_display
}   // namespace Instances

class Value
{
public:
	template <class T>
	void Pick(Pickable<T> v)
	{
		Pick(static_cast<Object*>(v.m_ptr));
	}

	void Pick(Object* p);
};

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>);
}   // namespace f4m_14223f9b0

// @f4 0x14223f9c0
namespace f4m_14223f9c0 {
namespace Scaleform
{
    template<class T>
    class Pickable
    {
    public:
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx { namespace AS3
    {
        class Object
        {
        public:
            virtual ~Object();
        };

        namespace Instances { namespace fl_display
        {
            class LoaderInfo : public Object
            {
            };
        } }

        class Value
        {
        public:
            struct Extra
            {
                void* pWeakProxy;
            };

            struct VU
            {
                void* VS1;
                void* VS2;
            };

            void Pick(Object* v);

            // src: PC_PDB_2019 0x14223f9c0
            template<typename T>
            void Pick(Pickable<T> v)
            {
                Pick(v.GetPtr());
            }

            unsigned long Flags;
            Extra         Bonus;
            VU            value;
        };

        template void Value::Pick<Instances::fl_display::LoaderInfo>(Pickable<Instances::fl_display::LoaderInfo> v);
    } }
}
}   // namespace f4m_14223f9c0

// @f4 0x14223f9d0
namespace f4m_14223f9d0 {
// src: PC_PDB_2019 0x14223f9d0

namespace Scaleform
{
    // A pointer to a reference-counted object that is being picked out of a value.
    template <class T>
    class Pickable
    {
    public:
        T* pV;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object
            {
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class Loader : public Object
                    {
                    };
                }
            }

            class Value
            {
            public:
                void Pick(Object* p);

                template <class T>
                void Pick(Pickable<T> v);
            };

            // src: PC_PDB_2019 0x14223f9d0
            template <class T>
            void Value::Pick(Pickable<T> v)
            {
                Pick(v.pV);
            }

            template void Value::Pick<Instances::fl_display::Loader>(Pickable<Instances::fl_display::Loader> v);
        }
    }
}
}   // namespace f4m_14223f9d0

// @f4 0x14223f9e0
namespace f4m_14223f9e0 {
// src: PC_PDB_2019 0x14223f9e0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

// A by-value wrapper that hands a wrapped instance over to a value.
template <typename T>
class Pickable
{
public:
    T* pV;  // 0x00
};

class Value
{
public:
    template <typename T>
    void Pick(Pickable<T> v)
    {
        Pick(v.pV);
    }

    void Pick(Object* pObject);

    unsigned long Flags;  // 0x00
};

namespace Instances
{
namespace fl_display
{

class MovieClip : public Object
{
};

}  // namespace fl_display
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>);
}   // namespace f4m_14223f9e0

// @f4 0x14223f9f0
namespace f4m_14223f9f0 {
namespace Scaleform
{
// Smart pointer the script values take by value.
template <class T>
class Pickable
{
public:
    T* pV;   // 0x00
};

namespace GFx
{
namespace AS3
{
class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> p);
};

namespace Instances
{
    namespace fl_display
    {
        class MorphShape : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x14223f9f0
template void Value::Pick<Instances::fl_display::MorphShape>(Pickable<Instances::fl_display::MorphShape> p);
}
}
}
}   // namespace f4m_14223f9f0

// @f4 0x14223fa00
namespace f4m_14223fa00 {
// src: PC_PDB_2019 0x14223fa00
//
// Scaleform::GFx::AS3::Value::Pick<fl_display::Shape>: a pickable instance is
// forwarded to the Object* overload, which is where the value is stored.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Object
			{
			};

			// A reference to an instance of one known AS3 class.
			template <class T>
			class Pickable
			{
			public:
				T* m_pObject;
			};

			class Value
			{
			public:
				void Pick(Object* a_pObject);

				template <class T>
				void Pick(Pickable<T> a_value);
			};

			namespace Instances
			{
				namespace fl_display
				{
					class Shape : public Object
					{
					};
				}
			}

			template <class T>
			void Value::Pick(Pickable<T> a_value)
			{
				Pick(a_value.m_pObject);
			}
		}
	}
}

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Shape>(
	Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Shape> a_value);
}   // namespace f4m_14223fa00

// @f4 0x14223fa10
namespace f4m_14223fa10 {
// src: PC_PDB_2019 0x14223fa10

namespace Scaleform
{

// A thin wrapper the generated accessors use to hand one AS3 object over.
template <class T>
class Pickable
{
public:
    T* pObject;
};

namespace GFx
{
namespace AS3
{

class Object;

class Value
{
public:
    void Pick(Object* pObject);

    template <class T>
    void Pick(Scaleform::Pickable<T> v)
    {
        Pick((Object*)v.pObject);
    }
};

namespace Instances
{
namespace fl_display
{
class Scene;
}
} // namespace Instances

template void Value::Pick(Scaleform::Pickable<Instances::fl_display::Scene>);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223fa10

// @f4 0x14223fa20
namespace f4m_14223fa20 {
// src: PC_PDB_2019 0x14223fa20

namespace Scaleform
{
    // A pointer to a reference-counted object that is being picked out of a value.
    template <class T>
    class Pickable
    {
    public:
        T* pV;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object
            {
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class Sprite : public Object
                    {
                    };
                }
            }

            class Value
            {
            public:
                void Pick(Object* p);

                template <class T>
                void Pick(Pickable<T> v);
            };

            // src: PC_PDB_2019 0x14223fa20
            template <class T>
            void Value::Pick(Pickable<T> v)
            {
                Pick(v.pV);
            }

            template void Value::Pick<Instances::fl_display::Sprite>(Pickable<Instances::fl_display::Sprite> v);
        }
    }
}
}   // namespace f4m_14223fa20

// @f4 0x14223fa30
namespace f4m_14223fa30 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14223fa30
void FUN_14223fa30(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace f4m_14223fa30

// @f4 0x14223fa40
namespace f4m_14223fa40 {
// src: PC_PDB_2019 0x14223fa40

namespace Scaleform
{

template<class T>
class Pickable
{
public:
    T *pV;   // 0x00
};

namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object *pobject);

    template<class T>
    void Pick(Pickable<T> v);
};

namespace Instances
{
namespace fl_display
{

class Stage : public Object
{
};

}   // namespace fl_display
}   // namespace Instances

template<class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

template void Value::Pick<Instances::fl_display::Stage>(Pickable<Instances::fl_display::Stage>);

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_14223fa40

// @f4 0x14223fa50
namespace f4m_14223fa50 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object {};

// A wrapper that carries one AS3 object pointer.
template <class T>
class Pickable {
public:
    T* pV;   // +0x00
};

class Value {
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances {
namespace fl_display {

class Stage : public Object {};

} // namespace fl_display
} // namespace Instances

template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223fa50
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Stage>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Stage>);
}   // namespace f4m_14223fa50
