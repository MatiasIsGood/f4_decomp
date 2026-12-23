// src/f4staging/f4blk_142780000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142788000
namespace f4m_142788000 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14277b160(void*);

void FUN_142788000(Object* apArg1)
{
    FUN_14277b160(&apArg1->m8);
}
}   // namespace f4m_142788000

// @f4 0x142788010
namespace f4m_142788010 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14277c2a0(void*);

void FUN_142788010(Object* apArg1)
{
    FUN_14277c2a0(&apArg1->m8);
}
}   // namespace f4m_142788010

// @f4 0x142788020
namespace f4m_142788020 {
class NiRefObject {
public:
    bool IsNull();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::IsNull()
{
    return reference == 0;
}
}   // namespace f4m_142788020

// @f4 0x142788030
namespace f4m_142788030 {
class NiRefObject {
public:
    bool FUN_142788030();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::FUN_142788030()
{
    return reference == 0;
}
}   // namespace f4m_142788030

// @f4 0x142788040
namespace f4m_142788040 {
// Returns its argument unchanged.
void* FUN_142788040(void* value)
{
    return value;
}
}   // namespace f4m_142788040

// @f4 0x142788050
namespace f4m_142788050 {
// Returns its argument unchanged.
void* FUN_142788050(void* value)
{
    return value;
}
}   // namespace f4m_142788050

// @f4 0x142788060
namespace f4m_142788060 {
// Returns its argument unchanged.
void* FUN_142788060(void* value)
{
    return value;
}
}   // namespace f4m_142788060

// @f4 0x142788070
namespace f4m_142788070 {
// Returns its argument unchanged.
void* FUN_142788070(void* value)
{
    return value;
}
}   // namespace f4m_142788070

// @f4 0x142788080
namespace f4m_142788080 {
// Returns its argument unchanged.
void* FUN_142788080(void* value)
{
    return value;
}
}   // namespace f4m_142788080

// @f4 0x142788090
namespace f4m_142788090 {
// Returns its argument unchanged.
void* FUN_142788090(void* value)
{
    return value;
}
}   // namespace f4m_142788090

// @f4 0x1427880a0
namespace f4m_1427880a0 {
// Returns its argument unchanged.
void* FUN_1427880a0(void* value)
{
    return value;
}
}   // namespace f4m_1427880a0

// @f4 0x1427880b0
namespace f4m_1427880b0 {
// Returns its argument unchanged.
void* FUN_1427880b0(void* value)
{
    return value;
}
}   // namespace f4m_1427880b0

// @f4 0x1427880c0
namespace f4m_1427880c0 {
// Returns its argument unchanged.
void* FUN_1427880c0(void* value)
{
    return value;
}
}   // namespace f4m_1427880c0

// @f4 0x1427880d0
namespace f4m_1427880d0 {
// FUN_1427880d0: hands its argument back unchanged.
void* FUN_1427880d0(void* self)
{
    return self;
}
}   // namespace f4m_1427880d0

// @f4 0x1427880e0
namespace f4m_1427880e0 {
void* FUN_1427880e0(void* self) {
    return self;
}
}   // namespace f4m_1427880e0

// @f4 0x1427880f0
namespace f4m_1427880f0 {
void* FUN_1427880f0(void* self) {
    return self;
}
}   // namespace f4m_1427880f0

// @f4 0x142788100
namespace f4m_142788100 {
void* FUN_142788100(void* self) {
    return self;
}
}   // namespace f4m_142788100

// @f4 0x142788110
namespace f4m_142788110 {
void* FUN_142788110(void* self) {
    return self;
}
}   // namespace f4m_142788110

// @f4 0x142788120
namespace f4m_142788120 {
void* FUN_142788120(void* self) {
    return self;
}
}   // namespace f4m_142788120

// @f4 0x142788130
namespace f4m_142788130 {
void* FUN_142788130(void* self) {
    return self;
}
}   // namespace f4m_142788130

// @f4 0x142788140
namespace f4m_142788140 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142788140(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142788140

// @f4 0x142788150
namespace f4m_142788150 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142788150(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142788150

// @f4 0x142788160
namespace f4m_142788160 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142788160(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142788160

// @f4 0x142788170
namespace f4m_142788170 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142788170(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142788170

// @f4 0x142788180
namespace f4m_142788180 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142788180(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142788180

// @f4 0x142788190
namespace f4m_142788190 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142788190(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142788190

// @f4 0x1427881a0
namespace f4m_1427881a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427881a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427881a0

// @f4 0x1427881b0
namespace f4m_1427881b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427881b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427881b0

// @f4 0x1427881c0
namespace f4m_1427881c0 {
class NiPointer {
public:
    bool FUN_1427881c0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_1427881c0()
{
    return pointer == this;
}
}   // namespace f4m_1427881c0

// @f4 0x1427881d0
namespace f4m_1427881d0 {
class NiPointer {
public:
    bool FUN_1427881d0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_1427881d0()
{
    return pointer == this;
}
}   // namespace f4m_1427881d0

// @f4 0x1427881e0
namespace f4m_1427881e0 {
class NiPointer {
public:
    bool FUN_1427881e0();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_1427881e0()
{
    return pointer == this;
}
}   // namespace f4m_1427881e0

// @f4 0x1427881f0
namespace f4m_1427881f0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081648;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_14bc8f35ebd88d5bb2deba19bd34df54>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_14bc8f35_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_143081648;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_1427881f0

// @f4 0x142788280
namespace f4m_142788280 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081608;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_16114c1d7b79d596669e1fd2b8827eef>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_16114c1d_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_143081608;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_142788280

// @f4 0x142788310
namespace f4m_142788310 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081548;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4651b87c_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_143081548;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_142788310

// @f4 0x142788390
namespace f4m_142788390 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_76127435...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_1430816c8;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda76127435
{
};

struct Lambda76127435FuncImpl
{
    template <class Other>
    Lambda76127435FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_1430816c8), callee(func), allocator(al)
    {
    }
    Lambda76127435FuncImpl* _Move(void* where);

    const void* vftable;
    Lambda76127435 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda76127435FuncImpl* Lambda76127435FuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda76127435FuncImpl(callee);
    return static_cast<Lambda76127435FuncImpl*>(where);
}
}   // namespace f4m_142788390

// @f4 0x142788400
namespace f4m_142788400 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a448cbea...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_1430815c8;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa448cbea
{
};

struct Lambdaa448cbeaFuncImpl
{
    template <class Other>
    Lambdaa448cbeaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_1430815c8), callee(func), allocator(al)
    {
    }
    Lambdaa448cbeaFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdaa448cbea callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaa448cbeaFuncImpl* Lambdaa448cbeaFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdaa448cbeaFuncImpl(callee);
    return static_cast<Lambdaa448cbeaFuncImpl*>(where);
}
}   // namespace f4m_142788400

// @f4 0x142788470
namespace f4m_142788470 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143081688;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b39e63306dfe21c8d851a1aba608fa50>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_b39e6330_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_143081688;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_142788470

// @f4 0x1427884f0
namespace f4m_1427884f0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c295031e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_143081588;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac295031e
{
};

struct Lambdac295031eFuncImpl
{
    template <class Other>
    Lambdac295031eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_143081588), callee(func), allocator(al)
    {
    }
    Lambdac295031eFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdac295031e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdac295031eFuncImpl* Lambdac295031eFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdac295031eFuncImpl(callee);
    return static_cast<Lambdac295031eFuncImpl*>(where);
}
}   // namespace f4m_1427884f0

// @f4 0x142788560
namespace f4m_142788560 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d2f89bfd...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_143081708;   // the _Func_impl vtable
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void* FUN_141b13f70(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad2f89bfd
{
};

struct Lambdad2f89bfdFuncImpl
{
    template <class Other>
    Lambdad2f89bfdFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_143081708), callee(func), allocator(al)
    {
    }
    Lambdad2f89bfdFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdad2f89bfd callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdad2f89bfdFuncImpl* Lambdad2f89bfdFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdad2f89bfdFuncImpl(callee);
    return static_cast<Lambdad2f89bfdFuncImpl*>(where);
}
}   // namespace f4m_142788560

// @f4 0x142788620
namespace f4m_142788620 {
// src: reasoned name

extern unsigned char DAT_1438c03a0[];

void* FUN_142788620()
{
    return DAT_1438c03a0;
}
}   // namespace f4m_142788620

// @f4 0x142788630
namespace f4m_142788630 {
// src: reasoned name

extern unsigned char DAT_1438c0360[];

void* FUN_142788630()
{
    return DAT_1438c0360;
}
}   // namespace f4m_142788630

// @f4 0x142788640
namespace f4m_142788640 {
// src: reasoned name

extern unsigned char DAT_1438c02a0[];

void* FUN_142788640()
{
    return DAT_1438c02a0;
}
}   // namespace f4m_142788640

// @f4 0x142788650
namespace f4m_142788650 {
// src: RTTI - virtual slot 3 of std::_Func_impl, the _Target_type() accessor:
// it returns the type_info of the stored closure type, which is data.
extern "C" char DAT_1438c0420;

void* FUN_142788650()
{
    return &DAT_1438c0420;
}
}   // namespace f4m_142788650

// @f4 0x142788660
namespace f4m_142788660 {
// src: reasoned name

extern unsigned char DAT_1438c0320[];

void* FUN_142788660()
{
    return DAT_1438c0320;
}
}   // namespace f4m_142788660

// @f4 0x142788670
namespace f4m_142788670 {
// src: reasoned name

extern unsigned char DAT_1438c03e0[];

void* FUN_142788670()
{
    return DAT_1438c03e0;
}
}   // namespace f4m_142788670

// @f4 0x142788680
namespace f4m_142788680 {
// src: reasoned name

extern unsigned char DAT_1438c02e0[];

void* FUN_142788680()
{
    return DAT_1438c02e0;
}
}   // namespace f4m_142788680

// @f4 0x142788690
namespace f4m_142788690 {
// src: reasoned name

extern unsigned char DAT_1438c0460[];

void* FUN_142788690()
{
    return DAT_1438c0460;
}
}   // namespace f4m_142788690

// @f4 0x1427886a0
namespace f4m_1427886a0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1427886a0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1427886a0

// @f4 0x1427886d0
namespace f4m_1427886d0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1427886d0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1427886d0

// @f4 0x142788700
namespace f4m_142788700 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_142788700(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_142788700

// @f4 0x142788730
namespace f4m_142788730 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_142788730(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 48;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_142788730

// @f4 0x142788780
namespace f4m_142788780 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_142788780(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_142788780

// @f4 0x1427887d0
namespace f4m_1427887d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1427887d0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1427887d0

// @f4 0x142788820
namespace f4m_142788820 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_142788820(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_142788820

// @f4 0x142788870
namespace f4m_142788870 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_142788870(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_142788870

// @f4 0x1427888c0
namespace f4m_1427888c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1427888c0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1427888c0

// @f4 0x142788910
namespace f4m_142788910 {
struct MemoryManager;
struct ScrapHeap;
struct ScratchAllocator;
struct Entry
{
    void* key;
    void* value;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ScrapHeap* FUN_141b0e470(MemoryManager* manager);
void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, size_t alignment);

void* FUN_142788910(ScratchAllocator*, size_t count)
{
    size_t bytes = count * sizeof(Entry);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), bytes, __alignof(Entry));
}
}   // namespace f4m_142788910

// @f4 0x142788960
namespace f4m_142788960 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_142788960(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_142788960

// @f4 0x1427889b0
namespace f4m_1427889b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_1427889b0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_1427889b0

// @f4 0x142788a00
namespace f4m_142788a00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_142788a00(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_142788a00

// @f4 0x142788a50
namespace f4m_142788a50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_142788a50(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_142788a50

// @f4 0x142788aa0
namespace f4m_142788aa0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_142788aa0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_142788aa0

// @f4 0x142788af0
namespace f4m_142788af0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_142788af0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_142788af0

// @f4 0x142788b40
namespace f4m_142788b40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_142788b40(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_142788b40

// @f4 0x142788b90
namespace f4m_142788b90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_142788b90(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_142788b90

// @f4 0x142788be0
namespace f4m_142788be0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_142788be0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_142788be0

// @f4 0x142788cb0
namespace f4m_142788cb0 {
class BSFixedString;
void FUN_141b41ed0(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string.  src: modding community
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    BSFixedString& operator=(const BSFixedString& other) throw()
    {
        FUN_141b41ed0(this, &other);
        return *this;
    }

    void* data;
};

#pragma pack(push, 4)
// A value that is either a string (types 1, 2 and 8) or a plain 32-bit value (types 0 and 3 to 7).
struct TaggedValue {
    static bool IsString(int32_t type) throw() { return type == 1 || type == 2 || type == 8; }

    BSFixedString& Text() throw() { return *reinterpret_cast<BSFixedString*>(storage); }
    const BSFixedString& Text() const throw() { return *reinterpret_cast<const BSFixedString*>(storage); }
    uint32_t& Raw() throw() { return *reinterpret_cast<uint32_t*>(storage); }
    const uint32_t& Raw() const throw() { return *reinterpret_cast<const uint32_t*>(storage); }

    TaggedValue& FUN_142788cb0(const TaggedValue& other) throw();

    int32_t type;
    uint8_t storage[8];
};
#pragma pack(pop)

// Takes over the other value, ending or starting the string as the old and new types require.
TaggedValue& TaggedValue::FUN_142788cb0(const TaggedValue& other) throw()
{
    int32_t oldType = type;
    type = other.type;
    switch (type) {
    case 1:
    case 2:
    case 8:
        if (IsString(oldType)) {
            Text() = other.Text();
        } else {
            new (&Text()) BSFixedString(other.Text());
        }
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        if (IsString(oldType)) {
            Text().~BSFixedString();
        }
        Raw() = other.Raw();
        break;
    }
    return *this;
}
}   // namespace f4m_142788cb0

// @f4 0x142788d80
namespace f4m_142788d80 {
extern "C" void* DAT_142c18048;

extern "C" void FUN_142788d80(void* a, void* b)
{
    if (b == a) {
        return;
    }
    void* rbx = a;
    uint32_t r8d = *static_cast<uint32_t*>(b);
    uint32_t eax = *static_cast<uint32_t*>(a);
    *static_cast<uint32_t*>(b) = eax;
    *static_cast<uint32_t*>(a) = r8d;
    void* rdi = static_cast<uint8_t*>(b) + 4;
    uint8_t buf[8];
    reinterpret_cast<void(*)(void*, size_t, const void*, size_t)>(DAT_142c18048)(buf, 8, rdi, 8);
    reinterpret_cast<void(*)(void*, size_t, const void*, size_t)>(DAT_142c18048)(rdi, 8, static_cast<uint8_t*>(rbx) + 4, 8);
    reinterpret_cast<void(*)(void*, size_t, const void*, size_t)>(DAT_142c18048)(static_cast<uint8_t*>(rbx) + 4, 8, buf, 8);
}
}   // namespace f4m_142788d80

// @f4 0x142788e00
namespace f4m_142788e00 {
struct Object;

struct Object
{
    int m0; // +0x0
    unsigned char m4; // +0x4
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_142788e00(Object* apArg1, void* apArg2)
{
    if (apArg1->m0 != 1)
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(FUN_142b57d10);
        }
        FUN_141b41ed0(apArg2, DAT_1458d4170);
        return;
    }
    FUN_141b41ed0(apArg2, &apArg1->m4);
}
}   // namespace f4m_142788e00

// @f4 0x142788e70
namespace f4m_142788e70 {
extern "C" void FUN_141b41d40(void* a, void* b);
extern "C" void FUN_142936bcc(void* a);
extern "C" void FUN_141b41ed0(void* a, void* b);
extern "C" int DAT_1458d4178;
extern "C" char DAT_1458d4170;
extern "C" char DAT_142c4bb83;
extern "C" char DAT_142b57d10;

extern "C" void FUN_142788e70(void* self, void* out)
{
    if (*reinterpret_cast<int*>(self) != 2) {
        int flags = DAT_1458d4178;
        if ((flags & 1) == 0) {
            DAT_1458d4178 = flags | 1;
            FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
        FUN_141b41ed0(out, &DAT_1458d4170);
    } else {
        FUN_141b41ed0(out, reinterpret_cast<char*>(self) + 4);
    }
}
}   // namespace f4m_142788e70

// @f4 0x142788ee0
namespace f4m_142788ee0 {
struct Object;

struct Object
{
    int m0; // +0x0
    unsigned char m4; // +0x4
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
void FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_142788ee0(Object* apArg1, void* apArg2)
{
    if (apArg1->m0 != 8)
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(FUN_142b57d10);
        }
        FUN_141b41ed0(apArg2, DAT_1458d4170);
        return;
    }
    FUN_141b41ed0(apArg2, &apArg1->m4);
}
}   // namespace f4m_142788ee0

// @f4 0x142788f50
namespace f4m_142788f50 {
struct Variant_142788f50 {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// The value when the variant holds type 3, otherwise 0.
void FUN_142788f50(const Variant_142788f50* variant, uint32_t* result)
{
    if (variant->type != 3) {
        *result = 0;
    } else {
        *result = variant->value;
    }
}
}   // namespace f4m_142788f50

// @f4 0x142788f70
namespace f4m_142788f70 {
struct Variant_142788f70 {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// The value when the variant holds type 4, otherwise 0.
void FUN_142788f70(const Variant_142788f70* variant, uint32_t* result)
{
    if (variant->type != 4) {
        *result = 0;
    } else {
        *result = variant->value;
    }
}
}   // namespace f4m_142788f70

// @f4 0x142788f90
namespace f4m_142788f90 {
struct Variant_142788f90 {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// True when the variant holds type 5 with a non-zero value.
void FUN_142788f90(const Variant_142788f90* variant, bool* result)
{
    if (variant->type == 5 && variant->value) {
        *result = true;
        return;
    }
    *result = false;
}
}   // namespace f4m_142788f90

// @f4 0x142788fb0
namespace f4m_142788fb0 {
struct Variant_142788fb0 {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// The value when the variant holds type 6, otherwise -1.
void FUN_142788fb0(const Variant_142788fb0* variant, uint32_t* result)
{
    if (variant->type == 6) {
        *result = variant->value;
        return;
    }
    *result = 0xFFFFFFFF;
}
}   // namespace f4m_142788fb0

// @f4 0x142788fd0
namespace f4m_142788fd0 {
struct Variant_142788fd0 {
    uint32_t type;   // 00
    uint32_t value;  // 04
};

// The value when the variant holds type 7, otherwise -1.
void FUN_142788fd0(const Variant_142788fd0* variant, uint32_t* result)
{
    if (variant->type == 7) {
        *result = variant->value;
        return;
    }
    *result = 0xFFFFFFFF;
}
}   // namespace f4m_142788fd0

// @f4 0x142788ff0
namespace f4m_142788ff0 {
struct Value_142788ff0 {
    uint32_t type;   // 00
    uint32_t data;   // 04
    uint32_t extra;  // 08
};
void FUN_141b41ed0(void* data);

// Initializes to type 1 and runs FUN_141b41ed0 on the payload.
Value_142788ff0* FUN_142788ff0(Value_142788ff0* value)
{
    uint32_t* data = &value->data;
    *reinterpret_cast<uint64_t*>(data) = 0;
    *data = 0;
    value->type = 1;
    FUN_141b41ed0(data);
    return value;
}
}   // namespace f4m_142788ff0
