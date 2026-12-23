// src/f4staging/f4blk_1422a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422ad140
namespace f4m_1422ad140 {
// src: PC_PDB_2019 0x1422ad140

namespace Scaleform {

extern "C" const void* DAT_142ee6020[];
extern "C" const void* DAT_142ee5620[];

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
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, DAT_142ee5620), ValueA(pheap) {}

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
        : fl::Object(t), V((vftable = DAT_142ee6020, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee6020, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee6020, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee6020, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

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

template void VectorBase<Value>::Concat<Instances::fl_vec::Vector_object>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_object&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ad140

// @f4 0x1422ad350
namespace f4m_1422ad350 {
// src: PC_PDB_2019 0x1422ad350

namespace Scaleform {

extern "C" const void* DAT_142ee5910[];
extern "C" const void* DAT_142ee58e8[];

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
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, DAT_142ee58e8), ValueA(pheap) {}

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
        : fl::Object(t), V((vftable = DAT_142ee5910, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5910, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5910, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = DAT_142ee5910, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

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

template void VectorBase<unsigned long>::Concat<Instances::fl_vec::Vector_uint>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_uint&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422ad350

// @f4 0x1422ad900
namespace f4m_1422ad900 {
// src: PC_PDB_2019 0x1422ad900 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)
// VectorBase<Value>::DeleteMultipleAt<Vector_object>: copies the removed values into the 'deleted' vector, then
// removes them.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    typedef T ValueType;

    void PushBack(const T& val);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

// src: Scaleform SDK (ArrayBase)
template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    UPInt GetSize() const { return Data.Size; }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
    void RemoveMultipleAt(UPInt index, UPInt num);
    ValueType& operator[](UPInt index) { return Data.Data[index]; }

    ArrayData Data;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

// src: Scaleform SDK (AS3 Value, 32 bytes)
class Value {
public:
    unsigned Flags;
    void* Bonus;
    void* value[2];
};

class VM {
public:
    enum ErrorID {
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e);   // 0x1420d87c0, the name the shared symbols give this address
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    bool CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

namespace Instances { namespace fl_vec { class Vector_object; } }

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase {
public:
    CheckResult PushBack(const T& v)
    {
        if (CheckFixed())
        {
            ValueA.PushBack(v);
            return true;
        }
        return false;
    }

protected:
    template <class VectorType>
    void DeleteMultipleAt(UPInt pos, UPInt count, VectorType& deleted)
    {
        for (UPInt i = 0; i < count && pos + i < ValueA.GetSize(); ++i)
            deleted.PushBack(ValueA[pos + i]);
        ValueA.RemoveMultipleAt(pos, count);
    }

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 18
};

namespace Instances {
namespace fl {
// src: Scaleform SDK (AS3 Object instance, reduced)
class Object {
public:
    void* vtable;
    char m_unk08[0x38];
};
}

namespace fl_vec {
// src: Scaleform SDK (AS3 Vector.<*> instance)
class Vector_object : public fl::Object {
public:
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;   // 40
};
}
}

template void VectorBase<Value>::DeleteMultipleAt<Instances::fl_vec::Vector_object>(UPInt pos, UPInt count, Instances::fl_vec::Vector_object& deleted);

}
}
}
}   // namespace f4m_1422ad900
