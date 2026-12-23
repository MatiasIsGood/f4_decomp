// src/f4staging/f4blk_142400000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14240e040
namespace f4m_14240e040 {
// The outcome of a conversion, returned through memory.
struct CheckResult {
    CheckResult(bool succeeded);

    bool succeeded;
};

// A 32-byte script value.
struct Value {
    bool FUN_142086f10() const;
    CheckResult FUN_142088350(uint32_t& result) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct VM {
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
    uint64_t unkA0;
    bool hasPendingError;
};

// The values the two optional arguments take when they are left out.
struct ArgumentDefaults {
    bool flag;
    uint32_t number;
};

struct CallState {
    CallState* FUN_14240e040(VM* vm, void* owner, uint32_t argCount, const Value* args,
                             const ArgumentDefaults* defaults);

    VM* vm;
    void* owner;
    void* unk10;
    bool flag;
    uint32_t unk1C;
    uint32_t number;
};

// Sets the state up from a script call: the first argument, when given, is read as a flag and the second as an
// unsigned number, unless the VM already has an error pending; missing arguments take the defaults.
CallState* CallState::FUN_14240e040(VM* vm, void* owner, uint32_t argCount, const Value* args,
                                    const ArgumentDefaults* defaults)
{
    this->vm = vm;
    this->owner = owner;
    unk10 = 0;
    flag = defaults->flag;
    if (argCount != 0) {
        flag = args[0].FUN_142086f10();
    }
    number = defaults->number;
    if (!vm->hasPendingError && argCount > 1) {
        args[1].FUN_142088350(number);
    }
    return this;
}
}   // namespace f4m_14240e040

// @f4 0x14240e0d0
namespace f4m_14240e0d0 {
extern const unsigned char DAT_142ed8740[];

struct DisplayObjectContainer;
struct StringManager;

// src: PDB 1.10.155
struct As3Vm
{
    char pad_00[0xa8];
    bool HandleException;  // 0xa8
};

// src: PDB 1.10.155
struct StringNode
{
    char pad_00[8];
    StringManager* pManager;  // 0x8
    char pad_10[8];
    int RefCount;  // 0x18
};

// src: PDB 1.10.155
struct StringManager
{
    char pad_00[0x68];
    StringNode NullStringNode;  // 0x68
};

// src: PDB 1.10.155
struct As3String
{
    StringNode* pNode;  // 0x0
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Value
struct Value
{
    int Flags;         // 0x0
    int pad_04;
    void* pWeakProxy;  // 0x8
    union
    {
        struct
        {
            void* VStr;  // 0x10
            void* VObj;
        } VS;
        double VNumber;
    } value;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::DefArgs2
struct DefArgsGfx
{
    As3String _0;                // 0x0
    DisplayObjectContainer* _1;  // 0x18
};

struct UnboxArgInteractiveObject
{
    As3Vm* Vm;                   // 0x0
    Value* Result;               // 0x8
    void* r;                     // 0x10
    As3String a0;                // 0x18
    DisplayObjectContainer* a1;  // 0x20
};

extern "C" void FUN_1420852c0(void* vm, const unsigned char* typeInfo, Value* result, const Value* from);
extern "C" void FUN_142087920(const Value* from, bool* ok, As3String* dst);
extern "C" void FUN_1420c6890(Value* value);
extern "C" void FUN_1420c6b30(Value* value);
extern "C" void FUN_1421aca00(StringNode* node);

// Scaleform::GFx::AS3::UnboxArgV2<SPtr<InteractiveObject>, ASString const&, DisplayObjectContainer*>::UnboxArgV2  // src: PDB 1.10.155
UnboxArgInteractiveObject* FUN_14240e0d0(UnboxArgInteractiveObject* self, As3Vm* vm, Value* result,
                                        unsigned int argc, const Value* argv, const DefArgsGfx* da)
{
    const Value* arg = argv;

    self->Vm = vm;
    self->Result = result;
    self->r = nullptr;

    const DefArgsGfx* args = da;
    StringNode* node = args->_0.pNode;
    self->a0.pNode = node;
    ++node->RefCount;

    if (argc != 0)
    {
        int type = arg->Flags & 0x1f;
        if (((unsigned int)(type - 12) <= 3 || type == 10) && arg->value.VS.VStr == nullptr)
        {
            StringNode* nullNode = &self->a0.pNode->pManager->NullStringNode;
            ++nullNode->RefCount;
            StringNode* old = self->a0.pNode;
            if (--old->RefCount == 0)
                FUN_1421aca00(old);
            self->a0.pNode = nullNode;
        }
        else
        {
            int ok;
            FUN_142087920(arg, (bool*)&ok, &self->a0);
        }
    }

    self->a1 = args->_1;

    if (!vm->HandleException && argc > 1)
    {
        Value to;
        to.Flags = 0;
        to.pWeakProxy = nullptr;
        FUN_1420852c0(vm, DAT_142ed8740, &to, arg + 1);
        self->a1 = (DisplayObjectContainer*)to.value.VS.VStr;
        int flags = to.Flags;
        if ((flags & 0x1f) > 9)
        {
            if (((unsigned char)((unsigned int)flags >> 9)) & 1)
                FUN_1420c6b30(&to);
            else
                FUN_1420c6890(&to);
        }
    }

    return self;
}
}   // namespace f4m_14240e0d0

// @f4 0x14240e210
namespace f4m_14240e210 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" char DAT_142ed5d90;
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_142087920(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_display
{
class InteractiveObject
{
};
}
}

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::InteractiveObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142ed5d90, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::InteractiveObject*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        FUN_142087920(&arValue, &check, &arOut);
    }
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading()
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    A0 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<SPtr<Instances::fl_display::InteractiveObject>, const ASString&,
                          Instances::fl_display::InteractiveObject*>;
}
}
}

