// src/f4staging/f4blk_1425d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <functional>
#include "BSTArray.h"

// @f4 0x1425d2120
namespace f4m_1425d2120 {
extern "C" extern const void* DAT_143048620[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_14258ce20(Obj* self, Obj* other);

Obj* FUN_1425d2120(Obj* self, Obj* other) {
    FUN_14258ce20(self, other);
    self->vptr = DAT_143048620;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425d2120

// @f4 0x1425d2200
namespace f4m_1425d2200 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425d2200(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425d2200

// @f4 0x1425d2250
namespace f4m_1425d2250 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425d2250(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425d2250

// @f4 0x1425d22a0
namespace f4m_1425d22a0 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425d22a0(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425d22a0

// @f4 0x1425d22f0
namespace f4m_1425d22f0 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425d22f0(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425d22f0

// @f4 0x1425d2340
namespace f4m_1425d2340 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425d2340(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425d2340

// @f4 0x1425d2390
namespace f4m_1425d2390 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425d2390(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425d2390

// @f4 0x1425d23e0
namespace f4m_1425d23e0 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425d23e0(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425d23e0

// @f4 0x1425d2430
namespace f4m_1425d2430 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425d2430(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425d2430

// @f4 0x1425d2480
namespace f4m_1425d2480 {
// FUN_1425d2480: initialises a unique pointer holder from a pointer and its deleter, asserting
// (and breaking into the debugger when the assert handler asks) that a non-null pointer comes
// with a deleter.

bool FUN_14259b540(const char* a_expression, const char* a_message, const char* a_file, int a_line);

struct UniquePtrHolder
{
    UniquePtrHolder* FUN_1425d2480(void* a_ptr, void* a_deleter);

    void* ptr;
    void* deleter;
};

UniquePtrHolder* UniquePtrHolder::FUN_1425d2480(void* a_ptr, void* a_deleter)
{
    ptr = a_ptr;
    deleter = a_deleter;
    if (a_ptr && !a_deleter &&
        FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer",
                      "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\impl/memory/UniquePtrFactory.h",
                      0x5a)) {
        __debugbreak();
    }
    return this;
}
}   // namespace f4m_1425d2480

// @f4 0x1425d25e0
namespace f4m_1425d25e0 {
struct Base
{
    virtual Base *clone(void *outer);
};
struct FuncBase
{
    char pad0[0x18];
    Base *member;     // +0x18
    ~FuncBase();
};
struct Func : FuncBase
{
    Func(const Func &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone(this);
            else
                member = m->clone(0);
        }
    }
};
struct Holder
{
    Func func;
    void *tail;       // +0x20
    Holder(const Holder &src);
};
Holder::Holder(const Holder &src) : func(src.func), tail(src.tail)
{
}
}   // namespace f4m_1425d25e0

// @f4 0x1425d2640
namespace f4m_1425d2640 {

struct FunctionImpl
{
    virtual FunctionImpl* Clone(void* space);
};

// The stored call; its base is what gets destroyed when a clone throws.
struct FunctionBase
{
    FunctionBase() {}
    ~FunctionBase();

    char space[0x18];
    FunctionImpl* impl;
};

struct Function : FunctionBase
{
    __forceinline Function(const Function& other)
    {
        if (!other.impl)
            impl = 0;
        else if (other.impl == (FunctionImpl*)&other)
            impl = other.impl->Clone(this);
        else
            impl = other.impl->Clone(0);
    }
};

struct Holder
{
    Function function;
    void* tail;

    __forceinline Holder(const Function& aFunction, void* const& aTail) : function(aFunction), tail(aTail) {}
};

// src: reasoned (copy constructor of an object holding a cloned pointer member)
Holder* FUN_1425caa40(Holder* dst, Holder* src)
{
    dst->Holder::Holder(src->function, src->tail);
    return dst;
}

}   // namespace f4m_1425d2640

// @f4 0x1425d2960
namespace f4m_1425d2960 {
struct Base
{
    virtual Base *clone(Base *outer);
};

struct InnerBase
{
    ~InnerBase();

    char pad0[0x18];
    Base *member;     // +0x18
};

struct Inner : InnerBase
{
    __forceinline Inner(const Inner &src)
    {
        Base *m = src.member;
        if (!m)
            member = 0;
        else
        {
            if (m == (Base *)&src)
                member = m->clone((Base *)this);
            else
                member = m->clone(0);
        }
    }
};

struct Outer
{
    __forceinline Outer(const Outer &src) : header(src.header), inner(src.inner) {}

    void *header;     // +0
    Inner inner;      // +8
};

// src: reasoned (copy constructor of a derived object holding a cloned pointer)
Outer *FUN_1425d2960(Outer *dst, Outer *src)
{
    dst->Outer::Outer(*src);
    return dst;
}
}   // namespace f4m_1425d2960

// @f4 0x1425d29c0
namespace f4m_1425d29c0 {
// src: PC_PDB_2019 0x1425d29c0
// BSPlatform/BSCreationClubManager.cpp: copy constructor of the std::function wrapper
// (std::_Callable_obj) around a lambda that captures a pointer and a std::function.

// The wrapped lambda's captures.
struct FUN_1425d29c0_Lambda
{
    void*                 pCapture;  // 0x00
    std::function<void()> callback;  // 0x08
};

// std::_Callable_obj<lambda, 0>
class FUN_1425d29c0
{
public:
    FUN_1425d29c0(FUN_1425d29c0& _Right);

    FUN_1425d29c0_Lambda _Object;
};

FUN_1425d29c0::FUN_1425d29c0(FUN_1425d29c0& _Right)
    : _Object(_Right._Object)
{
}
}   // namespace f4m_1425d29c0

// @f4 0x1425d2b00
namespace f4m_1425d2b00 {

namespace BSPlatform {
enum BNetResult {
    kBNetResult_Ok = 0
};
struct BSCreation;
}

struct CreationCallbackBase {
    CreationCallbackBase() {}
    virtual ~CreationCallbackBase();
};

struct CreationCallbackCapture {
    std::function<void()> callback;
    uint64_t context;

    CreationCallbackCapture(const CreationCallbackCapture& other)
        : callback(other.callback), context(other.context) {}
};

template <class Callable>
struct CallableWrapper {
    Callable obj;
    CallableWrapper(Callable&& val) : obj(std::forward<Callable>(val)) {}
};

// src: PC_PDB_2019 0x1425d2b00
struct FUN_1425d2b00 : public CreationCallbackBase {
    CallableWrapper<CreationCallbackCapture> callee;

    FUN_1425d2b00(CreationCallbackCapture&& val, const void* alloc);
    virtual ~FUN_1425d2b00();
};

FUN_1425d2b00::FUN_1425d2b00(CreationCallbackCapture&& val, const void* alloc)
    : CreationCallbackBase()
    , callee(std::forward<CreationCallbackCapture>(val)) {
    (void)alloc;
}
}   // namespace f4m_1425d2b00

// @f4 0x1425d2d40
namespace f4m_1425d2d40 {
// src: PC_PDB_2019 0x1425d2d40

extern "C" const void* const DAT_143048cb8;

struct _Func_base {
    ~_Func_base();
};

struct Lambda_f0b55f18912cae1fd1caa24112611e2d {
    void* m_this;
    std::function<void(int, unsigned long long, const void*)> m_callback;
};

struct _Func_impl : _Func_base {
    const void* _Vptr;
    Lambda_f0b55f18912cae1fd1caa24112611e2d _Callee;

    _Func_impl(Lambda_f0b55f18912cae1fd1caa24112611e2d&& val, void* alloc);
};

_Func_impl::_Func_impl(Lambda_f0b55f18912cae1fd1caa24112611e2d&& val, void* alloc)
    : _Vptr(&DAT_143048cb8), _Callee(static_cast<Lambda_f0b55f18912cae1fd1caa24112611e2d&&>(val))
{
}
}   // namespace f4m_1425d2d40
