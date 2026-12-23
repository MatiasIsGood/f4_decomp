// src/f4staging/f4blk_142240000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422490f0
namespace f4m_1422490f0 {
// src: PC_PDB_2019 0x1422490f0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<
//     Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> >::~UnboxArgV0()

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class VM;

void FUN_142081560(Value* result, void* p);

namespace Instances { namespace fl_media {

// Stand-in for the AS3 SoundTransform instance. Only the GC reference count at
// offset 0x20 is touched here.
class SoundTransform
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    mutable unsigned RefCount;   // 0x20: low 22 bits are the strong count

    void AddRef() const
    {
        RefCount = (RefCount + 1) & 0x8FBFFFFFu;
    }
};

} }

// ReleaseInternal of the GC reference counter.
void FUN_1420c6790(const Instances::fl_media::SoundTransform* p);

// Smart pointer to an AS3 heap object. A tagged pointer (bit 0 set) carries no
// strong reference and is only untagged when it goes away.
template<class T>
class SPtr
{
public:
    T* pObject;

    SPtr() : pObject(0) {}
    SPtr(const SPtr& src) : pObject(src.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }

    T* GetPtr() const { return pObject; }

    void Release()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((uintptr_t)p - 1);
            else if (p->RefCount & 0x3FFFFFu)
            {
                --p->RefCount;
                FUN_1420c6790(p);
            }
        }
    }
};

class Value
{
public:
    void AssignUnsafe(void* p) { FUN_142081560(this, p); }
};

class VM
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    bool  ShuttingDown;     // 0xA8: set once the VM is torn down
};

// Holds one unboxed argument and writes it back into the result value when it
// goes out of scope, keeping the argument alive across the assignment.
template<class T>
class UnboxArgV0
{
public:
    VM&    Vm;      // 0x00
    Value& Result;  // 0x08
    T      r;       // 0x10

    ~UnboxArgV0();
};

template<class T>
UnboxArgV0<T>::~UnboxArgV0()
{
    if (!Vm.ShuttingDown)
    {
        Value* result = &Result;
        T arg(r);
        result->AssignUnsafe(arg.GetPtr());
    }
}

template class UnboxArgV0<SPtr<Instances::fl_media::SoundTransform> >;

} }
}
}   // namespace f4m_1422490f0

// @f4 0x142249750
namespace f4m_142249750 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void FUN_142081560(Object* v);   // Value::AssignUnsafe
    __forceinline void Assign(SPtr<Object> v);
};
__forceinline void Value::Assign(SPtr<Object> v) { FUN_142081560(v.GetPtr()); }
class VM {
public:
    bool IsException() const { return HandleException; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    bool HandleException;   // a8
};
namespace Instances { namespace fl_geom { class Rectangle : public Object {}; } namespace fl_utils { class ByteArray : public Object {}; } }

template <class T>
class UnboxArgV0 {
public:
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
        {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
template <class T, class A0>
class UnboxArgV1 : public UnboxArgV0<T> {
public:
    ~UnboxArgV1();
    A0 a0;   // 18
};
}}}

using namespace Scaleform::GFx::AS3;
typedef UnboxArgV1<SPtr<Instances::fl_utils::ByteArray>, Instances::fl_geom::Rectangle*> UnboxRect;

// src: PC_PDB_2019 0x142249750
template <>
UnboxRect::~UnboxArgV1() {
}
}   // namespace f4m_142249750

// @f4 0x1422497f0
namespace f4m_1422497f0 {
// src: PC_PDB_2019 0x1422497f0
// Scaleform AS3 UnboxArgV1<SPtr<DisplayObject>, const ASString&>'s destructor: drops the unboxed string argument,
// then (unless the VM is handling an exception) boxes the returned display object into the result value, and
// finally drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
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

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    void FUN_142081560(Object* apObject);   // stores the object into the value
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.FUN_142081560(value.pObject);
}

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    ~UnboxArgV1();

    typename UnboxClean<A0>::type a0;
};

template <>
UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, const ASString&>::~UnboxArgV1()
{
}
}
}
}
}   // namespace f4m_1422497f0

// @f4 0x1422499e0
namespace f4m_1422499e0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
				void Release()
				{
					if ((RefCount & 0x3FFFFF) != 0) {
						--RefCount;
						ReleaseInternal();
					}
				}
				uint8_t unk00[0x20];
				uint32_t RefCount;  // 20

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl { class Object : public RefCountBaseGC<328> {}; }
				namespace fl_display { class LoaderInfo : public fl::Object {}; }
			}

			template <class T>
			class SPtr
			{
			public:
				SPtr(const SPtr& other) : pObject(other.pObject)
				{
					if (pObject)
						pObject->AddRef();
				}
				~SPtr()
				{
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
				T* GetPtr() const { return pObject; }
				T* pObject;
			};

			class Value
			{
			public:
				void FUN_142081560(Instances::fl::Object* obj);  // AssignUnsafe
			};

			class VM
			{
			public:
				bool IsException() const { return HandleException; }
				uint8_t unk00[0xA8];
				bool HandleException;  // A8
			};

			template <class R, class A1>
			class UnboxArgV1
			{
			public:
				~UnboxArgV1();

				VM& vm;          // 00
				Value& result;   // 08
				R r;             // 10
				A1 _1;           // 18
			};

			// src: PC_PDB_2019 0x1422499e0
			template <>
			UnboxArgV1<SPtr<Instances::fl_display::LoaderInfo>, const Value&>::~UnboxArgV1()
			{
				if (!vm.IsException()) {
					Value& res = result;
					SPtr<Instances::fl_display::LoaderInfo> tmp(r);
					res.FUN_142081560(tmp.GetPtr());
				}
			}
		}
	}
}
}   // namespace f4m_1422499e0

// @f4 0x142249c60
namespace f4m_142249c60 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    template <class U> SPtr(const SPtr<U>& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Value {
public:
    void FUN_142081560(Object* v);   // Value::AssignUnsafe
    __forceinline void Assign(SPtr<Object> v);
};
__forceinline void Value::Assign(SPtr<Object> v) { FUN_142081560(v.GetPtr()); }
class VM {
public:
    bool IsException() const { return HandleException; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    bool HandleException;   // a8
};
namespace Instances { namespace fl_geom { class Rectangle : public Object {}; } }

template <class T>
class UnboxArgV0 {
public:
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
        {
            Value& rResult = result;
            rResult.Assign(r);
        }
    }
    VM& vm;          // 00
    Value& result;   // 08
    T r;             // 10
};
template <class T, class A0>
class UnboxArgV1 : public UnboxArgV0<T> {
public:
    ~UnboxArgV1();
    A0 a0;   // 18
};
}}}

using namespace Scaleform::GFx::AS3;
typedef UnboxArgV1<SPtr<Instances::fl_geom::Rectangle>, unsigned long> UnboxRect;

// src: PC_PDB_2019 0x142249c60
template <>
UnboxRect::~UnboxArgV1() {
}
}   // namespace f4m_142249c60