// src: PC_PDB_2019 0x14240e210
}   // namespace f4m_14240e210

// @f4 0x14240e350
namespace f4m_14240e350 {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142088350(unsigned long& result) const;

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

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.FUN_142088350(out);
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
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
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
template UnboxArgV2<bool, unsigned long, unsigned long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<unsigned long, unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_14240e350

// @f4 0x14240e3e0
namespace f4m_14240e3e0 {
// A reference-counted object (count at +0x18).
struct CountedObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint32_t m_refCount;
};

void FUN_1421aca00(CountedObject* a_object);

// The object whose embedded counted part at +0x68 can replace the reference.
struct OwnerObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	CountedObject m_counted;
};

// A counted object whose owner is at +8.
struct OwnedCounted
{
	uint64_t m_unk00;
	OwnerObject* m_owner;
	uint64_t m_unk10;
	uint32_t m_refCount;
};

// The context the object is built in.
struct BuildContext
{
	uint64_t m_unk00;
	CountedObject* m_counted;
};

// A context of the kind that carries a second counted object at +0x10, the one this build takes.
struct OuterBuildContext : BuildContext
{
	CountedObject* m_outerCounted;
};

struct BuildSource;

// The typed descriptor inside the source.
struct SourceType
{
	uint32_t m_flags;
	uint32_t m_unk04;
	uint64_t m_unk08;
	uint64_t m_link;

	void FUN_142087920(BuildContext** a_context, CountedObject** a_target);
};

// What the object is built from.
struct BuildSource
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	SourceType m_type;
};

// The settings of the build.
struct BuildSettings
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	uint64_t m_unk68;
	uint64_t m_unk70;
	uint64_t m_unk78;
	uint64_t m_unk80;
	uint64_t m_unk88;
	uint64_t m_unk90;
	uint64_t m_unk98;
	uint64_t m_unka0;
	bool m_locked;
};

