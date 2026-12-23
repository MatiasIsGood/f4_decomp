// src/f4staging/f4blk_1425c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <atomic>
#include "BSTArray.h"
#include <cstring>

// @f4 0x1425cb0a0
namespace f4m_1425cb0a0 {
extern char DAT_143048af8[];

struct Lambda {
    void* capture;
};

struct FuncImpl {
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

FuncImpl* FUN_1425cb0a0(FuncImpl* obj, Lambda* src)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = DAT_143048af8;
            obj->capture = src->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace f4m_1425cb0a0

// @f4 0x1425cb100
namespace f4m_1425cb100 {
extern char DAT_1430489f8[];

struct Lambda
{
    void* capture;
};

struct FuncImpl
{
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

// src: PC_PDB_2019 0x1425cb100
FuncImpl* FUN_1425cb100(FuncImpl* obj, Lambda* src)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = DAT_1430489f8;
            obj->capture = src->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace f4m_1425cb100

// @f4 0x1425cb140
namespace f4m_1425cb140 {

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

// src: reasoned (copy constructor of an object holding a cloned pointer)
Holder* FUN_1425cb140(Holder* dst, Holder* src)
{
    dst->Holder::Holder(src->function, src->tail);
    return dst;
}

}   // namespace f4m_1425cb140

// @f4 0x1425cb1a0
namespace f4m_1425cb1a0 {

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

}   // namespace f4m_1425cb1a0

// @f4 0x1425cb200
namespace f4m_1425cb200 {
extern void FUN_1425ceec0(void*, void*, void*);

struct FunctionBase {
    int64_t state;
    ~FunctionBase() { state = 0; }
};

struct FUN_1425cb200 : FunctionBase {
    FUN_1425cb200(void*& callable);
};

FUN_1425cb200::FUN_1425cb200(void*& callable)
{
    int64_t status;
    FUN_1425ceec0(this, &callable, &status);
}
}   // namespace f4m_1425cb200

// @f4 0x1425cb270
namespace f4m_1425cb270 {
// src: PC_PDB_2019 0x1425cb270
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* cbuffer, uint32_t* fence);
void* FUN_141b0efd0(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048bb8[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { ~FuncBase(); uint8_t pad[0x18]; FuncImpl* impl; };
struct Func : FuncBase { __forceinline Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048bb8;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}

Func* Construct(Func* self, const void* lambda) {
    self->Func::Func(lambda);
    return self;
}
}   // namespace f4m_1425cb270

// @f4 0x1425cb340
namespace f4m_1425cb340 {
// src: PC_PDB_2019 0x1425cb340
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* cbuffer, uint32_t* fence);
extern "C" void* FUN_141b0efd0(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048c38[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048c38;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cb340

// @f4 0x1425cb410
namespace f4m_1425cb410 {
// src: PC_PDB_2019 0x1425cb410
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* cbuffer, uint32_t* fence);
extern "C" void* FUN_141b0efd0(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048b78[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048b78;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cb410

// @f4 0x1425cb4e0
namespace f4m_1425cb4e0 {
// src: PC_PDB_2019 0x1425cb4e0
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* cbuffer, uint32_t* fence);
extern "C" void* FUN_141b0efd0(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048d38[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048d38;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cb4e0

// @f4 0x1425cb590
namespace f4m_1425cb590 {

extern char DAT_143048a38[]; // the table of the stored call

// A std::function whose target fits in its own buffer.
struct FuncTarget {
    const void* vtable;
    void* capture;

    FuncTarget(void* const& apCapture) : vtable(DAT_143048a38), capture(apCapture) {}
};

struct FuncBase {
    static FuncTarget* AllocateLarge(size_t aSize);
    ~FuncBase();

    char space[0x18];
    FuncTarget* self;
};

struct FuncImpl : FuncBase {
    __forceinline FuncImpl(void* const& apCapture)
    {
        if (sizeof(FuncTarget) <= sizeof(space))
            self = ::new (static_cast<void*>(space)) FuncTarget(apCapture);
        else
            self = AllocateLarge(sizeof(FuncTarget));
    }
};

FuncImpl* FUN_1425cb590(FuncImpl* obj, void* src)
{
    obj->FuncImpl::FuncImpl(*(void**)src);
    return obj;
}

}   // namespace f4m_1425cb590

// @f4 0x1425cb610
namespace f4m_1425cb610 {
// src: PC_PDB_2019 0x1425cb610
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* cbuffer, uint32_t* fence);
extern "C" void* FUN_141b0efd0(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048b38[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048b38;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cb610

// @f4 0x1425cb6c0
namespace f4m_1425cb6c0 {

extern char DAT_143048ab8[]; // the table of the stored call

// A std::function whose target fits in its own buffer.
struct FuncTarget {
    const void* vtable;
    void* capture;

    FuncTarget(void* const& apCapture) : vtable(DAT_143048ab8), capture(apCapture) {}
};

struct FuncBase {
    static FuncTarget* AllocateLarge(size_t aSize);
    ~FuncBase();

    char space[0x18];
    FuncTarget* self;
};

struct FuncImpl : FuncBase {
    __forceinline FuncImpl(void* const& apCapture)
    {
        if (sizeof(FuncTarget) <= sizeof(space))
            self = ::new (static_cast<void*>(space)) FuncTarget(apCapture);
        else
            self = AllocateLarge(sizeof(FuncTarget));
    }
};

FuncImpl* FUN_1425cb6c0(FuncImpl* obj, void* src)
{
    obj->FuncImpl::FuncImpl(*(void**)src);
    return obj;
}

}   // namespace f4m_1425cb6c0

// @f4 0x1425cb720
namespace f4m_1425cb720 {

extern char DAT_143048a78[]; // the table of the stored call

// A std::function whose target fits in its own buffer.
struct FuncTarget {
    const void* vtable;
    void* capture;

    FuncTarget(void* const& apCapture) : vtable(DAT_143048a78), capture(apCapture) {}
};

struct FuncBase {
    static FuncTarget* AllocateLarge(size_t aSize);
    ~FuncBase();

    char space[0x18];
    FuncTarget* self;
};

struct FuncImpl : FuncBase {
    __forceinline FuncImpl(void* const& apCapture)
    {
        if (sizeof(FuncTarget) <= sizeof(space))
            self = ::new (static_cast<void*>(space)) FuncTarget(apCapture);
        else
            self = AllocateLarge(sizeof(FuncTarget));
    }
};

FuncImpl* FUN_1425cb720(FuncImpl* obj, void* src)
{
    obj->FuncImpl::FuncImpl(*(void**)src);
    return obj;
}

}   // namespace f4m_1425cb720

// @f4 0x1425cb780
namespace f4m_1425cb780 {
extern char DAT_143048978[];

struct Lambda {
    void* capture;
};

struct FuncImpl {
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

FuncImpl* FUN_1425cb780(FuncImpl* obj, Lambda* src)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = DAT_143048978;
            obj->capture = src->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace f4m_1425cb780

// @f4 0x1425cb7e0
namespace f4m_1425cb7e0 {
extern char DAT_143048d78[];

struct Lambda
{
    void* capture;
};

struct FuncImpl
{
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

// src: PC_PDB_2019 0x1425cb7e0
FuncImpl* FUN_1425cb7e0(FuncImpl* obj, Lambda* src)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = DAT_143048d78;
            obj->capture = src->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace f4m_1425cb7e0

// @f4 0x1425cb840
namespace f4m_1425cb840 {
extern char DAT_143048db8[];

struct Lambda {
    void* capture;
};

struct FuncImpl {
    void* vtable;
    void* capture;
    char pad[8];
    void* self;
};

FuncImpl* FUN_1425cb840(FuncImpl* obj, Lambda* src)
{
    try
    {
        FuncImpl* impl;
        if (obj)
        {
            obj->vtable = DAT_143048db8;
            obj->capture = src->capture;
            impl = obj;
        }
        else
        {
            impl = 0;
        }
        obj->self = impl;
        return obj;
    }
    catch (...)
    {
        __assume(0);
    }
}
}   // namespace f4m_1425cb840

// @f4 0x1425cb8c0
namespace f4m_1425cb8c0 {
// src: PC_PDB_2019 0x1425cb8c0
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* cbuffer, uint32_t* fence);
extern "C" void* FUN_141b0efd0(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048bf8[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048bf8;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cb8c0

// @f4 0x1425cb990
namespace f4m_1425cb990 {
// src: PC_PDB_2019 0x1425cb990
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* cbuffer, uint32_t* fence);
extern "C" void* FUN_141b0efd0(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048df8[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048df8;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cb990

// @f4 0x1425cba60
namespace f4m_1425cba60 {
// src: PC_PDB_2019 0x1425cba60
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* cbuffer, uint32_t* fence);
extern "C" void* FUN_141b0efd0(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_1430489b8[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_1430489b8;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cba60

// @f4 0x1425cbaf0
namespace f4m_1425cbaf0 {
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
Outer *FUN_1425cac00(Outer *dst, Outer *src)
{
    dst->Outer::Outer(*src);
    return dst;
}
}   // namespace f4m_1425cbaf0

// @f4 0x1425cbb50
namespace f4m_1425cbb50 {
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
Outer *FUN_1425cbb50(Outer *dst, Outer *src)
{
    dst->Outer::Outer(*src);
    return dst;
}
}   // namespace f4m_1425cbb50

// @f4 0x1425cbbb0
namespace f4m_1425cbbb0 {
extern void FUN_1425cf4b0(void*, void*, void*);

struct FunctionBase {
    int64_t state;
    ~FunctionBase() { state = 0; }
};

struct FUN_1425cbbb0 : FunctionBase {
    FUN_1425cbbb0(void*& callable);
};

FUN_1425cbbb0::FUN_1425cbbb0(void*& callable)
{
    int64_t status;
    FUN_1425cf4b0(this, &callable, &status);
}
}   // namespace f4m_1425cbbb0

// @f4 0x1425cbc20
namespace f4m_1425cbc20 {
// src: PC_PDB_2019 0x1425cbc20
namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern "C" void FUN_141b0f450(void* cbuffer, uint32_t* fence);
extern "C" void* FUN_141b0efd0(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143048c78[];
struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { uint8_t pad[0x18]; FuncImpl* impl; ~FuncBase(); };
struct Func : FuncBase { Func(const void* lambda); };
Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143048c78;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}
}   // namespace f4m_1425cbc20

// @f4 0x1425cbe50
namespace f4m_1425cbe50 {
extern "C" void* FUN_142596590(void* self);

struct FUN_1425cbe50_Struct {
    uint8_t unk00;
    uint8_t unk01;
};

extern "C" FUN_1425cbe50_Struct* FUN_1425cbe50(FUN_1425cbe50_Struct* self, uint8_t* src)
{
    if (self->unk01 != 0) {
        uint8_t* p = static_cast<uint8_t*>(FUN_142596590(self));
        *p = *src;
    } else {
        uint8_t v = *src;
        self->unk00 = v;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->unk01 = 1;
    }
    return self;
}
}   // namespace f4m_1425cbe50

// @f4 0x1425cbea0
namespace f4m_1425cbea0 {
// Reasoned: an optional byte (value, then an "engaged" flag).
struct FUN_1425cbea0_OptionalByte
{
    uint8_t* FUN_142596590(); // the stored value
    FUN_1425cbea0_OptionalByte* FUN_1425cbea0(const uint8_t& value);

    uint8_t value;   // 0x00
    bool    engaged; // 0x01
};

// Assignment from a value.
FUN_1425cbea0_OptionalByte* FUN_1425cbea0_OptionalByte::FUN_1425cbea0(const uint8_t& v)
{
    if (engaged)
        *FUN_142596590() = v;
    else
    {
        new (&value) uint8_t(v);
        engaged = true;
    }
    return this;
}
}   // namespace f4m_1425cbea0

// @f4 0x1425cbf80
namespace f4m_1425cbf80 {
struct BSString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad;

    const char* c_str() const {
        return pString ? pString : "";
    }
};

namespace BSTArrayInternal {
void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t auiSize);
}

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) {
        return static_cast<T*>(this->data)[index];
    }

    void Swap(uint32_t a, uint32_t b) {
        char temp[sizeof(T)];
        BSTArrayInternal::SwapElements(&(*this)[a], &(*this)[b], temp, sizeof(T));
    }
};

struct CompareStrings {
    bool operator()(const BSString& a, const BSString& b) const {
        return std::strcmp(a.c_str(), b.c_str()) > 0;
    }
};

uint32_t FUN_1425cbf80(BSTArray<BSString>& arArray, const CompareStrings& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex) {
    uint32_t iLeft = aiLowIndex;
    uint32_t iRight = aiHighIndex;
    BSString* pPivot = &arArray[aiLowIndex];
    while (iLeft < iRight) {
        while (iLeft < iRight && arFunctor(arArray[iRight], *pPivot)) {
            --iRight;
        }
        while (iLeft < iRight && !arFunctor(arArray[iLeft], *pPivot)) {
            ++iLeft;
        }
        if (iLeft < iRight) {
            arArray.Swap(iLeft, iRight);
        }
    }
    arArray.Swap(aiLowIndex, iRight);
    return iRight;
}
}   // namespace f4m_1425cbf80
