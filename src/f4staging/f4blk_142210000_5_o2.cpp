// src/f4staging/f4blk_142210000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422152d0
namespace f4m_1422152d0 {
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

namespace Instances { namespace fl_events { 
class NetStatusEvent
{
};
}}

// src: PC_PDB_2019 0x1422152d0
template <>
Value Impl::GetMethodDefArg<Instances::fl_events::NetStatusEvent, 1, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_1422152d0

// @f4 0x142215500
namespace f4m_142215500 {
// src: PC_PDB_2019 0x142215500
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent>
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
namespace fl_events
{

class AsyncErrorEvent : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent>);
}   // namespace f4m_142215500

// @f4 0x142215510
namespace f4m_142215510 {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
};

namespace GFx {
namespace AS3 {

class Object {};

namespace Instances {
namespace fl_events {

class AppLifecycleEvent : public Object {};

}  // namespace fl_events
}  // namespace Instances

class Value {
public:
    void Pick(Object* obj);

    template <class T>
    void Pick(Pickable<T> v);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142215510
template <>
void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent> v) {
    this->Pick(v.pV);
}
}   // namespace f4m_142215510

// @f4 0x142215520
namespace f4m_142215520 {
// src: PC_PDB_2019 0x142215520
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::Event>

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

namespace Instances { namespace fl_events {

class Event : public Object
{
};

} } // namespace Instances::fl_events

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_events::Event>(
    Pickable<GFx::AS3::Instances::fl_events::Event> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_142215520

// @f4 0x142215530
namespace f4m_142215530 {
// src: PC_PDB_2019 0x142215530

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
namespace fl_events
{

class ErrorEvent : public Object
{
};

}  // namespace fl_events
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent>);
}   // namespace f4m_142215530

// @f4 0x142215540
namespace f4m_142215540 {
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
namespace fl_events
{
class FocusEvent : public Object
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

// src: PC_PDB_2019 0x142215540
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_events::FocusEvent>(Pickable<Instances::fl_events::FocusEvent>);

}
}
}
}   // namespace f4m_142215540

// @f4 0x142215550
namespace f4m_142215550 {
// src: PC_PDB_2019 0x142215550
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher>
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
namespace fl_events
{

class EventDispatcher : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher>);
}   // namespace f4m_142215550

// @f4 0x142215560
namespace f4m_142215560 {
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
namespace fl_events
{
class GestureEvent : public Object
{
};
}
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x142215560
template void Value::Pick<Instances::fl_events::GestureEvent>(Pickable<Instances::fl_events::GestureEvent> p);
}
}
}
}   // namespace f4m_142215560

// @f4 0x142215570
namespace f4m_142215570 {
// src: PC_PDB_2019 0x142215570

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object;

// A thin wrapper the generated accessors use to hand one AS3 object over.
template <class T>
class Pickable
{
public:
    T* pObject;
};

class Value
{
public:
    void Pick(Object* pObject);

    template <class T>
    void Pick(Pickable<T> p)
    {
        Pick((Object*)p.pObject);
    }
};

namespace Instances
{
namespace fl_events
{
class GeolocationEvent;
}
} // namespace Instances

template void Value::Pick(Pickable<Instances::fl_events::GeolocationEvent>);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142215570

// @f4 0x142215580
namespace f4m_142215580 {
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
namespace fl_events
{
class IOErrorEvent : public Object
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

// src: PC_PDB_2019 0x142215580
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_events::IOErrorEvent>(Pickable<Instances::fl_events::IOErrorEvent>);

}
}
}
}   // namespace f4m_142215580

// @f4 0x142215590
namespace f4m_142215590 {
// src: PC_PDB_2019 0x142215590

// The Scaleform AS3 value type is not part of the shared headers, so the part of it this
// template instantiation needs is declared here.

namespace Scaleform
{

// A pointer that hands ownership of the object over to the value it is picked into.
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

// The base of every AS3 object.
class Object
{
public:
    virtual void Unk_00();

    unsigned __int64 m_state;     // 0x08
};

// An AS3 value: the type flags, the extra word and the payload.
class Value
{
public:
    // Takes ownership of the object the pickable hands over.
    template <class T>
    void Pick(Pickable<T> v)
    {
        Pick(v.pV);
    }

    void Pick(Object* pObject);

    unsigned long Flags;          // 0x00
    unsigned __int64 Bonus;       // 0x08
    unsigned __int64 value[2];    // 0x10
};

namespace Instances
{
namespace fl_events
{

// The event the Flash player sends when the input method editor state changes.
class IMEEvent : public Object
{
public:
    unsigned __int64 m_data;      // 0x10
};

}  // namespace fl_events
}  // namespace Instances

template void Value::Pick<Instances::fl_events::IMEEvent>(Pickable<Instances::fl_events::IMEEvent> v);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142215590

// @f4 0x1422155a0
namespace f4m_1422155a0 {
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
namespace fl_events
{
class MouseEvent : public Object
{
};
}
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x1422155a0
template void Value::Pick<Instances::fl_events::MouseEvent>(Pickable<Instances::fl_events::MouseEvent> p);
}
}
}
}   // namespace f4m_1422155a0

