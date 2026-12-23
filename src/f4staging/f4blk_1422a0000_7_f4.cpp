// src/f4staging/f4blk_1422a0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422a7000
namespace f4m_1422a7000 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x1422a7000)

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint64_t f0;
    uint8_t* pManager;
    uint64_t f10;
    uint32_t RefCount;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;
    uint32_t FlagsHi;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
};
}
}
}

struct StringManager_1422a7000 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_1422a7000 {
    uint64_t f0[65];
    StringManager_1422a7000* StringMgr;
};
struct VM_1422a7000 {
    uint64_t f0[2];
    VMInner_1422a7000* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_1422a7000 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_1422a7000 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_1422a7000 DAT_1465811a0;

struct UnboxArg_1422a7000 {
    VM_1422a7000* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_1422a7000(VM_1422a7000& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
        : vm(&v), result(&r), arg(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1f;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(arg.pNode->pManager + 0x68);
                arg.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(arg);
            }
        }
    }
};

struct ASStringEmpty_1422a7000 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_1422a7000(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_1422a7000() { pNode->Release(); }
};

void FUN_1422a7000(
    const void*,
    VM_1422a7000& vm,
    const ThunkInfo_1422a7000& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_1422a7000 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_1422a7000 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465811a0.adj;
        DAT_1465811a0.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_1422a7000

// @f4 0x1422a7100
namespace f4m_1422a7100 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class IME : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::IME::*DAT_1465811b0)(ASString& result);

// src: PC_PDB_2019 0x1422a7100
template <>
void ThunkFunc0<Classes::fl_system::IME, 1, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Classes::fl_system::IME* obj = static_cast<Classes::fl_system::IME*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_1465811b0)(args.r);
}
}   // namespace f4m_1422a7100

// @f4 0x1422a7170
namespace f4m_1422a7170 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo DAT_142ee2a50;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};

namespace fl_system
{
class SecurityPanel;
}
}

extern "C" void FUN_142166e80(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ee4e90[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_system
{
class SecurityPanel : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        FUN_142166e80(this, vm, info);
    }
};
}

namespace fl_system
{
class SecurityPanel;
}
}

namespace Classes
{
namespace fl_system
{
class SecurityPanel
{
private:
    SecurityPanel(ClassTraits::Traits& traits);
    char data[0x88];

    friend class Scaleform::GFx::AS3::ClassTraits::fl_system::SecurityPanel;
};
}
}

namespace ClassTraits
{
namespace fl_system
{
class SecurityPanel : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    SecurityPanel(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee4e90;
    }

    char TraitState[0xc8];
};
}
}

namespace ClassTraits
{
namespace fl_system
{
// src: PC_PDB_2019 0x1422a7170
Pickable<Traits> SecurityPanel::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(SecurityPanel), 0)) SecurityPanel(vm, DAT_142ee2a50));
    InstanceTraits::fl_system::SecurityPanel* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_system::SecurityPanel), 0))
            InstanceTraits::fl_system::SecurityPanel;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ee2a50) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_system::SecurityPanel), 0)) Classes::fl_system::SecurityPanel(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422a7170

// @f4 0x1422a7410
namespace f4m_1422a7410 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_146580ff0)(bool& result);

// src: PC_PDB_2019 0x1422a7410
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 0, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_146580ff0)(args.r);
}
}   // namespace f4m_1422a7410

// @f4 0x1422a74a0
namespace f4m_1422a74a0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_146581000)(bool& result);

// src: PC_PDB_2019 0x1422a74a0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 1, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_146581000)(args.r);
}
}   // namespace f4m_1422a74a0

// @f4 0x1422a7510
namespace f4m_1422a7510 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x1422a7510)

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint64_t f0;
    uint8_t* pManager;
    uint64_t f10;
    uint32_t RefCount;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;
    uint32_t FlagsHi;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
};
}
}
}

