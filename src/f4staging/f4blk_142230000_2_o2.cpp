// src/f4staging/f4blk_142230000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142232230
namespace f4m_142232230 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657f9d8;
extern void (*DAT_14657f9d0)(uint64_t, void*, Object*, void*);

void FUN_142232230(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657f9d0(DAT_14657f9d8 + object->unknown010, value, object, value);
}
}   // namespace f4m_142232230

// @f4 0x1422324f0
namespace f4m_1422324f0 {
struct CheckResult_1422324f0 { bool ok; };
struct RefCount_1422324f0 { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value_1422324f0 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_1422324f0 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_1422324f0 { void* a; };
struct BaseB_1422324f0 { void* b; };
struct Obj_1422324f0 : BaseA_1422324f0, BaseB_1422324f0 {};

extern "C" CheckResult_1422324f0* FUN_142087060(const Value_1422324f0* self, CheckResult_1422324f0* outRet, int32_t* outVal);
extern "C" void FUN_142081560(Value_1422324f0* dst, RefCount_1422324f0* obj);
extern "C" void FUN_1420c6790(RefCount_1422324f0* obj);

struct SPtr_1422324f0 {
    RefCount_1422324f0* pObject;
    SPtr_1422324f0() : pObject(nullptr) {}
    void Release() {
        RefCount_1422324f0* p = pObject;
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
};

typedef void (Obj_1422324f0::*Method_1422324f0)(SPtr_1422324f0&, int32_t);
extern "C" Method_1422324f0 DAT_14657ffe0;

struct CallState_1422324f0 {
    VM_1422324f0& vm;
    Value_1422324f0& result;
    SPtr_1422324f0 resVal;
    int32_t a1;
    CallState_1422324f0(VM_1422324f0& v, Value_1422324f0& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x1422324f0
void Func_1422324f0(
    const void* ti,
    VM_1422324f0& vm,
    const Value_1422324f0& selfVal,
    Value_1422324f0& result,
    uint32_t argc,
    const Value_1422324f0* argv)
{
    (void)ti;
    Obj_1422324f0* obj = reinterpret_cast<Obj_1422324f0*>(selfVal.val0);
    CallState_1422324f0 st(vm, result);
    if (argc > 0) {
        CheckResult_1422324f0 cr; FUN_142087060(&argv[0], &cr, &st.a1);
    }
    if (!vm.exception) {
        (obj->*DAT_14657ffe0)(st.resVal, st.a1);
    }
    if (!st.vm.exception) {
        Value_1422324f0* r = &st.result;
        RefCount_1422324f0* p = st.resVal.pObject;
        if (p) {
            p->refCount++;
            p->refCount &= 0x8fbfffffu;
        }
        FUN_142081560(r, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
    st.resVal.Release();
}
}   // namespace f4m_1422324f0

// @f4 0x1422325f0
namespace f4m_1422325f0 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_146580808;
extern void (*DAT_146580800)(uint64_t target, void* context, uint32_t flag);

void FUN_1422325f0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146580800(target + DAT_146580808, context, flag);
}
}   // namespace f4m_1422325f0

// @f4 0x1422326c0
namespace f4m_1422326c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_1422326c0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422326c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422326c0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_1422326c0 DAT_146580940;

struct UnboxArg_1422326c0 {
    VM_1422326c0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_1422326c0(VM_1422326c0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422326c0
void FUN_1422326c0(
    const void*,
    VM_1422326c0& vm,
    const ThunkInfo_1422326c0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_1422326c0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580940.adj;
        DAT_146580940.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_1422326c0

// @f4 0x142232eb0
namespace f4m_142232eb0 {
namespace Scaleform
{
	namespace GFx
	{
		class ASStringManager;

		// Shared, reference-counted string data.
		class ASStringNode
		{
		public:
			const char* pData;			// 00
			ASStringManager* pManager;	// 08
			ASStringNode* pNextAlloc;	// 10
			unsigned RefCount;			// 18
			unsigned HashFlags;			// 1C
			unsigned Size;				// 20

			// Scaleform::GFx::ASStringNode::ReleaseNode
			void FUN_1421aca00() throw();

			void AddRef()
			{
				++RefCount;
			}

			void Release()
			{
				if (--RefCount == 0)
					FUN_1421aca00();
			}
		};

		// Owner of all string nodes; holds the empty and null string nodes.
		class ASStringManager
		{
		public:
			char pad00[0x40];
			ASStringNode EmptyStringNode;	// 40
			ASStringNode NullStringNode;	// 68

			ASStringNode* GetEmptyStringNode()
			{
				return &EmptyStringNode;
			}

			ASStringNode* GetNullStringNode()
			{
				return &NullStringNode;
			}
		};

		class ASString
		{
		public:
			ASStringNode* pNode;

			explicit ASString(ASStringNode* node) : pNode(node)
			{
				pNode->AddRef();
			}

			ASString(const ASString& other) : pNode(other.pNode)
			{
				pNode->AddRef();
			}

			void Release()
			{
				pNode->Release();
			}

			ASStringManager* GetManager() const
			{
				return pNode->pManager;
			}

			void AssignNode(ASStringNode* node)
			{
				node->AddRef();
				pNode->Release();
				pNode = node;
			}
		};

		namespace AS3
		{
			struct ThunkInfo;

			namespace Instances
			{
				namespace fl_display
				{
					class DisplayObject;
					class __multiple_inheritance DisplayObjectContainer;
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr() : pObject(0)
				{
				}
			};

			// Holds the built-in strings of the VM.
			class StringManager
			{
			public:
				char pad000[0x208];
				ASStringManager* pStringManager;	// 208

				ASString CreateEmptyString()
				{
					return ASString(pStringManager->GetEmptyStringNode());
				}
			};

			// Result of a conversion.
			struct CheckResult
			{
				bool Result;
			};

			class Value
			{
			public:
				unsigned long Flags;	// 00
				void* Bonus;			// 08
				void* pObject;			// 10

				enum { kKindMask = 0x1f, kString = 10, kObject = 12, kLastObject = 15 };

				unsigned GetKind() const
				{
					return Flags & kKindMask;
				}

				bool IsNull() const
				{
					unsigned kind = GetKind();
					return (kind - kObject <= kLastObject - kObject || kind == kString) && pObject == 0;
				}

				void* GetObject() const
				{
					return pObject;
				}

				// Scaleform::GFx::AS3::Value::Convert2String
				CheckResult FUN_142087920(ASString& result) const throw();
			};

			class VM
			{
			public:
				char pad000[0x10];
				StringManager& StringManagerRef;	// 10
				char pad018[0xa8 - 0x18];
				bool HandleException;				// A8

				StringManager& GetStringManager()
				{
					return StringManagerRef;
				}

				bool IsException() const
				{
					return HandleException;
				}
			};

			// Default argument values of a one-argument thunk.
			template <class A0>
			struct DefArgs1
			{
				ASString _0;

				DefArgs1(const ASString& a0) : _0(a0)
				{
				}
			};

			// Unboxed result and first argument of a thunk call.
			template <class R, class A0>
			class UnboxArgV1
			{
			public:
				VM& vm;
				Value& result;
				R r;
				ASString _0;

				UnboxArgV1(VM& v, Value& res, unsigned argc, const Value* argv, const DefArgs1<const ASString&>& da)
					: vm(v), result(res), _0(da._0)
				{
					if (argc > 0)
					{
						const Value& arg = argv[0];
						if (arg.IsNull())
							_0.AssignNode(_0.GetManager()->GetNullStringNode());
						else
							arg.FUN_142087920(_0);
					}
				}

				// Destructor: releases the result and the argument.
				void FUN_1422497f0() throw();
			};

			template <class T, int N, class R, class A0>
			struct ThunkFunc1
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) throw();
			};
		}
	}
}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

// The DisplayObjectContainer method the thunk calls.
extern void (DisplayObjectContainer::*DAT_14657fff0)(SPtr<DisplayObject>& result, const ASString& name);

// src: PC_PDB_2019 0x142232eb0
// Calls DisplayObjectContainer method 11 (one string argument, returns a DisplayObject).
template <>
void ThunkFunc1<DisplayObjectContainer, 11, SPtr<DisplayObject>, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) throw()
{
	DisplayObjectContainer* real_obj = static_cast<DisplayObjectContainer*>(obj.GetObject());
	ASString empty(vm.GetStringManager().pStringManager->GetEmptyStringNode());
	DefArgs1<const ASString&> defaults(empty);
	empty.Release();
	UnboxArgV1<SPtr<DisplayObject>, const ASString&> args(vm, result, argc, argv, defaults);
	if (!vm.IsException())
		(real_obj->*DAT_14657fff0)(args.r, args._0);
	args.FUN_1422497f0();
	defaults._0.Release();
}
}   // namespace f4m_142232eb0