// @f4 0x1422155b0
namespace f4m_1422155b0 {
// src: PC_PDB_2019 0x1422155b0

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
namespace fl_events
{

class KeyboardEvent : public Object
{
};

}  // namespace fl_events
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent>);
}   // namespace f4m_1422155b0

// @f4 0x1422155c0
namespace f4m_1422155c0 {
// src: PC_PDB_2019 0x1422155c0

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
namespace fl_events
{
class PressAndTapGestureEvent;
}
} // namespace Instances

template void Value::Pick(Scaleform::Pickable<Instances::fl_events::PressAndTapGestureEvent>);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422155c0

// @f4 0x1422155d0
namespace f4m_1422155d0 {
// src: PC_PDB_2019 0x1422155d0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent>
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
namespace fl_events
{

class NetStatusEvent : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent>);
}   // namespace f4m_1422155d0

// @f4 0x1422155e0
namespace f4m_1422155e0 {
// src: PC_PDB_2019 0x1422155e0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent>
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
namespace fl_events
{

class StageOrientationEvent : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent>);
}   // namespace f4m_1422155e0

// @f4 0x1422155f0
namespace f4m_1422155f0 {
// src: PC_PDB_2019 0x1422155f0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent>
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
namespace fl_events
{

class ProgressEvent : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent>);
}   // namespace f4m_1422155f0

// @f4 0x142215600
namespace f4m_142215600 {
// src: PC_PDB_2019 0x142215600
//
// Scaleform::GFx::AS3::Value::Pick<fl_events::TextEvent>: a pickable instance is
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
				namespace fl_events
				{
					class TextEvent : public Object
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::TextEvent>(
	Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_events::TextEvent> a_value);
}   // namespace f4m_142215600

// @f4 0x142215610
namespace f4m_142215610 {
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
namespace fl_events
{
class StatusEvent : public Object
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

// src: PC_PDB_2019 0x142215610
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_events::StatusEvent>(Pickable<Instances::fl_events::StatusEvent>);

}
}
}
}   // namespace f4m_142215610

// @f4 0x142215620
namespace f4m_142215620 {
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
    namespace fl_events
    {
        class TouchEvent : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x142215620
template void Value::Pick<Instances::fl_events::TouchEvent>(Pickable<Instances::fl_events::TouchEvent> p);
}
}
}
}   // namespace f4m_142215620

// @f4 0x142215630
namespace f4m_142215630 {
// src: PC_PDB_2019 0x142215630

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
namespace fl_events
{

class TimerEvent : public Object
{
};

}  // namespace fl_events
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent>);
}   // namespace f4m_142215630

// @f4 0x142215640
namespace f4m_142215640 {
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
    namespace fl_events
    {
        class TransformGestureEvent : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x142215640
template void Value::Pick<Instances::fl_events::TransformGestureEvent>(Pickable<Instances::fl_events::TransformGestureEvent> p);
}
}
}
}   // namespace f4m_142215640

// @f4 0x142215650
namespace f4m_142215650 {
// src: PC_PDB_2019 0x142215650
namespace Scaleform { namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* object);
};

struct Pickable
{
    Object* m_object;
};

}}}

void FUN_142215650(Scaleform::GFx::AS3::Value* self, Scaleform::GFx::AS3::Pickable v)
{
    self->Pick(v.m_object);
}
}   // namespace f4m_142215650

// @f4 0x142215660
namespace f4m_142215660 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo DAT_142ecedd8;

class Value;
void FUN_1420c6890(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:

    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_events { class Event; } }

// src: PC_PDB_2019 0x142215660
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_events::Event*>(VM& vm, unsigned int n, Instances::fl_events::Event*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, DAT_142ecedd8, v, argv[n]);
        result = static_cast<Instances::fl_events::Event*>(v.pObject);
    }
}

}}}
}   // namespace f4m_142215660