// The object being built.
struct BuiltObject_14240e3e0
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	CountedObject* m_counted;

	void FUN_14240d9b0(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
	BuiltObject_14240e3e0* FUN_14240e3e0(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
};

BuiltObject_14240e3e0* BuiltObject_14240e3e0::FUN_14240e3e0(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context)
{
	BuildContext* context = a_context;
	FUN_14240d9b0(a_settings, a_extra, a_level, a_source, context);
	m_counted = static_cast<OuterBuildContext*>(context)->m_outerCounted;
	++m_counted->m_refCount;
	if (!a_settings->m_locked && a_level > 2)
	{
		SourceType& type = a_source->m_type;
		uint32_t kind = type.m_flags & 0x1f;
		if ((kind - 12 <= 3 || kind == 10) && type.m_link == 0)
		{
			CountedObject* replacement = &((OwnedCounted*)m_counted)->m_owner->m_counted;
			++replacement->m_refCount;
			CountedObject* previous = m_counted;
			if (--previous->m_refCount == 0)
				FUN_1421aca00(previous);
			m_counted = replacement;
		}
		else
		{
			type.FUN_142087920(&a_context, &m_counted);
		}
	}
	return this;
}
}   // namespace f4m_14240e3e0

// @f4 0x14240e4a0
namespace f4m_14240e4a0 {
// src: reasoned name
struct Result_14240e4a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: reasoned name
struct Context_14240e4a0 {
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
    uint8_t flag;   // 0xa8
};

// src: reasoned name
struct Source_14240e4a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: reasoned name
struct Frame_14240e4a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: reasoned name
struct Variant_14240e4a0 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_14240e4a0* FUN_14240dc60(Result_14240e4a0* self, Context_14240e4a0* context, void* arg3, uint32_t count, Frame_14240e4a0* frame, Source_14240e4a0* source);
void FUN_1420852c0(Context_14240e4a0* context, const void* name, Variant_14240e4a0* out, uint64_t* slot);
void FUN_1420c6b30(Variant_14240e4a0* variant);
void FUN_1420c6890(Variant_14240e4a0* variant);
extern char DAT_142ed9c30;

inline void Variant_14240e4a0::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30(this);
        else
            FUN_1420c6890(this);
    }
}

Result_14240e4a0* FUN_14240e4a0(Result_14240e4a0* self, Context_14240e4a0* context, void* arg3, uint32_t count, Frame_14240e4a0* frame, Source_14240e4a0* source)
{
    FUN_14240dc60(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant_14240e4a0 variant;
        variant.bits = 0;
        variant.value = 0;
        FUN_1420852c0(context, &DAT_142ed9c30, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_14240e4a0

// @f4 0x14240e570
namespace f4m_14240e570 {
// A reference-counted object (count at +0x18).
struct CountedObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint32_t m_refCount;
};

void FUN_1421aca00(CountedObject* a_object);

// The object whose embedded counted part at +0x68 can replace the reference.
struct OwnerObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	CountedObject m_counted;
};

// A counted object whose owner is at +8.
struct OwnedCounted
{
	uint64_t m_unk00;
	OwnerObject* m_owner;
	uint64_t m_unk10;
	uint32_t m_refCount;
};

// The context the object is built in.
struct BuildContext
{
	uint64_t m_unk00;
	CountedObject* m_counted;
};

struct BuildSource;

// The typed descriptor inside the source.
struct SourceType
{
	uint32_t m_flags;
	uint32_t m_unk04;
	uint64_t m_unk08;
	uint64_t m_link;

	void FUN_142087920(BuildContext** a_context, CountedObject** a_target);
};

// What the object is built from.
struct BuildSource
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	SourceType m_type;
};

// The settings of the build.
struct BuildSettings
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	uint64_t m_unk68;
	uint64_t m_unk70;
	uint64_t m_unk78;
	uint64_t m_unk80;
	uint64_t m_unk88;
	uint64_t m_unk90;
	uint64_t m_unk98;
	uint64_t m_unka0;
	bool m_locked;
};

