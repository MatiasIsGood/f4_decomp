// src/f4staging/f4blk_1422a0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422ac0a0
namespace f4m_1422ac0a0 {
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

namespace Instances { namespace fl_vec { 
class Vector_object : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_object::*DAT_1465812b0)(bool& result);

// src: PC_PDB_2019 0x1422ac0a0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_object, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_vec::Vector_object*>(_this.GetObject())->*DAT_1465812b0)(args.r);
}
}   // namespace f4m_1422ac0a0

// @f4 0x1422ac110
namespace f4m_1422ac110 {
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

namespace Instances { namespace fl_vec { 
class Vector_object : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_object::*DAT_1465812c0)(ASString& result);

// src: PC_PDB_2019 0x1422ac110
template <>
void ThunkFunc0<Instances::fl_vec::Vector_object, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_object* obj = static_cast<Instances::fl_vec::Vector_object*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_1465812c0)(args.r);
}
}   // namespace f4m_1422ac110

// @f4 0x1422ac300
namespace f4m_1422ac300 {
struct VU_1422ac300 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422ac300(uint32_t u) : VUInt(u) {}
};

struct Value_1422ac300 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422ac300 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422ac300(u);
    }
};

struct VM_1422ac300 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422ac300 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422ac300 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422ac300 DAT_1465813f0;

struct UnboxResult_1422ac300 {
    VM_1422ac300* vm;
    Value_1422ac300* result;
    uint32_t val;
    UnboxResult_1422ac300(VM_1422ac300& v, Value_1422ac300& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422ac300() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422ac300
void FUN_1422ac300(
    const void*,
    VM_1422ac300& vm,
    const ThunkInfo_1422ac300& ti,
    Value_1422ac300& result
) {
    UnboxResult_1422ac300 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_1465813f0.adj;
    DAT_1465813f0.fn(self, ur.val);
}
}   // namespace f4m_1422ac300

// @f4 0x1422ac710
namespace f4m_1422ac710 {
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

namespace Instances { namespace fl_vec { 
class Vector_int : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_int::*DAT_146581420)(bool& result);

// src: PC_PDB_2019 0x1422ac710
template <>
void ThunkFunc0<Instances::fl_vec::Vector_int, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_vec::Vector_int*>(_this.GetObject())->*DAT_146581420)(args.r);
}
}   // namespace f4m_1422ac710

// @f4 0x1422ac780
namespace f4m_1422ac780 {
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

namespace Instances { namespace fl_vec { 
class Vector_int : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_int::*DAT_146581430)(ASString& result);

// src: PC_PDB_2019 0x1422ac780
template <>
void ThunkFunc0<Instances::fl_vec::Vector_int, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_int* obj = static_cast<Instances::fl_vec::Vector_int*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146581430)(args.r);
}
}   // namespace f4m_1422ac780

// @f4 0x1422ac7f0
namespace f4m_1422ac7f0 {
struct VU_1422ac7f0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422ac7f0(uint32_t u) : VUInt(u) {}
};

struct Value_1422ac7f0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422ac7f0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422ac7f0(u);
    }
};

struct VM_1422ac7f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422ac7f0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422ac7f0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422ac7f0 DAT_146581560;

struct UnboxResult_1422ac7f0 {
    VM_1422ac7f0* vm;
    Value_1422ac7f0* result;
    uint32_t val;
    UnboxResult_1422ac7f0(VM_1422ac7f0& v, Value_1422ac7f0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422ac7f0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422ac7f0
void FUN_1422ac7f0(
    const void*,
    VM_1422ac7f0& vm,
    const ThunkInfo_1422ac7f0& ti,
    Value_1422ac7f0& result
) {
    UnboxResult_1422ac7f0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146581560.adj;
    DAT_146581560.fn(self, ur.val);
}
}   // namespace f4m_1422ac7f0

// @f4 0x1422ac930
namespace f4m_1422ac930 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*DAT_146581590)(bool& result);

// src: PC_PDB_2019 0x1422ac930
template <>
void ThunkFunc0<Instances::fl_vec::Vector_uint, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject())->*DAT_146581590)(args.r);
}
}   // namespace f4m_1422ac930

