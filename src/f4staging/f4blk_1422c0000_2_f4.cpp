// src/f4staging/f4blk_1422c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c2010
namespace f4m_1422c2010 {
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
class Vector_String : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_String::*DAT_146581890)(ASString& result);

// src: PC_PDB_2019 0x1422c2010
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_String* obj = static_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146581890)(args.r);
}
}   // namespace f4m_1422c2010

// @f4 0x1422c2080
namespace f4m_1422c2080 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_String : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_String::*DAT_146581940)(SPtr<Instances::fl_vec::Vector_String>& result);

// src: PC_PDB_2019 0x1422c2080
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 16, SPtr<Instances::fl_vec::Vector_String> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_String* obj = static_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_String> args(vm, result);
    (obj->*DAT_146581940)(args.r);
}
}   // namespace f4m_1422c2080

// @f4 0x1422c2130
namespace f4m_1422c2130 {
namespace Scaleform { namespace GFx {

class ASStringManager;

// A shared string node; freed through the manager when its count drops to zero.
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;          // 0x00
    ASStringManager* pManager;  // 0x08
    ASStringNode* pNextAlloc;   // 0x10
    uint32_t RefCount;          // 0x18
    uint32_t HashFlags;         // 0x1c
    uint32_t Size;              // 0x20
};

// Owns the string nodes; the empty string's node is embedded.
class ASStringManager {
public:
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;   // 0x40
};

// A reference-counted string.
class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

// The builtin strings and the manager that creates the rest.
class StringManager {
public:
    ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

    ASStringNode* Builtins[65];        // 0x000
    ASStringManager* pStringManager;   // 0x208
};

class Object {};

class Value {
public:
    Object* GetObject() const { return value.VObj; }

    void AssignUnsafe(const ASString& v);

    unsigned long Flags;
    void* Bonus;
    union VU {
        Object* VObj;
        void* VPtr;
    } value;
    uint8_t unk18[8];
};

struct ThunkInfo;

class VM {
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;                  // 0x08
    bool InDestructor;                 // 0x09
    bool LoadingAbcFile;               // 0x0a
    StringManager& StringManagerRef;   // 0x10
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;              // 0xa8
};

namespace Instances { namespace fl_vec {
class __multiple_inheritance Vector_String;
} }

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// The method table entry the thunk calls (Vector.<String> method 17).
extern void (Instances::fl_vec::Vector_String::* const DAT_146581950)(ASString& result);

namespace Scaleform { namespace GFx { namespace AS3 {

// Holds the string result of a thunked call and stores it in the AS3 result when no exception was thrown.
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& result) : vm(_vm), Result(result), r(vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& vm;
    Value& Result;
    R r;
};

template <class T, size_t N, class R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R>
void ThunkFunc0<T, N, R>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
    T* _this = (T*)obj.GetObject();
    UnboxArgV0<R> args(vm, result);
    (_this->*DAT_146581950)(args.r);
}

// src: PC_PDB_2019 0x1422c2130
template struct ThunkFunc0<Instances::fl_vec::Vector_String, 17, ASString>;

} } }
}   // namespace f4m_1422c2130

// @f4 0x1422c21a0
namespace f4m_1422c21a0 {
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
class Vector_String : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_String::*DAT_146581930)(ASString& result);

// src: PC_PDB_2019 0x1422c21a0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 15, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_String* obj = static_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146581930)(args.r);
}
}   // namespace f4m_1422c21a0

// @f4 0x1422c2210
namespace f4m_1422c2210 {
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
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*DAT_146581720)(ASString& result);

// src: PC_PDB_2019 0x1422c2210
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146581720)(args.r);
}
}   // namespace f4m_1422c2210

// @f4 0x1422c2280
namespace f4m_1422c2280 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_double : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*DAT_1465817d0)(SPtr<Instances::fl_vec::Vector_double>& result);

// src: PC_PDB_2019 0x1422c2280
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 16, SPtr<Instances::fl_vec::Vector_double> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_double> args(vm, result);
    (obj->*DAT_1465817d0)(args.r);
}
}   // namespace f4m_1422c2280

// @f4 0x1422c2330
namespace f4m_1422c2330 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a number through its out-parameter
// and, unless the call raised an exception, stores the number in the result value.