// The object being built.
struct BuiltObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	CountedObject* m_counted;

	void FUN_14240df30(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
	BuiltObject* FUN_14240e570(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
};

BuiltObject* BuiltObject::FUN_14240e570(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context)
{
	BuildContext* context = a_context;
	FUN_14240df30(a_settings, a_extra, a_level, a_source, context);
	m_counted = context->m_counted;
	++m_counted->m_refCount;
	if (!a_settings->m_locked && a_level > 2)
	{
		SourceType& type = a_source->m_type;
		uint32_t kind = type.m_flags & 0x1f;
		if ((kind - 12 <= 3 || kind == 10) && type.m_link == 0)
		{
			CountedObject* replacement = &((OwnedCounted*)m_counted)->m_owner->m_counted;
			++replacement->m_refCount;
			CountedObject* previous = m_counted;
			if (--previous->m_refCount == 0)
				FUN_1421aca00(previous);
			m_counted = replacement;
		}
		else
		{
			type.FUN_142087920(&a_context, &m_counted);
		}
	}
	return this;
}
}   // namespace f4m_14240e570

// @f4 0x14240e630
namespace f4m_14240e630 {
struct A_14240e630 { char pad[0xa8]; uint8_t flag; };
struct B_14240e630 { char pad[0x10]; uint8_t value; };
struct C_14240e630 { char pad[0x40]; char sub[8]; };

struct Obj_14240e630
{
    char pad00[0x28];
    uint8_t result;             // 0x28
};

void FUN_14240dfb0(Obj_14240e630* self, A_14240e630* a, void* b, uint32_t c, C_14240e630* d, B_14240e630* e);
uint8_t FUN_142086f10(void* sub);

Obj_14240e630* FUN_14240e630(Obj_14240e630* self, A_14240e630* a, void* b, uint32_t c, C_14240e630* d, B_14240e630* e)
{
    FUN_14240dfb0(self, a, b, c, d, e);
    self->result = e->value;
    if (!a->flag && c > 2)
        self->result = FUN_142086f10(d->sub);
    return self;
}
}   // namespace f4m_14240e630

// @f4 0x14240e6b0
namespace f4m_14240e6b0 {
extern "C" void FUN_14240e0d0(void* self, void* a2, void* a3, uint32_t a4, void* a5, void* a6);
extern "C" uint8_t FUN_142086f10(void* self);

struct Obj_14240e6b0 {
    uint8_t unk00[0x28];
    uint8_t unk28;
};

struct Arg6_14240e6b0 {
    uint8_t unk00[0x10];
    uint8_t unk10;
};

struct Arg2_14240e6b0 {
    uint8_t unk00[0xa8];
    uint8_t unkA8;
};

extern "C" Obj_14240e6b0* FUN_14240e6b0(Obj_14240e6b0* self, Arg2_14240e6b0* a2, void* a3, uint32_t a4, uint8_t* a5, Arg6_14240e6b0* a6)
{
    FUN_14240e0d0(self, a2, a3, a4, a5, a6);
    self->unk28 = a6->unk10;
    if (a2->unkA8 == 0 && a4 > 2) {
        self->unk28 = FUN_142086f10(a5 + 0x40);
    }
    return self;
}
}   // namespace f4m_14240e6b0

// @f4 0x14240e730
namespace f4m_14240e730 {
// Base setup shared by the object's constructor.  src: reasoned name
void FUN_14240e210(void* self, void* arg2, void* arg3, uint32_t mode, void* arg5, void* arg6);

// Recomputes the byte at +0x40.  src: reasoned name
uint8_t FUN_142086f10(void* object);

// Object configured here.  src: reasoned name
struct Configured {
    char pad000[0x28];
    uint8_t state28;    // +0x28
};

// Copies the source flags into the object and optionally re-evaluates them.  src: reasoned name
Configured* FUN_14240e730(Configured* self, void* arg2, void* arg3, uint32_t mode,
                          void* arg5, void* arg6)
{
    FUN_14240e210(self, arg2, arg3, mode, arg5, arg6);

    self->state28 = *(uint8_t*)((char*)arg6 + 0x10);
    if (*(uint8_t*)((char*)arg2 + 0xa8) == 0 && mode > 2)
        self->state28 = FUN_142086f10((char*)arg5 + 0x40);
    return self;
}
}   // namespace f4m_14240e730