// @f4 0x142215740
namespace f4m_142215740 {
extern "C" {
void __fastcall FUN_14221dc90(void* self, void* pmemAddr);
void __fastcall FUN_1421aca00(void* node);
}

namespace Scaleform {

struct ASStringNode_142215740 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct ASString_142215740 {
    ASStringNode_142215740* pNode;
    ASString_142215740(const ASString_142215740& o) : pNode(o.pNode) { pNode->RefCount++; }
    void operator=(const ASString_142215740& o) {
        ASStringNode_142215740* n = o.pNode;
        n->RefCount++;
        ASStringNode_142215740* old = pNode;
        if (--old->RefCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = n;
    }
};

struct HashNode_142215740 {
    ASString_142215740 First;
    void* Second;
    HashNode_142215740(const HashNode_142215740& o) : First(o.First), Second(o.Second) {}
    void operator=(const HashNode_142215740& o) {
        First = o.First;
        Second = o.Second;
    }
};

struct Entry_142215740 {
    intptr_t NextInChain;
    HashNode_142215740 Value;
    Entry_142215740(const Entry_142215740& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const HashNode_142215740& key) { Value = key; }
};

struct TableType_142215740 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_142215740 Entries[1];
};

struct HashSetBase_142215740 {
    TableType_142215740* pTable;
    Entry_142215740& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode_142215740& key, size_t hashValue);
};

// Inserts an ASString-keyed node into the coalesced hash set.
// src: PC_PDB_2019 0x142215740
void HashSetBase_142215740::add(void* pmemAddr, const HashNode_142215740& key, size_t hashValue) {
    FUN_14221dc90(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_142215740* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First.pNode = key.First.pNode;
        pe->Value.First.pNode->RefCount++;
        pe->Value.Second = key.Second;
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_142215740* pblank = &E(blankIndex);
        size_t naturalIndex = pe->Value.First.pNode->HashFlags & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_142215740(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_142215740* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_142215740(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_142215740

// @f4 0x1422158b0
namespace f4m_1422158b0 {
extern "C" {
void __fastcall FUN_1422288d0(void* self, void* pmemAddr, size_t newSize);
void __fastcall FUN_1421aca00(void* node);
}

namespace Scaleform {

struct ASStringNode_1422158b0 {
    uint8_t pad00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct ASString_1422158b0 {
    ASStringNode_1422158b0* pNode;
    ASString_1422158b0(const ASString_1422158b0& o) : pNode(o.pNode) { pNode->RefCount++; }
    void operator=(const ASString_1422158b0& o) {
        ASStringNode_1422158b0* n = o.pNode;
        n->RefCount++;
        ASStringNode_1422158b0* old = pNode;
        if (--old->RefCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = n;
    }
};

struct NodeRef_1422158b0 {
    const ASString_1422158b0* pFirst;
    void* const* pSecond;
};

struct HashNode_1422158b0 {
    ASString_1422158b0 First;
    void* Second;
    HashNode_1422158b0(const HashNode_1422158b0& o) : First(o.First), Second(o.Second) {}
    void operator=(const NodeRef_1422158b0& o) {
        First = *o.pFirst;
        Second = *o.pSecond;
    }
};

struct Entry_1422158b0 {
    intptr_t NextInChain;
    HashNode_1422158b0 Value;
    Entry_1422158b0(const Entry_1422158b0& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const NodeRef_1422158b0& key) { Value = key; }
};

struct TableType_1422158b0 {
    size_t EntryCount;
    size_t SizeMask;
    Entry_1422158b0 Entries[1];
};

struct HashSetBase_1422158b0 {
    TableType_1422158b0* pTable;
    Entry_1422158b0& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef_1422158b0& key, size_t hashValue);
};

// Inserts an ASString-keyed NodeRef into the coalesced hash set, expanding when over 80% full.
// src: PC_PDB_2019 0x1422158b0
void HashSetBase_1422158b0::add(void* pmemAddr, const NodeRef_1422158b0& key, size_t hashValue) {
    if (pTable == 0) {
        FUN_1422288d0(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        FUN_1422288d0(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry_1422158b0* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First.pNode = key.pFirst->pNode;
        pe->Value.First.pNode->RefCount++;
        pe->Value.Second = *key.pSecond;
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry_1422158b0* pblank = &E(blankIndex);
        size_t naturalIndex = pe->Value.First.pNode->HashFlags & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry_1422158b0(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry_1422158b0* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry_1422158b0(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace f4m_1422158b0

// @f4 0x142215a90
namespace f4m_142215a90 {
namespace Scaleform
{
namespace GFx
{

// The string object an ASString handle refers to. Its cached hash sits at +0x1c.
class ASStringObj
{
    char pad00[0x1c];

public:
    unsigned int m_hash;
};

class ASString
{
public:
    const ASStringObj* m_pObj;

    size_t GetHash() const { return m_pObj->m_hash; }

    bool operator==(const ASString& other) const { return m_pObj == other.m_pObj; }
};

struct ASStringHashFunctor
{
    size_t operator()(const ASString& key) const { return key.GetHash(); }
};

} // namespace GFx

template <class T, int N>
struct AllocatorLH
{
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashNode<GFx::ASString, void*, GFx::ASStringHashFunctor> AStringNode;
typedef HashsetNodeEntry<AStringNode, AStringNode::NodeHashF> AStringEntry;
typedef HashSetBase<AStringNode, AStringNode::NodeHashF, AStringNode::NodeAltHashF,
                    AllocatorLH<GFx::ASString, 324>, AStringEntry> AStringHashSet;

// src: PC_PDB_2019 0x142215a90
template <>
template <>
intptr_t AStringHashSet::findIndexCore<GFx::ASString>(const GFx::ASString& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const AStringEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != AStringEntry::Empty &&
        (GFx::ASStringHashFunctor()(entry->Value.First) & table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if ((GFx::ASStringHashFunctor()(entry->Value.First) & table->SizeMask) == hashValue &&
                entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == AStringEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return AStringEntry::EndOfChain;
}
} // namespace Scaleform
}   // namespace f4m_142215a90
