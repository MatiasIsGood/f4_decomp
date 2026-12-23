// src/f4staging/f4blk_142190000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142191140
namespace f4m_142191140 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject) pObject->AddRef();
    }
    ~SPtr() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if (raw & 1) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj_142191140 : public RefCountBaseGC<328> {};

union VU_142191140 {
    void* raw;
    uint64_t bits[2];
};

class Value;
}
}
}
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    uint32_t Flags;
    uint64_t Bonus;
    VU_142191140 value;

    static const Value& GetUndefined();

    enum KindType { kVTableIndClosure = 9 };
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) other.AddRefWeakRef();
            else other.AddRefInternal();
        }
    }

    ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) ReleaseWeakRef();
            else FUN_1420c6890(this);
        }
    }

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
};

} } }

extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_142191140* obj);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo_142191140 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142191140 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142191140 {
    void (*fn)(void*, SPtr<Obj_142191140>&, const Value&, const Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_142191140 DAT_14657de70;

static inline void AssignSPtr_142191140(Value* result, SPtr<Obj_142191140> p) {
    FUN_142081560(result, p.pObject);
}

struct UnboxArgV0_142191140 {
    VM_142191140* vm;
    Value* result;
    SPtr<Obj_142191140> arg;

    UnboxArgV0_142191140(VM_142191140& v, Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142191140() {
        Value* r = result;
        if (!vm->ExceptionThrown) AssignSPtr_142191140(r, arg);
    }
};

struct UnboxArgV2_142191140 : public UnboxArgV0_142191140 {
    const Value* v1;
    const Value* v2;

    UnboxArgV2_142191140(VM_142191140& v, Value& r, uint32_t argc, const Value* argv, const Value& d1, const Value& d2)
        : UnboxArgV0_142191140(v, r),
          v1(argc > 0 ? &argv[0] : &d1),
          v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_142191140 {
    Value d1;
    Value d2;
    __forceinline DefPair_142191140(Value a1, Value a2) : d1(a1), d2(a2) {}
};

} } }

// src: PC_PDB_2019 0x142191140
void FUN_142191140(
    const Scaleform::GFx::AS3::ThunkInfo_142191140&,
    Scaleform::GFx::AS3::VM_142191140& vm,
    const Scaleform::GFx::AS3::Value& obj,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    using namespace Scaleform::GFx::AS3;
    void* objp = obj.value.raw;
    DefPair_142191140 defs(Value::GetUndefined(), Value::GetUndefined());
    UnboxArgV2_142191140 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        void* self = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(objp) + DAT_14657de70.adj);
        DAT_14657de70.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_142191140

// @f4 0x142191890
namespace f4m_142191890 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj_142191890 : public RefCountBaseGC<328> {};

struct VU_142191890 {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142191890 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

    ~Value();
};

}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_142191890* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_142191890 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142191890 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142191890 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_142191890>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_142191890 DAT_14657e180;

static inline void AssignSPtr_142191890(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_142191890> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1_142191890() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_142191890() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_142191890(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_142191890 {
    VM_142191890* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_142191890> arg;

    UnboxArgV0_142191890(VM_142191890& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_142191890() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_142191890(r, arg);
        }
    }
};

struct UnboxArgV2_142191890 : public UnboxArgV0_142191890 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_142191890(VM_142191890& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_142191890(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_142191890 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_142191890(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x142191890
void FUN_142191890(
    const void*,
    VM_142191890& vm,
    const ThunkInfo_142191890& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_142191890 defs(PassRef_142191890(GetDef1_142191890()), PassRef_142191890(GetDef2_142191890()));
    UnboxArgV2_142191890 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657e180.adj;
        DAT_14657e180.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_142191890

// @f4 0x142191ca0
namespace f4m_142191ca0 {
// Stand-ins for the Scaleform GFx AS3 types this unit needs; the shared headers do not have them yet.

typedef unsigned __int64 UPInt;

namespace Scaleform
{
	struct ArrayDefaultPolicy;

	template <class T, int ALIGNMENT>
	struct AllocatorLH;

	template <class T, class Allocator, class Policy>
	class ArrayDataBase
	{
	public:
		T* Data;		// 0x00
		UPInt Size;		// 0x08
		UPInt Capacity;	// 0x10

		void ResizeNoConstruct(const void* p, UPInt newSize);
	};

	template <class T, int ALIGNMENT, class Policy>
	class ArrayLH : public ArrayDataBase<T, AllocatorLH<T, ALIGNMENT>, Policy>
	{
	public:
		T& operator[](UPInt index) const
		{
			return this->Data[index];
		}

		// Grows the array by one slot and copy-constructs val in it.
		void PushBack(const T& val)
		{
			this->ResizeNoConstruct(this, this->Size + 1);
			T* p = &this->Data[this->Size - 1];
			if (p)
				new (p) T(val);
		}
	};

	namespace GFx
	{
		namespace AS3
		{
			template <int SIZE>
			class RefCountBaseGC
			{
			public:
				virtual void Destroy()
				{
				}

				void AddRef()
				{
					RefCount = (RefCount + 1) & 0x8FBFFFFF;
				}

				void Release()
				{
					if ((RefCount & 0x3FFFFF) != 0)
					{
						--RefCount;
						ReleaseInternal();
					}
				}

				int unk08;
				int unk0c;
				int unk10;
				int unk14;
				int unk18;
				int unk1c;
				unsigned RefCount;		// 0x20

			private:
				void ReleaseInternal() const;
			};

			// Reference-counted pointer to a GC object.
			template <class T>
			class SPtr
			{
			public:
				SPtr() : pObject(0)
				{
				}

				SPtr(const SPtr& src) : pObject(src.pObject)
				{
					if (pObject)
						pObject->AddRef();
				}

				template <class U>
				SPtr(const SPtr<U>& src) : pObject(src.pObject)
				{
					if (pObject)
						pObject->AddRef();
				}

				~SPtr()
				{
					if (pObject && !(reinterpret_cast<UPInt>(pObject) & 1))
						pObject->Release();
				}

				T* pObject;
			};

			namespace Instances
			{
				namespace fl
				{
					class Object : public RefCountBaseGC<328>
					{
					public:
						int unk28;
						int unk2c;
						int unk30;
						int unk34;
						int unk38;
						int unk3c;
					};

					class XML : public Object
					{
					public:
						int unk40;
						int unk44;
						int unk48;
						int unk4c;
					};

					class ASStringNode;

					class Namespace : public RefCountBaseGC<328>
					{
					};

					class XMLAttr : public XML
					{
					};

					class XMLList : public Object
					{
					public:
						SPtr<Object> TargetObject;						// 0x40
						ASStringNode* TargetProperty;					// 0x48
						SPtr<Namespace> TargetNamespace;				// 0x50
						ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> List;	// 0x58
					};

					class XMLElement : public XML
					{
					public:
						virtual void GetAttributes(XMLList& list);

						SPtr<Namespace> Ns;											// 0x50
						ArrayLH<SPtr<Namespace>, 2, ArrayDefaultPolicy> Namespaces;	// 0x58
						ArrayLH<SPtr<XMLAttr>, 2, ArrayDefaultPolicy> Attrs;		// 0x70
						ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> Children;			// 0x88
					};

					// src: PC_PDB_2019 0x142191ca0
					// Appends a reference to every attribute of this element to list.
					void XMLElement::GetAttributes(XMLList& list)
					{
						UPInt count = Attrs.Size;
						for (UPInt i = 0; i < count; ++i)
							list.List.PushBack(Attrs[i]);
					}
				}
			}
		}
	}
}
}   // namespace f4m_142191ca0