// @f4 0x14240e7b0
namespace f4m_14240e7b0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char DAT_142ed5d90;
extern "C" bool FUN_142086f10(const void* apValue);
extern "C" void FUN_1420852c0(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        bool bValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_display
{
class InteractiveObject
{
};
class DisplayObjectContainer
{
};
}
}

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    typename StoredArg<W>::Type _3;         // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = FUN_142086f10(&arValue);
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::InteractiveObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    FUN_1420852c0(&arVM, &DAT_142ed5d90, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::InteractiveObject*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&temp);
        else
            FUN_1420c6890(&temp);
    }
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading()
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    typename StoredArg<T1>::Type a0;        // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    typename StoredArg<T2>::Type a1;        // +0x20
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    typedef typename StoredArg<T3>::Type A2;

    __forceinline UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv,
                             const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    A2 a2;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    typedef typename StoredArg<T4>::Type A3;

    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    A3 a3;                                  // +0x30
};

template class UnboxArgV4<SPtr<Instances::fl_display::InteractiveObject>, const ASString&,
                          Instances::fl_display::DisplayObjectContainer*, bool,
                          Instances::fl_display::InteractiveObject*>;
}
}
}

// src: PC_PDB_2019 0x14240e7b0
}   // namespace f4m_14240e7b0

// @f4 0x14240e8a0
namespace f4m_14240e8a0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" void* FUN_142088350(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" bool FUN_142086f10(const void* apValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        bool bValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_display
{
class InteractiveObject
{
};
class DisplayObjectContainer
{
};
}
}

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    typename StoredArg<W>::Type _3;         // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = FUN_142086f10(&arValue);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    FUN_142088350(&arValue, &check, &arOut);
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading()
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    typename StoredArg<T1>::Type a0;        // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    typename StoredArg<T2>::Type a1;        // +0x20
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    typedef typename StoredArg<T3>::Type A2;

    __forceinline UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv,
                             const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    A2 a2;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    typedef typename StoredArg<T4>::Type A3;

    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(argv[3], a3);
    }

    A3 a3;                                  // +0x30
};

template class UnboxArgV4<SPtr<Instances::fl_display::InteractiveObject>, const ASString&,
                          Instances::fl_display::InteractiveObject*, bool, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x14240e8a0
}   // namespace f4m_14240e8a0

// @f4 0x14240e950
namespace f4m_14240e950 {
struct Result_14240e950 {
    uint8_t unk00[0x38];
    uint8_t flag;                 
};

struct Arg2_14240e950 {
    uint8_t unk00[0xa8];
    uint8_t blocked;              
};

struct Arg6_14240e950 {
    uint8_t unk00[0x20];
    uint8_t flag;                 
};

struct Arg5_14240e950 {
    uint8_t unk00[0x80];
    uint8_t inner;                
};

void FUN_14240e7b0(Result_14240e950* result, Arg2_14240e950* arg2, void* arg3, uint32_t arg4, Arg5_14240e950* arg5, Arg6_14240e950* arg6);
uint8_t FUN_142086f10(void* inner);

Result_14240e950* FUN_14240e950(Result_14240e950* result, Arg2_14240e950* arg2, void* arg3, uint32_t arg4, Arg5_14240e950* arg5, Arg6_14240e950* arg6)
{
    FUN_14240e7b0(result, arg2, arg3, arg4, arg5, arg6);
    result->flag = arg6->flag;
    if (arg2->blocked == 0 && arg4 > 4)
        result->flag = FUN_142086f10(&arg5->inner);
    return result;
}
}   // namespace f4m_14240e950

// @f4 0x14240e9d0
namespace f4m_14240e9d0 {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class CheckResult
{
public:
    bool Result;
};

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    CheckResult Convert2UInt32(unsigned long& v) const;
};

template <class T> class SPtr { public: T* pObject; };

namespace Instances {
namespace fl_display { class InteractiveObject; class DisplayObjectContainer; }
}