struct StringManager_1422a7510 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_1422a7510 {
    uint64_t f0[65];
    StringManager_1422a7510* StringMgr;
};
struct VM_1422a7510 {
    uint64_t f0[2];
    VMInner_1422a7510* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_1422a7510 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_1422a7510 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_1422a7510 DAT_1465811f0;

struct UnboxArg_1422a7510 {
    VM_1422a7510* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_1422a7510(VM_1422a7510& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
        : vm(&v), result(&r), arg(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1f;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(arg.pNode->pManager + 0x68);
                arg.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(arg);
            }
        }
    }
};

struct ASStringEmpty_1422a7510 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_1422a7510(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_1422a7510() { pNode->Release(); }
};

void FUN_1422a7510(
    const void*,
    VM_1422a7510& vm,
    const ThunkInfo_1422a7510& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_1422a7510 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_1422a7510 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465811f0.adj;
        DAT_1465811f0.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_1422a7510

// @f4 0x1422a7700
namespace f4m_1422a7700 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_146581010)(bool& result);

// src: PC_PDB_2019 0x1422a7700
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 2, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_146581010)(args.r);
}
}   // namespace f4m_1422a7700

// @f4 0x1422a7770
namespace f4m_1422a7770 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_146581020)(bool& result);

// src: PC_PDB_2019 0x1422a7770
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_146581020)(args.r);
}
}   // namespace f4m_1422a7770

// @f4 0x1422a78d0
namespace f4m_1422a78d0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_146581030)(bool& result);

// src: PC_PDB_2019 0x1422a78d0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 4, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_146581030)(args.r);
}
}   // namespace f4m_1422a78d0

// @f4 0x1422a7940
namespace f4m_1422a7940 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo DAT_142ee3350;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};

namespace fl_system
{
class IMEConversionMode;
}
}

extern "C" void FUN_142166e80(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ee47c0[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_system
{
class IMEConversionMode : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        FUN_142166e80(this, vm, info);
    }
};
}

namespace fl_system
{
class IMEConversionMode;
}
}

namespace Classes
{
namespace fl_system
{
class IMEConversionMode
{
private:
    IMEConversionMode(ClassTraits::Traits& traits);
    char data[0x90];

    friend class Scaleform::GFx::AS3::ClassTraits::fl_system::IMEConversionMode;
};
}
}

namespace ClassTraits
{
namespace fl_system
{
class IMEConversionMode : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    IMEConversionMode(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee47c0;
    }

    char TraitState[0xc8];
};
}
}

namespace ClassTraits
{
namespace fl_system
{
// src: PC_PDB_2019 0x1422a7940
Pickable<Traits> IMEConversionMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(IMEConversionMode), 0)) IMEConversionMode(vm, DAT_142ee3350));
    InstanceTraits::fl_system::IMEConversionMode* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_system::IMEConversionMode), 0))
            InstanceTraits::fl_system::IMEConversionMode;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ee3350) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_system::IMEConversionMode), 0)) Classes::fl_system::IMEConversionMode(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422a7940

// @f4 0x1422a7a20
namespace f4m_1422a7a20 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_146581040)(bool& result);

// src: PC_PDB_2019 0x1422a7a20
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 5, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_146581040)(args.r);
}
}   // namespace f4m_1422a7a20

// @f4 0x1422a7a90
namespace f4m_1422a7a90 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_146581050)(bool& result);

// src: PC_PDB_2019 0x1422a7a90
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 6, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_146581050)(args.r);
}
}   // namespace f4m_1422a7a90

// @f4 0x1422a7b00
namespace f4m_1422a7b00 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_146581060)(bool& result);

// src: PC_PDB_2019 0x1422a7b00
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 7, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_146581060)(args.r);
}
}   // namespace f4m_1422a7b00

// @f4 0x1422a7b70
namespace f4m_1422a7b70 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_146581070)(bool& result);

// src: PC_PDB_2019 0x1422a7b70
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 8, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_146581070)(args.r);
}
}   // namespace f4m_1422a7b70

// @f4 0x1422a7be0
namespace f4m_1422a7be0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_146581080)(bool& result);

