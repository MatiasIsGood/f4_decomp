// src/f4staging/f4blk_1421b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421bb150
namespace f4m_1421bb150 {
// src: PC_PDB_2019 0x1421bb150
// Scaleform AS3 thunk for Socket method 33 (one Number argument, result written straight into the result value):
// unboxes the receiver and the argument (+Infinity when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Number(double& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bb150)(Value& result, double a0);
extern SocketMethod1421bb150 DAT_14657e878;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 33, const Value, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657e878)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bb150

// @f4 0x1421bb580
namespace f4m_1421bb580 {
// src: PC_PDB_2019 0x1421bb580
// Scaleform AS3 thunk for Socket method 34 (one Number argument, result written straight into the result value):
// unboxes the receiver and the argument (+Infinity when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Number(double& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bb580)(Value& result, double a0);
extern SocketMethod1421bb580 DAT_14657e888;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 34, const Value, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657e888)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bb580

// @f4 0x1421bb610
namespace f4m_1421bb610 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e920;
extern void (*DAT_14657e918)(uint64_t, void*, Object*, void*);

void FUN_1421bb610(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657e918(DAT_14657e920 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bb610

// @f4 0x1421bb6a0
namespace f4m_1421bb6a0 {
// src: PC_PDB_2019 0x1421bb6a0
// Scaleform AS3 thunk for Socket method 35 (one int argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bb6a0)(Value& result, long a0);
extern SocketMethod1421bb6a0 DAT_14657e898;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 35, const Value, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*DAT_14657e898)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bb6a0

// @f4 0x1421bb7c0
namespace f4m_1421bb7c0 {
// Scaleform GFx AS3 thunk types (only the fields this function touches). // src: PDB 1.10.155

union VU1 {
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

struct VSUnion {
    VU1 _1;
    void* _2;
};

union VU {
    VSUnion VS;
};

struct Value {
    unsigned int Flags;   // +0x00
    unsigned int m_pad04; // +0x04
    void* m_pad08;        // +0x08
    VU value;             // +0x10
};

struct VM {
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Value::Convert2Boolean -- returns bool in al (8-bit return) // src: PDB 1.10.155
unsigned char FUN_142086f10(const Value* value);

extern "C" void (*DAT_14657ea88)(void* self, Value* result, unsigned char flag);
extern "C" int DAT_14657ea90;

// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_net::URLRequest,21,Scaleform::GFx::AS3::Value const ,bool>::Func  // src: PC_PDB_2019 0x1421bb7c0
void FUN_1421bb7c0(const void* formal, VM* vm, const Value* obj, Value* result, unsigned int argc, const Value* argv)
{
    void* instancePtr = obj->value.VS._1.VStr;
    unsigned char converted = 0;

    if (argc > 0) {
        converted = FUN_142086f10(argv);
    }

    if (!vm->HandleException) {
        void* method = (char*)instancePtr + DAT_14657ea90;
        DAT_14657ea88(method, result, converted);
    }
}
}   // namespace f4m_1421bb7c0

// @f4 0x1421bb820
namespace f4m_1421bb820 {
namespace Scaleform
{
class MemoryHeap;

namespace GFx
{
class ASStringManager;

// src: PC_PDB_2019 for the type and ReleaseNode, reasoned names for the node fields.
struct ASStringNode
{
    void AddRef() { ++RefCount; }

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode(); // src: PC_PDB_2019 0x1421aca00

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t HashFlags;
};

// src: PC_PDB_2019 for the type, reasoned name for the node pointer.
class ASString
{
public:
    ASStringNode* pNode;
};

// src: PC_PDB_2019 for the type, reasoned names for the string manager layout.
class ASStringManager
{
public:
    virtual ~ASStringManager();

    MemoryHeap* pHeap;
    ASStringNode* pFreeStringNodes;
    void* pFreeTextBuffers;
    void* pStringNodePages;
    void* pTextBufferPages;
    void* pStringTable;
    size_t StringCount;
    ASStringNode EmptyStringNode;
};

namespace AS3
{
struct ThunkInfo;
class FlashUI;
class XMLSupport;
class Value;

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

// src: PC_PDB_2019 for the type, reasoned names for its built-in string cache.
class StringManager
{
public:
    ASStringNode* Builtins[65];
    ASStringManager* pStringManager;
};

// src: PC_PDB_2019 for the types, reasoned names for the storage fields.
class ValueStack
{
    Value* pCurrent;
    Value* pEnd;
    Value* pPage;
    void* pPages;
};

class ValueRegisterFile
{
    Value* pCurrent;
    Value* pEnd;
    Value* pPage;
    void* pPages;
    size_t Size;
};

// src: PC_PDB_2019 for the VM fields.
class VM
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    struct GCGuard
    {
        void* Collector;
    } GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    XMLSupport* XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    struct
    {
        Value* Data;
        size_t Size;
        size_t Capacity;
        MemoryHeap* Heap;
    } ScopeStack;
    bool HandleException;
};

// src: PC_PDB_2019 for Value layout, reasoned names for the object payload.
class Value
{
public:
    unsigned long Flags;
    union Extra
    {
        void* pTraits;
        size_t Index;
    } Bonus;
    union VU
    {
        Instances::fl_net::Socket* pObject;
        struct
        {
            void* pFunction;
            void* pReceiver;
        } Closure;
    } value;
};

// src: PC_PDB_2019 for the templates, reasoned names for the stored arguments.
template <class A1, class A2>
struct DefArgs2
{
    DefArgs2(A1 first, A2 second)
    {
        Arg2 = second;
        const bool releaseFirst = --first.pNode->RefCount == 0;
        Arg1 = first;
        if (releaseFirst)
            first.pNode->ReleaseNode();
        second.pNode->Release();
    }

    ASString Arg1;
    ASString Arg2;
};

template <class R, class A1, class A2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv,
              const DefArgs2<A1, A2>& defaults);

    VM& Vm;
    Value& Result;
    ASString Arg1;
    ASString Arg2;
};

template <class C, int Method, class R, class A1, class A2>
class ThunkFunc2
{
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result,
                     unsigned int argc, const Value* argv);
};

typedef void (Instances::fl_net::Socket::*SocketMethod)(const Value&, const ASString&, const ASString&);
extern "C" SocketMethod DAT_14657e8a8;

// src: PC_PDB_2019 0x1421bb820
template <>
void ThunkFunc2<Instances::fl_net::Socket, 36, const Value, const ASString&, const ASString&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_net::Socket* socket = obj.value.pObject;
    const StringManager& strings = vm.GetStringManager();

    // Q14: Track the default references separately through argument conversion.
    ASString first;
    const ASString second = {&strings.pStringManager->EmptyStringNode};
    second.pNode->AddRef();
    first.pNode = &strings.pStringManager->EmptyStringNode;
    first.pNode->RefCount += 2;
    second.pNode->AddRef();

    UnboxArgV2<const Value, const ASString&, const ASString&> args(
        vm, result, argc, argv, DefArgs2<const ASString&, const ASString&>(first, second));
    if (!vm.IsException())
        (socket->*DAT_14657e8a8)(args.Result, args.Arg1, args.Arg2);

    args.Arg2.pNode->Release();
    args.Arg1.pNode->Release();
    second.pNode->Release();
    first.pNode->Release();
}
}
}
}
}   // namespace f4m_1421bb820

// @f4 0x1421bbde0
namespace f4m_1421bbde0 {
// src: PC_PDB_2019 0x1421bbde0
// Scaleform AS3 thunk for Socket method 38 (one int argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bbde0)(Value& result, long a0);
extern SocketMethod1421bbde0 DAT_14657e8c8;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 38, const Value, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*DAT_14657e8c8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bbde0

// @f4 0x1421bbf00
namespace f4m_1421bbf00 {
// src: PC_PDB_2019 0x1421bbf00
// Scaleform AS3 thunk for Socket method 39 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bbf00)(Value& result, unsigned long a0);
extern SocketMethod1421bbf00 DAT_14657e8d8;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 39, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*DAT_14657e8d8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bbf00

// @f4 0x1421bbf70
namespace f4m_1421bbf70 {
// src: PC_PDB_2019 0x1421bbf70
// Scaleform AS3 thunk for SharedObject method 3 (one uint argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance SharedObject;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod1421bbf70)(Value& result, unsigned long a0);
extern SharedObjectMethod1421bbf70 DAT_14657e588;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::SharedObject, 3, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::SharedObject* self = reinterpret_cast<Instances::fl_net::SharedObject*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*DAT_14657e588)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bbf70