template <class T0, class T1, class T2, class T3, class T4> struct DefArgs5
{
    T0 _0;
    T1 _1;
    T2 _2;
    T3 _3;
    T4 _4;
};

template <class T0, class T1, class T2, class T3, class T4, class T5> struct DefArgs6 : public DefArgs5<T0, T1, T2, T3, T4>
{
    T5 _5;
};

template <class T0, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da);
    char pad[0x40];
};

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<T0, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da);
    T6 a5;
};

// src: PC_PDB_2019 0x14240e9d0
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
UnboxArgV6<T0, T1, T2, T3, T4, T5, T6>::UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
    : UnboxArgV5<T0, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
{
    if (!vm.HandleException && argc > 5)
        argv[5].Convert2UInt32(a5);
}

template class UnboxArgV6<SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long>;

}}}
}   // namespace f4m_14240e9d0

// @f4 0x14240ea60
namespace f4m_14240ea60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f174b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240ea60();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240ea60()
{
    FUN_142166e80(this);
    vftable = DAT_142f174b0;
    return this;
}
}   // namespace f4m_14240ea60

// @f4 0x14240ea90
namespace f4m_14240ea90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17510[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240ea90();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240ea90()
{
    FUN_14205f840(this);
    vftable = DAT_142f17510;
    return this;
}
}   // namespace f4m_14240ea90

// @f4 0x14240eac0
namespace f4m_14240eac0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17110[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240eac0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240eac0()
{
    FUN_142166e80(this);
    vftable = DAT_142f17110;
    return this;
}
}   // namespace f4m_14240eac0

// @f4 0x14240eaf0
namespace f4m_14240eaf0 {
extern "C" void FUN_14205f840(void* self);
extern "C" void* DAT_142f17170;

struct Cls_14240eaf0 {
    void* vtable;
    uint8_t unk08[0x48];
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
};

extern "C" Cls_14240eaf0* FUN_14240eaf0(Cls_14240eaf0* self)
{
    FUN_14205f840(self);
    self->vtable = &DAT_142f17170;
    self->unk50 = 0;
    self->unk54 = 1;
    self->unk58 = 2;
    self->unk5c = 3;
    return self;
}
}   // namespace f4m_14240eaf0

// @f4 0x14240eb30
namespace f4m_14240eb30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f181d0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240eb30();
};
// Base class constructor.
void FUN_142216ef0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240eb30()
{
    FUN_142216ef0(this);
    vftable = DAT_142f181d0;
    return this;
}
}   // namespace f4m_14240eb30

// @f4 0x14240eb60
namespace f4m_14240eb60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f18150[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240eb60();
};
// Base class constructor.
void FUN_142216f70(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240eb60()
{
    FUN_142216f70(this);
    vftable = DAT_142f18150;
    return this;
}
}   // namespace f4m_14240eb60

// @f4 0x14240eb90
namespace f4m_14240eb90 {
struct Object
{
	void** pVtable;
	char pad08[0x68];
	unsigned int uiValue;
};
extern void* DAT_142f18090[];
void FUN_142216fa0(Object* apThis);

Object* FUN_14240eb90(Object* apThis)
{
	FUN_142216fa0(apThis);
	apThis->pVtable = DAT_142f18090;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_14240eb90

// @f4 0x14240ebc0
namespace f4m_14240ebc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f16f90[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240ebc0();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240ebc0()
{
    FUN_142166e80(this);
    vftable = DAT_142f16f90;
    return this;
}
}   // namespace f4m_14240ebc0

// @f4 0x14240ebf0
namespace f4m_14240ebf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f16ff0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240ebf0();
};
// Base class constructor.
void FUN_14205f840(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240ebf0()
{
    FUN_14205f840(this);
    vftable = DAT_142f16ff0;
    return this;
}
}   // namespace f4m_14240ebf0

// @f4 0x14240ec20
namespace f4m_14240ec20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f17cf0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14240ec20();
};
// Base class constructor.
void FUN_142166e80(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14240ec20()
{
    FUN_142166e80(this);
    vftable = DAT_142f17cf0;
    return this;
}
}   // namespace f4m_14240ec20