// Scaleform::GFx::NumberUtil::NaN.
double FUN_1421ae900();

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
        kInt,
        kUInt,
        kNumber,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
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
struct UnboxArgV0Number
{
    UnboxArgV0Number(VM& vm, Value& result) : _vm(vm), Result(result), r(FUN_1421ae900()) {}
    ~UnboxArgV0Number()
    {
        if (!_vm.IsException())
            Result.SetNumber(r);
    }

    VM& _vm;
    Value& Result;
    double r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*DAT_1465817e0)(double& result);

// src: PC_PDB_2019 0x1422c2330
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 17, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_1465817e0)(args.r);
}
}   // namespace f4m_1422c2330

// @f4 0x1422c23a0
namespace f4m_1422c23a0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a number through its out-parameter
// and, unless the call raised an exception, stores the number in the result value.

// Scaleform::GFx::NumberUtil::NaN.
double FUN_1421ae900();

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
        kInt,
        kUInt,
        kNumber,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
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
struct UnboxArgV0Number
{
    UnboxArgV0Number(VM& vm, Value& result) : _vm(vm), Result(result), r(FUN_1421ae900()) {}
    ~UnboxArgV0Number()
    {
        if (!_vm.IsException())
            Result.SetNumber(r);
    }

    VM& _vm;
    Value& Result;
    double r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*DAT_1465817c0)(double& result);

// src: PC_PDB_2019 0x1422c23a0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 15, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_1465817c0)(args.r);
}
}   // namespace f4m_1422c23a0

// @f4 0x1422c2410
namespace f4m_1422c2410 {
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

extern void (Instances::fl_vec::Vector_int::*DAT_146581440)(ASString& result);

// src: PC_PDB_2019 0x1422c2410
template <>
void ThunkFunc0<Instances::fl_vec::Vector_int, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_int* obj = static_cast<Instances::fl_vec::Vector_int*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_146581440)(args.r);
}
}   // namespace f4m_1422c2410

// @f4 0x1422c2480
namespace f4m_1422c2480 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_int : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_int::*DAT_1465814f0)(SPtr<Instances::fl_vec::Vector_int>& result);

// src: PC_PDB_2019 0x1422c2480
template <>
void ThunkFunc0<Instances::fl_vec::Vector_int, 16, SPtr<Instances::fl_vec::Vector_int> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_int* obj = static_cast<Instances::fl_vec::Vector_int*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_int> args(vm, result);
    (obj->*DAT_1465814f0)(args.r);
}
}   // namespace f4m_1422c2480

// @f4 0x1422c2530
namespace f4m_1422c2530 {
struct VU_1422c2530 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422c2530(uint32_t u) : VUInt(u) {}
};

struct Value_1422c2530 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c2530 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_1422c2530(u);
    }
};

struct VM_1422c2530 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422c2530 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c2530 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2530 DAT_146581500;

struct UnboxResult_1422c2530 {
    VM_1422c2530* vm;
    Value_1422c2530* result;
    uint32_t val;
    UnboxResult_1422c2530(VM_1422c2530& v, Value_1422c2530& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422c2530() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422c2530
void FUN_1422c2530(
    const void*,
    VM_1422c2530& vm,
    const ThunkInfo_1422c2530& ti,
    Value_1422c2530& result
) {
    UnboxResult_1422c2530 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146581500.adj;
    DAT_146581500.fn(self, ur.val);
}
}   // namespace f4m_1422c2530

// @f4 0x1422c25a0
namespace f4m_1422c25a0 {
struct VU_1422c25a0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422c25a0(uint32_t u) : VUInt(u) {}
};

struct Value_1422c25a0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c25a0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_1422c25a0(u);
    }
};

struct VM_1422c25a0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422c25a0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c25a0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c25a0 DAT_1465814e0;

struct UnboxResult_1422c25a0 {
    VM_1422c25a0* vm;
    Value_1422c25a0* result;
    uint32_t val;
    UnboxResult_1422c25a0(VM_1422c25a0& v, Value_1422c25a0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422c25a0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422c25a0
void FUN_1422c25a0(
    const void*,
    VM_1422c25a0& vm,
    const ThunkInfo_1422c25a0& ti,
    Value_1422c25a0& result
) {
    UnboxResult_1422c25a0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_1465814e0.adj;
    DAT_1465814e0.fn(self, ur.val);
}
}   // namespace f4m_1422c25a0

// @f4 0x1422c2610
namespace f4m_1422c2610 {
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

extern void (Instances::fl_vec::Vector_object::*DAT_1465812d0)(ASString& result);

// src: PC_PDB_2019 0x1422c2610
template <>
void ThunkFunc0<Instances::fl_vec::Vector_object, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_object* obj = static_cast<Instances::fl_vec::Vector_object*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_1465812d0)(args.r);
}
}   // namespace f4m_1422c2610