// src: PC_PDB_2019 0x1422a7be0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 9, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_146581080)(args.r);
}
}   // namespace f4m_1422a7be0

// @f4 0x1422a7c50
namespace f4m_1422a7c50 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_146581090)(bool& result);

// src: PC_PDB_2019 0x1422a7c50
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 10, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_146581090)(args.r);
}
}   // namespace f4m_1422a7c50

// @f4 0x1422a7cc0
namespace f4m_1422a7cc0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_1465810a0)(bool& result);

// src: PC_PDB_2019 0x1422a7cc0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 11, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_1465810a0)(args.r);
}
}   // namespace f4m_1422a7cc0

// @f4 0x1422a7d30
namespace f4m_1422a7d30 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_1465810b0)(bool& result);

// src: PC_PDB_2019 0x1422a7d30
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 12, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_1465810b0)(args.r);
}
}   // namespace f4m_1422a7d30

// @f4 0x1422a7dc0
namespace f4m_1422a7dc0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_1465810c0)(bool& result);

// src: PC_PDB_2019 0x1422a7dc0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 13, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_system::Capabilities*>(_this.GetObject())->*DAT_1465810c0)(args.r);
}
}   // namespace f4m_1422a7dc0

// @f4 0x1422a7e30
namespace f4m_1422a7e30 {
struct VU_1422a7e30 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422a7e30(uint32_t u) : VUInt(u) {}
};

struct Value_1422a7e30 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422a7e30 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422a7e30(u);
    }
};

struct VM_1422a7e30 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422a7e30 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422a7e30 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422a7e30 DAT_146581220;

struct UnboxResult_1422a7e30 {
    VM_1422a7e30* vm;
    Value_1422a7e30* result;
    uint32_t val;
    UnboxResult_1422a7e30(VM_1422a7e30& v, Value_1422a7e30& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422a7e30() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422a7e30
void FUN_1422a7e30(
    const void*,
    VM_1422a7e30& vm,
    const ThunkInfo_1422a7e30& ti,
    Value_1422a7e30& result
) {
    UnboxResult_1422a7e30 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146581220.adj;
    DAT_146581220.fn(self, ur.val);
}
}   // namespace f4m_1422a7e30

// @f4 0x1422a7ea0
namespace f4m_1422a7ea0 {
namespace Scaleform { namespace GFx { namespace AS3 {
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
struct ThunkInfo;
class Value {
public:
    enum { kKindMask = 0x1f, kBoolean = 1, kUInt = 3 };
    union V {
        V() {}
        V(bool v) { VB = v; }
        V(uint32_t v) { VU = v; }
        bool VB;
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    void SetBool(bool v) {
        Flags = (Flags & ~kKindMask) | kBoolean;
        value = V(v);
    }
    void* GetObject() const { return value.VS.p1; }
    void SetUInt32(uint32_t v) {
        Flags = (Flags & ~kKindMask) | kUInt;
        value = V(v);
    }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
namespace Classes { namespace fl_system {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Capabilities : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r() {}
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetBool(r);
    }
    VM& vm;
    Value& result;
    T r;
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Classes::fl_system::Capabilities::*DAT_1465810d0)(bool& result);   // Method

// src: PC_PDB_2019 0x1422a7ea0
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 14, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    Classes::fl_system::Capabilities* self = static_cast<Classes::fl_system::Capabilities*>(obj.GetObject());
    UnboxArgV0<bool> args(vm, result);
    (self->*DAT_1465810d0)(args.r);
}
}   // namespace f4m_1422a7ea0

// @f4 0x1422a7f80
namespace f4m_1422a7f80 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Classes { namespace fl_system { 
class Capabilities : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::Capabilities::*DAT_1465810e0)(ASString& result);

// src: PC_PDB_2019 0x1422a7f80
template <>
void ThunkFunc0<Classes::fl_system::Capabilities, 15, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Classes::fl_system::Capabilities* obj = static_cast<Classes::fl_system::Capabilities*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_1465810e0)(args.r);
}
}   // namespace f4m_1422a7f80