// @f4 0x14240ec50
namespace f4m_14240ec50 {
struct ScriptValue;
void FUN_1420c6b30(ScriptValue*);
void FUN_1420c6890(ScriptValue*);
union ValuePayload {
    unsigned integer;
    double number;
    void* closure[2];
    ValuePayload() {}
    explicit ValuePayload(unsigned value) : integer(value) {}
};
struct ScriptValue {
    unsigned flags;
    void* weakReference;
    ValuePayload data;
    void Initialize() { flags = 0; weakReference = 0; }
    void SetUnsigned(unsigned value) {
        unsigned state = flags;
        if (static_cast<int>(state & 31) > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) FUN_1420c6b30(this);
            else FUN_1420c6890(this);
        }
        flags = (flags & ~31u) | 3;
        data = ValuePayload(value);
    }
};
struct KeyConstants {
    void** dispatch;
    ScriptValue& Key(unsigned index) {
        return *reinterpret_cast<ScriptValue*>(reinterpret_cast<char*>(this) + 0x50 + index * sizeof(ScriptValue));
    }
};
extern void* DAT_142f17d50[];
void FUN_14205f840(KeyConstants*, void*);
KeyConstants* FUN_14240ec50(KeyConstants* object, void* traits)
{
    FUN_14205f840(object, traits);
    object->dispatch = DAT_142f17d50;
    object->Key(0).Initialize();
    object->Key(1).Initialize();
    object->Key(2).Initialize();
    object->Key(3).Initialize();
    object->Key(4).Initialize();
    object->Key(5).Initialize();
    object->Key(6).Initialize();
    object->Key(7).Initialize();
    object->Key(8).Initialize();
    object->Key(9).Initialize();
    object->Key(10).Initialize();
    object->Key(11).Initialize();
    object->Key(12).Initialize();
    object->Key(13).Initialize();
    object->Key(14).Initialize();
    object->Key(15).Initialize();
    object->Key(16).Initialize();
    object->Key(17).Initialize();
    object->Key(18).Initialize();
    object->Key(19).Initialize();
    object->Key(20).Initialize();
    object->Key(21).Initialize();
    object->Key(22).Initialize();
    object->Key(23).Initialize();
    object->Key(24).Initialize();
    object->Key(25).Initialize();
    object->Key(26).Initialize();
    object->Key(27).Initialize();
    object->Key(28).Initialize();
    object->Key(0).SetUnsigned(0);
    object->Key(1).SetUnsigned(0xff00);
    object->Key(3).SetUnsigned(0xff02);
    object->Key(4).SetUnsigned(0xff03);
    object->Key(5).SetUnsigned(0xff04);
    object->Key(6).SetUnsigned(0xff05);
    object->Key(7).SetUnsigned(0xff06);
    object->Key(8).SetUnsigned(0xff07);
    object->Key(9).SetUnsigned(0xff08);
    object->Key(10).SetUnsigned(0xff09);
    object->Key(11).SetUnsigned(0xff0a);
    object->Key(12).SetUnsigned(0xff0b);
    object->Key(13).SetUnsigned(0xff0c);
    object->Key(14).SetUnsigned(0xff0d);
    object->Key(15).SetUnsigned(0xff0e);
    object->Key(16).SetUnsigned(0xff0f);
    object->Key(17).SetUnsigned(0xff10);
    object->Key(18).SetUnsigned(0xff11);
    object->Key(19).SetUnsigned(0xff12);
    object->Key(20).SetUnsigned(0xff13);
    object->Key(21).SetUnsigned(0xff14);
    object->Key(22).SetUnsigned(0xff15);
    object->Key(23).SetUnsigned(0xff16);
    object->Key(24).SetUnsigned(0xff17);
    object->Key(25).SetUnsigned(0xff18);
    object->Key(26).SetUnsigned(0xff19);
    object->Key(27).SetUnsigned(0xff1a);
    object->Key(28).SetUnsigned(0xff1b);
    return object;
}
}   // namespace f4m_14240ec50