// @f4 0x1422c2680
namespace f4m_1422c2680 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_object : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_object::*DAT_146581380)(SPtr<Instances::fl_vec::Vector_object>& result);

// src: PC_PDB_2019 0x1422c2680
template <>
void ThunkFunc0<Instances::fl_vec::Vector_object, 16, SPtr<Instances::fl_vec::Vector_object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_object* obj = static_cast<Instances::fl_vec::Vector_object*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_object> args(vm, result);
    (obj->*DAT_146581380)(args.r);
}
}   // namespace f4m_1422c2680

// @f4 0x1422c2770
namespace f4m_1422c2770 {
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
class Vector_uint : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*DAT_1465815b0)(ASString& result);

// src: PC_PDB_2019 0x1422c2770
template <>
void ThunkFunc0<Instances::fl_vec::Vector_uint, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_uint* obj = static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_1465815b0)(args.r);
}
}   // namespace f4m_1422c2770

// @f4 0x1422c27e0
namespace f4m_1422c27e0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec { 
class Vector_uint : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*DAT_146581660)(SPtr<Instances::fl_vec::Vector_uint>& result);

// src: PC_PDB_2019 0x1422c27e0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_uint, 16, SPtr<Instances::fl_vec::Vector_uint> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_uint* obj = static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_uint> args(vm, result);
    (obj->*DAT_146581660)(args.r);
}
}   // namespace f4m_1422c27e0

// @f4 0x1422c2890
namespace f4m_1422c2890 {
struct VU_1422c2890 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422c2890(uint32_t u) : VUInt(u) {}
};

struct Value_1422c2890 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c2890 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422c2890(u);
    }
};

struct VM_1422c2890 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422c2890 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c2890 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2890 DAT_146581670;

struct UnboxResult_1422c2890 {
    VM_1422c2890* vm;
    Value_1422c2890* result;
    uint32_t val;
    UnboxResult_1422c2890(VM_1422c2890& v, Value_1422c2890& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422c2890() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422c2890
void FUN_1422c2890(
    const void*,
    VM_1422c2890& vm,
    const ThunkInfo_1422c2890& ti,
    Value_1422c2890& result
) {
    UnboxResult_1422c2890 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146581670.adj;
    DAT_146581670.fn(self, ur.val);
}
}   // namespace f4m_1422c2890

// @f4 0x1422c2900
namespace f4m_1422c2900 {
struct VU_1422c2900 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422c2900(uint32_t u) : VUInt(u) {}
};

struct Value_1422c2900 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422c2900 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422c2900(u);
    }
};

struct VM_1422c2900 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422c2900 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c2900 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2900 DAT_146581650;

struct UnboxResult_1422c2900 {
    VM_1422c2900* vm;
    Value_1422c2900* result;
    uint32_t val;
    UnboxResult_1422c2900(VM_1422c2900& v, Value_1422c2900& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422c2900() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422c2900
void FUN_1422c2900(
    const void*,
    VM_1422c2900& vm,
    const ThunkInfo_1422c2900& ti,
    Value_1422c2900& result
) {
    UnboxResult_1422c2900 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146581650.adj;
    DAT_146581650.fn(self, ur.val);
}
}   // namespace f4m_1422c2900

// @f4 0x1422c2970
namespace f4m_1422c2970 {
struct ASStringNode_1422c2970;
struct ASString_1422c2970;
struct AS3Value_1422c2970;

extern "C" {
ASStringNode_1422c2970* FUN_1421abe60(void* mgr, const char* s, size_t len, uint32_t flags);
void FUN_1421aca00(ASStringNode_1422c2970* node);
struct CheckResult_1422c2970 { bool ok; };
CheckResult_1422c2970* FUN_142087920(const AS3Value_1422c2970* self, CheckResult_1422c2970* out, ASString_1422c2970& res);
void FUN_142081480(AS3Value_1422c2970* self, const ASString_1422c2970& s);
extern uint8_t DAT_142c5aa80;
}

struct ASStringManager_1422c2970 {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode_1422c2970 {
    uint8_t unk00[0x08];
    ASStringManager_1422c2970* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

struct ASString_1422c2970 {
    ASStringNode_1422c2970* pNode;