// @f4 0x1422acbd0
namespace f4m_1422acbd0 {
// src: PC_PDB_2019 0x1422acbd0

namespace Scaleform {

extern "C" const void* DAT_142ee5dd0[];
extern "C" const void* DAT_142ee5648[];

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:
    const Class& FUN_1420a3bb0() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;

    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void FUN_1420d83f0(const Error& e);
    void FUN_1420d87c0(const Error& e);
    void FUN_1420d8800(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().FUN_1420d87c0(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, DAT_142ee5648), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5dd0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5dd0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5dd0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5dd0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().FUN_1420a3bb0().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().FUN_1420d83f0(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().FUN_1420d8800(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().FUN_1420d8800(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<Ptr<ASStringNode>>::Concat<Instances::fl_vec::Vector_String>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_String&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422acbd0

// @f4 0x1422acda0
namespace f4m_1422acda0 {
extern const char DAT_142ee5b58[];
extern const char DAT_142ee5b80[];

namespace Scaleform
{
class MemoryHeap;

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

    uint64_t Capacity;
};

template <class T>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0), Policy() {}

    T* Data;
    uint64_t Size;
    ArrayDefaultPolicy Policy;
};

template <class T>
struct ArrayDataDH : ArrayDataBase<T>
{
    ArrayDataDH(MemoryHeap* heap) : pHeap(heap) {}

    const MemoryHeap* pHeap;
};

// A dynamic array that allocates from a given heap.
template <class T>
class ArrayDH
{
public:
    explicit ArrayDH(MemoryHeap* heap) : Data(heap) {}

    ArrayDataDH<T> Data;
};

namespace GFx
{
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    int32_t RefCount;

    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3
{
    class VM;
    class Class;
    class Object;
    class Value;

    namespace ClassTraits
    {
        class Traits;
    }

    class Traits
    {
    public:
        void* Alloc() const;
        Class& FUN_1420a3bb0() const;
        Class& GetConstructor() const { return FUN_1420a3bb0(); }
        bool IsArrayLike() const { return (Flags & 1) != 0; }
        VM& GetVM() const { return *pVM; }

        uint8_t TraitsData[0x70];
        uint8_t Flags;
        void* pParent;
        VM* pVM;
    };

    namespace ClassTraits
    {
        class Traits : public AS3::Traits
        {
        public:
            bool IsParentTypeOf(const Traits& other) const;
        };
    }

    namespace InstanceTraits
    {
        class Traits : public AS3::Traits
        {
        };
    }

    class Object
    {
    public:
        AS3::Traits& GetTraits() const { return *pTraits; }

        const void* pVtable;
        uint8_t RefCountData[0x20];
        AS3::Traits* pTraits;
        uint8_t DynamicAttrs[0x10];
    };

    class Class : public Object
    {
    public:
        const ClassTraits::Traits& GetClassTraits() const { return static_cast<const ClassTraits::Traits&>(GetTraits()); }
    };

    class Value
    {
    public:
        void Pick(Object* v);
        double AsNumber() const { return value.VNumber; }
        Object* GetObject() const { return value.VObj; }

        unsigned long Flags;
        void* Bonus;
        union
        {
            double VNumber;
            Object* VObj;
            uint64_t Raw[2];
        } value;
    };

    class VM
    {
    public:
        enum ErrorID
        {
            eNotImplementedYet = 1001,
            eCheckTypeFailedError = 1034
        };

        class Error
        {
        public:
            Error(ErrorID id, VM& vm);

            int ID;
            ASString Message;
        };

        Traits& GetValueTraits(const Value& v) const;
        const ClassTraits::Traits& GetClassTraits(const Value& v) const;
        const ClassTraits::Traits& GetClassTraitsArray() const { return *pClassTraitsArray; }
        MemoryHeap* GetMemoryHeap() const { return pHeap; }
        void FUN_1420d83f0(const Error& e);
        void ThrowError(const Error& e) { FUN_1420d83f0(e); }
        void ThrowUninitializedError(const Error& e);

        uint8_t VMHeader[0x30];
        MemoryHeap* pHeap;
        uint8_t VMState[0x1e0];
        const ClassTraits::Traits* pClassTraitsArray;
    };

    class ArrayBase
    {
    public:
        ArrayBase(VM& vm, const void* vtable)
        {
            Fixed = false;
            pVM = &vm;
            pVtable = vtable;
        }

        VM& GetVM() const { return *pVM; }

        const void* pVtable;
        bool Fixed;
        VM* pVM;
    };

    namespace Instances
    {
        namespace fl_vec
        {
            class Vector_double;
        }
    }

    template <class T>
    class VectorBase : public ArrayBase
    {
    public:
        VectorBase(MemoryHeap* heap, VM& vm) : ArrayBase(vm, DAT_142ee5b58), ValueA(heap) {}

        void Append(const VectorBase& other);

        template <class TR>
        void Concat(Value& result, unsigned argc, const Value* const argv, TR& currObj);

        ArrayDH<T> ValueA;
    };

    namespace Instances
    {
        namespace fl
        {
            class Object : public AS3::Object
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return static_cast<InstanceTraits::Traits&>(GetTraits()); }

            protected:
                Object(InstanceTraits::Traits& t);
            };
        }

        namespace fl_vec
        {
            // Installs the vector class's virtual table once the Object part is built.
            class VectorInstance : public fl::Object
            {
            protected:
                VectorInstance(InstanceTraits::Traits& t, const void* vtable) : fl::Object(t) { pVtable = vtable; }
            };

            class Vector_double : public VectorInstance
            {
            public:
                Vector_double(InstanceTraits::Traits& t) : VectorInstance(t, DAT_142ee5b80), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

                void PushBack(double v);

                VectorBase<double> V;
            };
        }
    }
}
}
}

// src: PC_PDB_2019 0x1422acda0
template <>
template <>
void Scaleform::GFx::AS3::VectorBase<double>::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(
    Scaleform::GFx::AS3::Value& result, unsigned argc, const Scaleform::GFx::AS3::Value* const argv,
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_double& currObj)
{
    typedef Instances::fl_vec::Vector_double TR;

    VM& vm = GetVM();
    const ClassTraits::Traits& ctr = currObj.GetInstanceTraits().GetConstructor().GetClassTraits();
    InstanceTraits::Traits& itr = currObj.GetInstanceTraits();

    // The result is a new vector of the same type holding this vector's elements.
    TR* r = new (itr.Alloc()) TR(itr);
    result.Pick(r);
    r->V.Append(currObj.V);

    for (unsigned i = 0; i < argc; ++i)
    {
        const Value& arg = argv[i];
        const Traits& argTraits = vm.GetValueTraits(arg);
        const ClassTraits::Traits& argClassTraits = vm.GetClassTraits(arg);

        if (argTraits.IsArrayLike())
        {
            if (vm.GetClassTraitsArray().IsParentTypeOf(argClassTraits))
            {
                // Concatenating a plain Array is not supported.
                GetVM().ThrowError(VM::Error(VM::eNotImplementedYet, GetVM()));
                return;
            }

            if (&ctr != &argClassTraits)
            {
                GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }

            r->V.Append(static_cast<TR*>(arg.GetObject())->V);
        }
        else
        {
            if (!ctr.IsParentTypeOf(GetVM().GetClassTraits(arg)))
            {
                GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }

            r->PushBack(arg.AsNumber());
        }
    }
}
}   // namespace f4m_1422acda0

// @f4 0x1422acf70
namespace f4m_1422acf70 {
// src: PC_PDB_2019 0x1422acf70

namespace Scaleform {

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
class AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

extern "C" const void* DAT_142ee56a0[];
extern "C" const void* DAT_142ee5670[];

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:

    const Class& FUN_1420a3bb0() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:

    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:

    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;


    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:

    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
public:
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void FUN_1420d83f0(const Error& e);
    void ThrowRangeError(const Error& e);
    void FUN_1420d8800(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, DAT_142ee5670), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee56a0, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().FUN_1420a3bb0().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().FUN_1420d83f0(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().FUN_1420d8800(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().FUN_1420d8800(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<long>::Concat<Instances::fl_vec::Vector_int>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_int&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422acf70
