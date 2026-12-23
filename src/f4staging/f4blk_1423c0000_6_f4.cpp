// src/f4staging/f4blk_1423c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423c6060
namespace f4m_1423c6060 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_geom {
class Matrix3D;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// Matrix3D's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo DAT_142f0a700;

// A Matrix3D argument: the value coerced to a Matrix3D.  src: modding community (Buffout 4 PDB)
__forceinline void Unbox(VM& vm, Value& value, Instances::fl_geom::Matrix3D*& out)
{
    Value coerced;
    Impl::FUN_1420852c0(vm, DAT_142f0a700, coerced, value);
    out = static_cast<Instances::fl_geom::Matrix3D*>(coerced.GetObject());
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    __forceinline UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<SPtr<Instances::fl_geom::Matrix3D>, Instances::fl_geom::Matrix3D*, Instances::fl_geom::Matrix3D*>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_geom::Matrix3D*, Instances::fl_geom::Matrix3D*>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423c6060

// @f4 0x1423c6210
namespace f4m_1423c6210 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_geom {
class Point;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// Point's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo DAT_142f09120;

// A Point argument: the value coerced to a Point.  src: modding community (Buffout 4 PDB)
__forceinline void Unbox(VM& vm, Value& value, Instances::fl_geom::Point*& out)
{
    Value coerced;
    Impl::FUN_1420852c0(vm, DAT_142f09120, coerced, value);
    out = static_cast<Instances::fl_geom::Point*>(coerced.GetObject());
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    __forceinline UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Point*, Instances::fl_geom::Point*>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_geom::Point*, Instances::fl_geom::Point*>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423c6210

// @f4 0x1423c6330
namespace f4m_1423c6330 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();
    // Scaleform::GFx::AS3::Value::Convert2Number  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_1420872e0(double& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_geom {
class Vector3D;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// Vector3D's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo DAT_142f08db8;

// A Vector3D argument: the value coerced to a Vector3D.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, Instances::fl_geom::Vector3D*& out)
{
    Value coerced;
    Impl::FUN_1420852c0(vm, DAT_142f08db8, coerced, value);
    out = static_cast<Instances::fl_geom::Vector3D*>(coerced.GetObject());
}

// A double argument: Value::Convert2Number.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, double& out)
{
    value.FUN_1420872e0(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(false) {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    __forceinline UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<bool, Instances::fl_geom::Vector3D*, double>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_geom::Vector3D*, double>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423c6330

// @f4 0x1423c64e0
namespace f4m_1423c64e0 {
namespace Scaleform
{
	namespace GFx
	{
		class ASStringManager;

		class ASStringNode
		{
		public:
			const char* pData;          // 00
			ASStringManager* pManager;  // 08
			ASStringNode* pNextAlloc;   // 10
			unsigned int RefCount;      // 18
			unsigned int HashFlags;     // 1C
			unsigned int Size;          // 20

			void AddRef() { ++RefCount; }
			void Release()
			{
				if (--RefCount == 0)
					ReleaseNode();
			}
			void ReleaseNode();
		};

		class ASStringManager
		{
		public:
			char pad00[0x68];
			ASStringNode NullStringNode;    // 68
		};

		class ASString
		{
		public:
			ASStringNode* pNode;

			ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
			ASStringManager* GetManager() const { return pNode->pManager; }
			void SetNull()
			{
				ASStringNode* pNew = &GetManager()->NullStringNode;
				pNew->AddRef();
				pNode->Release();
				pNode = pNew;
			}
		};

		namespace AS3
		{
			struct TypeInfo;
			class VM;

			namespace Instances
			{
				namespace fl_vec
				{
					class Vector_object;
				}
			}

			class CheckResult
			{
			public:
				bool Result;
			};

			class Value
			{
			public:
				enum KindType
				{
					kUndefined = 0,
					kObject = 10,
					kThunk = 9,
					kNumber = 12,
				};

				unsigned int Flags;     // 00
				void* pWeakProxy;       // 08
				void* pObj;             // 10
				void* pObj2;            // 18

				Value() : Flags(0), pWeakProxy(0) {}
				~Value()
				{
					if (IsRefCounted())
						Release();
				}

				KindType GetKind() const { return (KindType)(Flags & 0x1f); }
				bool IsRefCounted() const { return GetKind() > kThunk; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
				void Release()
				{
					if (IsWeakRef())
						ReleaseWeakRef();
					else
						ReleaseInternal();
				}
			private:
				void ReleaseWeakRef();
				void ReleaseInternal();
			public:

				bool IsNullOrUndefined() const
				{
					unsigned int k = (unsigned int)GetKind();
					return (k - 12 <= 3 || k == 10) && pObj == 0;
				}

				CheckResult Convert2String(ASString& result) const;
			};

			class VM
			{
			public:
				char pad00[0xa8];
				bool HandleException;   // A8

				bool IsException() const { return HandleException; }
			};

			namespace Impl
			{
				void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
			}

			namespace fl_vec
			{
			}

			template <class T1>
			struct DefArgs1
			{
				T1 d1;
			};

			template <class T1, class T2>
			struct DefArgs2 : DefArgs1<T1>
			{
				ASString d2;
			};
		}
	}
}

extern const Scaleform::GFx::AS3::TypeInfo DAT_142ee5240;

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			__forceinline void ReadArg(VM& vm, const Value& arg, Instances::fl_vec::Vector_object*& out)
			{
				Value v;
				Impl::CoerceInternal(vm, DAT_142ee5240, v, arg);
				out = (Instances::fl_vec::Vector_object*)v.pObj;
			}

			__forceinline void ReadArg(VM& vm, const Value& arg, ASString& out)
			{
				if (arg.IsNullOrUndefined())
					out.SetNull();
				else
					arg.Convert2String(out);
			}

			template <class R>
			struct UnboxArgV0
			{
				VM& vm;
				Value& Result;
				R r;

				__forceinline UnboxArgV0(VM& avm, Value& result) : vm(avm), Result(result), r(false) {}
			};

			template <class R, class T1>
			struct UnboxArgV1 : UnboxArgV0<R>
			{
				T1 _1;

				__forceinline UnboxArgV1(VM& avm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
					: UnboxArgV0<R>(avm, result), _1(da.d1)
				{
					if (argc > 0)
						ReadArg(avm, argv[0], _1);
				}
			};

			template <class R, class T1, class T2>
			struct UnboxArgV2 : UnboxArgV1<R, T1>
			{
				ASString _2;

				UnboxArgV2(VM& avm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
			};
		}
	}
}

// src: PC_PDB_2019 0x1423c64e0
template <>
Scaleform::GFx::AS3::UnboxArgV2<bool, Scaleform::GFx::AS3::Instances::fl_vec::Vector_object*, const Scaleform::GFx::ASString&>::UnboxArgV2(
	VM& avm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<Instances::fl_vec::Vector_object*, const ASString&>& da)
	: UnboxArgV1<bool, Instances::fl_vec::Vector_object*>(avm, result, argc, argv, da), _2(da.d2)
{
	if (!avm.IsException() && argc > 1)
		ReadArg(avm, argv[1], _2);
}
}   // namespace f4m_1423c64e0