    ASString_1422c2970(ASStringNode_1422c2970* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString_1422c2970(const ASString_1422c2970& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString_1422c2970() {
        pNode->Release();
    }
    void AssignNode(ASStringNode_1422c2970* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_1422c2970 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder_1422c2970 {
    uint8_t unk00[0x208];
    ASStringManager_1422c2970* mgr;
};

struct VM_1422c2970 {
    uint8_t unk00[0x10];
    StringManagerHolder_1422c2970* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager_1422c2970* GetStringManager() const { return holder->mgr; }
};

struct ThunkInfo_1422c2970 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c2970 {
    void (*fn)(void*, ASString_1422c2970&, const ASString_1422c2970&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2970 DAT_1465818a0;

struct UnboxArgV0_1422c2970 {
    VM_1422c2970* vm;
    AS3Value_1422c2970* result;
    ASString_1422c2970 arg;

    UnboxArgV0_1422c2970(VM_1422c2970& v, AS3Value_1422c2970& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode_1422c2970*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0_1422c2970() {
        if (!vm->ExceptionThrown) {
            FUN_142081480(result, arg);
        }
    }
};

struct UnboxArgV1_1422c2970 : public UnboxArgV0_1422c2970 {
    ASString_1422c2970 v1;

    UnboxArgV1_1422c2970(VM_1422c2970& vm, AS3Value_1422c2970& r, uint32_t argc, const AS3Value_1422c2970* argv, const ASString_1422c2970& def)
        : UnboxArgV0_1422c2970(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode_1422c2970* nn = reinterpret_cast<ASStringNode_1422c2970*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult_1422c2970 cr;
                FUN_142087920(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef_1422c2970 {
    ASStringNode_1422c2970* pNode;

    explicit ASStringDef_1422c2970(ASStringNode_1422c2970* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    ~ASStringDef_1422c2970() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c2970
void FUN_1422c2970(
    const void*,
    VM_1422c2970& vm,
    const ThunkInfo_1422c2970& ti,
    AS3Value_1422c2970& result,
    uint32_t argc,
    const AS3Value_1422c2970* argv
) {
    void* obj = ti.obj;
    ASStringManager_1422c2970* sm = vm.GetStringManager();
    ASStringDef_1422c2970 defStr(FUN_1421abe60(sm, reinterpret_cast<const char*>(&DAT_142c5aa80), 1, 0));
    UnboxArgV1_1422c2970 args(vm, result, argc, argv, *reinterpret_cast<const ASString_1422c2970*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465818a0.adj;
        DAT_1465818a0.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422c2970

// @f4 0x1422c2ad0
namespace f4m_1422c2ad0 {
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

struct Obj_1422c2ad0 : public RefCountBaseGC<328> {};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), ValLo(other.ValLo), ValHi(other.ValHi) {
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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c2ad0* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c2ad0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c2ad0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c2ad0 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c2ad0>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2ad0 DAT_146581970;

static inline void AssignSPtr_1422c2ad0(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c2ad0> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_1422c2ad0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_1422c2ad0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c2ad0 {
    VM_1422c2ad0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c2ad0> arg;

    UnboxArgV0_1422c2ad0(VM_1422c2ad0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c2ad0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c2ad0(r, arg);
        }
    }
};

struct UnboxArgV1_1422c2ad0 : public UnboxArgV0_1422c2ad0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422c2ad0(VM_1422c2ad0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422c2ad0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c2ad0
void FUN_1422c2ad0(
    const void*,
    VM_1422c2ad0& vm,
    const ThunkInfo_1422c2ad0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422c2ad0(GetDef_1422c2ad0()));
    UnboxArgV1_1422c2ad0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581970.adj;
        DAT_146581970.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422c2ad0

// @f4 0x1422c2cb0
namespace f4m_1422c2cb0 {
struct ASStringNode_1422c2cb0;
struct ASString_1422c2cb0;
struct AS3Value_1422c2cb0;

extern "C" {
ASStringNode_1422c2cb0* FUN_1421abe60(void* mgr, const char* s, size_t len, uint32_t flags);
void FUN_1421aca00(ASStringNode_1422c2cb0* node);
struct CheckResult_1422c2cb0 { bool ok; };
CheckResult_1422c2cb0* FUN_142087920(const AS3Value_1422c2cb0* self, CheckResult_1422c2cb0* out, ASString_1422c2cb0& res);
void FUN_142081480(AS3Value_1422c2cb0* self, const ASString_1422c2cb0& s);
extern uint8_t DAT_142c5aa80;
}

struct ASStringManager_1422c2cb0 {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode_1422c2cb0 {
    uint8_t unk00[0x08];
    ASStringManager_1422c2cb0* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

struct ASString_1422c2cb0 {
    ASStringNode_1422c2cb0* pNode;

    ASString_1422c2cb0(ASStringNode_1422c2cb0* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString_1422c2cb0(const ASString_1422c2cb0& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString_1422c2cb0() {
        pNode->Release();
    }
    void AssignNode(ASStringNode_1422c2cb0* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_1422c2cb0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder_1422c2cb0 {
    uint8_t unk00[0x208];
    ASStringManager_1422c2cb0* mgr;
};

struct VM_1422c2cb0 {
    uint8_t unk00[0x10];
    StringManagerHolder_1422c2cb0* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager_1422c2cb0* GetStringManager() const { return holder->mgr; }
};

struct ThunkInfo_1422c2cb0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c2cb0 {
    void (*fn)(void*, ASString_1422c2cb0&, const ASString_1422c2cb0&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2cb0 DAT_146581730;

struct UnboxArgV0_1422c2cb0 {
    VM_1422c2cb0* vm;
    AS3Value_1422c2cb0* result;
    ASString_1422c2cb0 arg;

    UnboxArgV0_1422c2cb0(VM_1422c2cb0& v, AS3Value_1422c2cb0& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode_1422c2cb0*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0_1422c2cb0() {
        if (!vm->ExceptionThrown) {
            FUN_142081480(result, arg);
        }
    }
};

struct UnboxArgV1_1422c2cb0 : public UnboxArgV0_1422c2cb0 {
    ASString_1422c2cb0 v1;

    UnboxArgV1_1422c2cb0(VM_1422c2cb0& vm, AS3Value_1422c2cb0& r, uint32_t argc, const AS3Value_1422c2cb0* argv, const ASString_1422c2cb0& def)
        : UnboxArgV0_1422c2cb0(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode_1422c2cb0* nn = reinterpret_cast<ASStringNode_1422c2cb0*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult_1422c2cb0 cr;
                FUN_142087920(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef_1422c2cb0 {
    ASStringNode_1422c2cb0* pNode;

    explicit ASStringDef_1422c2cb0(ASStringNode_1422c2cb0* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    ~ASStringDef_1422c2cb0() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c2cb0
void FUN_1422c2cb0(
    const void*,
    VM_1422c2cb0& vm,
    const ThunkInfo_1422c2cb0& ti,
    AS3Value_1422c2cb0& result,
    uint32_t argc,
    const AS3Value_1422c2cb0* argv
) {
    void* obj = ti.obj;
    ASStringManager_1422c2cb0* sm = vm.GetStringManager();
    ASStringDef_1422c2cb0 defStr(FUN_1421abe60(sm, reinterpret_cast<const char*>(&DAT_142c5aa80), 1, 0));
    UnboxArgV1_1422c2cb0 args(vm, result, argc, argv, *reinterpret_cast<const ASString_1422c2cb0*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581730.adj;
        DAT_146581730.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422c2cb0

// @f4 0x1422c2e10
namespace f4m_1422c2e10 {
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

struct Obj_1422c2e10 : public RefCountBaseGC<328> {};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), ValLo(other.ValLo), ValHi(other.ValHi) {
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
extern "C" void FUN_142081560(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj_1422c2e10* obj);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1422c2e10 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422c2e10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422c2e10 {
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c2e10>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2e10 DAT_146581800;

static inline void AssignSPtr_1422c2e10(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c2e10> p) {
    FUN_142081560(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef_1422c2e10() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef_1422c2e10(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422c2e10 {
    VM_1422c2e10* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj_1422c2e10> arg;

    UnboxArgV0_1422c2e10(VM_1422c2e10& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_1422c2e10() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr_1422c2e10(r, arg);
        }
    }
};

struct UnboxArgV1_1422c2e10 : public UnboxArgV0_1422c2e10 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422c2e10(VM_1422c2e10& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422c2e10(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c2e10
void FUN_1422c2e10(
    const void*,
    VM_1422c2e10& vm,
    const ThunkInfo_1422c2e10& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422c2e10(GetDef_1422c2e10()));
    UnboxArgV1_1422c2e10 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581800.adj;
        DAT_146581800.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422c2e10

// @f4 0x1422c2ff0
namespace f4m_1422c2ff0 {
struct ASStringNode_1422c2ff0;
struct ASString_1422c2ff0;
struct AS3Value_1422c2ff0;

extern "C" {
ASStringNode_1422c2ff0* FUN_1421abe60(void* mgr, const char* s, size_t len, uint32_t flags);
void FUN_1421aca00(ASStringNode_1422c2ff0* node);
struct CheckResult_1422c2ff0 { bool ok; };
CheckResult_1422c2ff0* FUN_142087920(const AS3Value_1422c2ff0* self, CheckResult_1422c2ff0* out, ASString_1422c2ff0& res);
void FUN_142081480(AS3Value_1422c2ff0* self, const ASString_1422c2ff0& s);
extern uint8_t DAT_142c5aa80;
}

struct ASStringManager_1422c2ff0 {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode_1422c2ff0 {
    uint8_t unk00[0x08];
    ASStringManager_1422c2ff0* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            FUN_1421aca00(this);
        }
    }
};

struct ASString_1422c2ff0 {
    ASStringNode_1422c2ff0* pNode;

    ASString_1422c2ff0(ASStringNode_1422c2ff0* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString_1422c2ff0(const ASString_1422c2ff0& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString_1422c2ff0() {
        pNode->Release();
    }
    void AssignNode(ASStringNode_1422c2ff0* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_1422c2ff0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder_1422c2ff0 {
    uint8_t unk00[0x208];
    ASStringManager_1422c2ff0* mgr;
};

struct VM_1422c2ff0 {
    uint8_t unk00[0x10];
    StringManagerHolder_1422c2ff0* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager_1422c2ff0* GetStringManager() const { return holder->mgr; }
};

struct ThunkInfo_1422c2ff0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422c2ff0 {
    void (*fn)(void*, ASString_1422c2ff0&, const ASString_1422c2ff0&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422c2ff0 DAT_146581450;

struct UnboxArgV0_1422c2ff0 {
    VM_1422c2ff0* vm;
    AS3Value_1422c2ff0* result;
    ASString_1422c2ff0 arg;

    UnboxArgV0_1422c2ff0(VM_1422c2ff0& v, AS3Value_1422c2ff0& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode_1422c2ff0*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0_1422c2ff0() {
        if (!vm->ExceptionThrown) {
            FUN_142081480(result, arg);
        }
    }
};

struct UnboxArgV1_1422c2ff0 : public UnboxArgV0_1422c2ff0 {
    ASString_1422c2ff0 v1;

    UnboxArgV1_1422c2ff0(VM_1422c2ff0& vm, AS3Value_1422c2ff0& r, uint32_t argc, const AS3Value_1422c2ff0* argv, const ASString_1422c2ff0& def)
        : UnboxArgV0_1422c2ff0(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode_1422c2ff0* nn = reinterpret_cast<ASStringNode_1422c2ff0*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult_1422c2ff0 cr;
                FUN_142087920(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef_1422c2ff0 {
    ASStringNode_1422c2ff0* pNode;

    explicit ASStringDef_1422c2ff0(ASStringNode_1422c2ff0* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    ~ASStringDef_1422c2ff0() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c2ff0
void FUN_1422c2ff0(
    const void*,
    VM_1422c2ff0& vm,
    const ThunkInfo_1422c2ff0& ti,
    AS3Value_1422c2ff0& result,
    uint32_t argc,
    const AS3Value_1422c2ff0* argv
) {
    void* obj = ti.obj;
    ASStringManager_1422c2ff0* sm = vm.GetStringManager();
    ASStringDef_1422c2ff0 defStr(FUN_1421abe60(sm, reinterpret_cast<const char*>(&DAT_142c5aa80), 1, 0));
    UnboxArgV1_1422c2ff0 args(vm, result, argc, argv, *reinterpret_cast<const ASString_1422c2ff0*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146581450.adj;
        DAT_146581450.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_1422c2ff0
