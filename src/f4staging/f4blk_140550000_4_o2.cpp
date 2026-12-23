// src/f4staging/f4blk_140550000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSFixedString.h"
#include <intrin.h>
#include <functional>
#include "MemoryManager.h"
#include <vector>

// @f4 0x140554090
namespace f4m_140554090 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2348;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_de5fa4cfc080620cf719239da513c45b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_de5fa4cf_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2348;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace f4m_140554090

// @f4 0x140554120
namespace f4m_140554120 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142ca2508;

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

// The stored function object: the vtable followed by the lambda's six captures.
struct ScriptArrayCallbackImpl6 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    void* capture5;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_e6a7dd0792c8290a0b473794b0ea4e78>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl6* ThreadScrapFunction_e6a7dd07_Move(const ScriptArrayCallbackImpl6* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl6* copy = static_cast<ScriptArrayCallbackImpl6*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl6*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl6)));
    }
    if (copy) {
        copy->vtable = &DAT_142ca2508;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
        copy->capture5 = impl->capture5;
    }
    return copy;
}
}   // namespace f4m_140554120

// @f4 0x1405541c0
namespace f4m_1405541c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eea0087e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* DAT_142ca2688;   // the _Func_impl vtable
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

struct Lambdaeea0087e
{
};

struct Lambdaeea0087eFuncImpl
{
    template <class Other>
    Lambdaeea0087eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&DAT_142ca2688), callee(func), allocator(al)
    {
    }
    Lambdaeea0087eFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdaeea0087e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaeea0087eFuncImpl* Lambdaeea0087eFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdaeea0087eFuncImpl(callee);
    return static_cast<Lambdaeea0087eFuncImpl*>(where);
}
}   // namespace f4m_1405541c0

// @f4 0x140554230
namespace f4m_140554230 {
// src: PC_PDB_2019 0x140554230

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const void* DAT_142ca23c8;

    void FUN_141b0f450(void* cbuffer, unsigned int* fence);
    void* FUN_141b0e470(void* cbuffer);
    void* FUN_141b13f70(void* heap, size_t size, size_t alignment);
    void* FUN_141b41d70(void* dst, const void* src);
}

struct RefCounted {
    void* vtbl;
    volatile long refCount;
};

struct SetPapyrusVarFunctor {
    RefCounted* ref;
    BSFixedString string;
    void* value;
};

struct SetPapyrusVarFunctorImpl {
    const void* vtbl;
    SetPapyrusVarFunctor functor;
    void* _Move(void* _Where);
};

struct BSTThreadScrapSTLAllocator {
    volatile unsigned int pad;
    BSTThreadScrapSTLAllocator() : pad(0) {}
};

void* SetPapyrusVarFunctorImpl::_Move(void* _Where)
{
    BSTThreadScrapSTLAllocator alloc;
    SetPapyrusVarFunctorImpl* obj = (SetPapyrusVarFunctorImpl*)_Where;
    if (!obj)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = FUN_141b0e470(&DAT_1438cc980);
        obj = (SetPapyrusVarFunctorImpl*)FUN_141b13f70(heap, 0x28, 8);
    }

    if (obj)
    {
        obj->vtbl = &DAT_142ca23c8;

        obj->functor.ref = this->functor.ref;
        if (this->functor.ref)
        {
            _InterlockedIncrement(&this->functor.ref->refCount);
        }

        FUN_141b41d70(&obj->functor.string, &this->functor.string);

        obj->functor.value = this->functor.value;
    }

    return obj;
}
}   // namespace f4m_140554230

// @f4 0x1405542e0
namespace f4m_1405542e0 {
struct FunctionStorage
{
    typedef std::_Get_function_impl<void()>::type::_Ptrt Callable;

    uintptr_t inlineStorage[3];
    Callable* implementation;

    bool IsLocal() const
    {
        return static_cast<const void*>(implementation) == inlineStorage;
    }

    void Clear()
    {
        if (implementation)
        {
            implementation->_Delete_this(!IsLocal());
            implementation = 0;
        }
    }

    void FUN_1405542e0(FunctionStorage&& source);
};

void FunctionStorage::FUN_1405542e0(FunctionStorage&& source)
{
    if (!source.implementation)
        implementation = 0;
    else if (source.IsLocal())
    {
        implementation = source.implementation->_Move(inlineStorage);
        source.Clear();
    }
    else
    {
        implementation = source.implementation;
        source.implementation = 0;
    }
}
}   // namespace f4m_1405542e0

// @f4 0x1405543b0
namespace f4m_1405543b0 {
extern void* DAT_1436f13d0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f13d0.
void* FUN_1405543b0()
{
    return &DAT_1436f13d0;
}
}   // namespace f4m_1405543b0

// @f4 0x1405543c0
namespace f4m_1405543c0 {
extern void* DAT_1436f16e0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f16e0.
void* FUN_1405543c0()
{
    return &DAT_1436f16e0;
}
}   // namespace f4m_1405543c0

// @f4 0x1405543d0
namespace f4m_1405543d0 {
extern void* DAT_1436f1420;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1420.
void* FUN_1405543d0()
{
    return &DAT_1436f1420;
}
}   // namespace f4m_1405543d0

// @f4 0x1405543e0
namespace f4m_1405543e0 {
extern void* DAT_1436f1350;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1350.
void* FUN_1405543e0()
{
    return &DAT_1436f1350;
}
}   // namespace f4m_1405543e0

// @f4 0x1405543f0
namespace f4m_1405543f0 {
extern void* DAT_1436f1720;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1720.
void* FUN_1405543f0()
{
    return &DAT_1436f1720;
}
}   // namespace f4m_1405543f0

// @f4 0x140554400
namespace f4m_140554400 {
extern void* DAT_1436f1760;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1760.
void* FUN_140554400()
{
    return &DAT_1436f1760;
}
}   // namespace f4m_140554400

// @f4 0x140554410
namespace f4m_140554410 {
extern void* DAT_1436f1560;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1560.
void* FUN_140554410()
{
    return &DAT_1436f1560;
}
}   // namespace f4m_140554410

// @f4 0x140554420
namespace f4m_140554420 {
extern void* DAT_1436f1290;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1290.
void* FUN_140554420()
{
    return &DAT_1436f1290;
}
}   // namespace f4m_140554420

// @f4 0x140554430
namespace f4m_140554430 {
extern void* DAT_1436f1620;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1620.
void* FUN_140554430()
{
    return &DAT_1436f1620;
}
}   // namespace f4m_140554430

// @f4 0x140554440
namespace f4m_140554440 {
extern void* DAT_1436f16a0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f16a0.
void* FUN_140554440()
{
    return &DAT_1436f16a0;
}
}   // namespace f4m_140554440

// @f4 0x140554450
namespace f4m_140554450 {
extern void* DAT_1436f1520;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1520.
void* FUN_140554450()
{
    return &DAT_1436f1520;
}
}   // namespace f4m_140554450

// @f4 0x140554460
namespace f4m_140554460 {
extern void* DAT_1436f15e0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f15e0.
void* FUN_140554460()
{
    return &DAT_1436f15e0;
}
}   // namespace f4m_140554460

// @f4 0x140554470
namespace f4m_140554470 {
extern void* DAT_1436f17a0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f17a0.
void* FUN_140554470()
{
    return &DAT_1436f17a0;
}
}   // namespace f4m_140554470

// @f4 0x140554480
namespace f4m_140554480 {
extern void* DAT_1436f15a0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f15a0.
void* FUN_140554480()
{
    return &DAT_1436f15a0;
}
}   // namespace f4m_140554480

// @f4 0x140554490
namespace f4m_140554490 {
extern void* DAT_1436f1460;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1460.
void* FUN_140554490()
{
    return &DAT_1436f1460;
}
}   // namespace f4m_140554490

// @f4 0x1405544a0
namespace f4m_1405544a0 {
extern void* DAT_1436f12d0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f12d0.
void* FUN_1405544a0()
{
    return &DAT_1436f12d0;
}
}   // namespace f4m_1405544a0

// @f4 0x1405544b0
namespace f4m_1405544b0 {
extern void* DAT_1436f17e0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f17e0.
void* FUN_1405544b0()
{
    return &DAT_1436f17e0;
}
}   // namespace f4m_1405544b0

// @f4 0x1405544c0
namespace f4m_1405544c0 {
extern void* DAT_1436f14a0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f14a0.
void* FUN_1405544c0()
{
    return &DAT_1436f14a0;
}
}   // namespace f4m_1405544c0

// @f4 0x1405544d0
namespace f4m_1405544d0 {
extern void* DAT_1436f1310;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1310.
void* FUN_1405544d0()
{
    return &DAT_1436f1310;
}
}   // namespace f4m_1405544d0

// @f4 0x1405544e0
namespace f4m_1405544e0 {
extern void* DAT_1436f14e0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f14e0.
void* FUN_1405544e0()
{
    return &DAT_1436f14e0;
}
}   // namespace f4m_1405544e0

// @f4 0x1405544f0
namespace f4m_1405544f0 {
extern void* DAT_1436f1660;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1660.
void* FUN_1405544f0()
{
    return &DAT_1436f1660;
}
}   // namespace f4m_1405544f0

// @f4 0x140554500
namespace f4m_140554500 {
extern void* DAT_1436f1390;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f1390.
void* FUN_140554500()
{
    return &DAT_1436f1390;
}
}   // namespace f4m_140554500

// @f4 0x140554510
namespace f4m_140554510 {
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
void FUN_140554510(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140554510

// @f4 0x140554540
namespace f4m_140554540 {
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
void FUN_140554540(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140554540

// @f4 0x140554570
namespace f4m_140554570 {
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
void FUN_140554570(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_140554570

// @f4 0x1405545a0
namespace f4m_1405545a0 {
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
void FUN_1405545a0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1405545a0

// @f4 0x1405545d0
namespace f4m_1405545d0 {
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
void FUN_1405545d0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1405545d0

// @f4 0x1405546b0
namespace f4m_1405546b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1405546b0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1405546b0

// @f4 0x140554700
namespace f4m_140554700 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554700(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554700

// @f4 0x140554750
namespace f4m_140554750 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554750(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554750

// @f4 0x1405547a0
namespace f4m_1405547a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1405547a0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1405547a0

// @f4 0x1405547f0
namespace f4m_1405547f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1405547f0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1405547f0

// @f4 0x140554840
namespace f4m_140554840 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554840(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554840

// @f4 0x140554890
namespace f4m_140554890 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554890(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554890

// @f4 0x1405548e0
namespace f4m_1405548e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1405548e0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1405548e0

// @f4 0x140554930
namespace f4m_140554930 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554930(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554930

// @f4 0x140554980
namespace f4m_140554980 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554980(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554980

// @f4 0x1405549d0
namespace f4m_1405549d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1405549d0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1405549d0

// @f4 0x140554a20
namespace f4m_140554a20 {
struct ArrayAllocator;
struct MemoryManager;
struct ScratchHeap;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ScratchHeap* FUN_141b0e470(MemoryManager* manager);
void* FUN_141b13f70(ScratchHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554a20(ArrayAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ScratchHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554a20

// @f4 0x140554a70
namespace f4m_140554a70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554a70(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554a70

// @f4 0x140554ac0
namespace f4m_140554ac0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554ac0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554ac0

// @f4 0x140554b10
namespace f4m_140554b10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554b10(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554b10

// @f4 0x140554b60
namespace f4m_140554b60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554b60(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554b60

// @f4 0x140554bb0
namespace f4m_140554bb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554bb0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 48;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554bb0

// @f4 0x140554c00
namespace f4m_140554c00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554c00(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554c00

// @f4 0x140554c50
namespace f4m_140554c50 {
struct ArrayAllocator;
struct MemoryManager;
struct ScratchHeap;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ScratchHeap* FUN_141b0e470(MemoryManager* manager);
void* FUN_141b13f70(ScratchHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554c50(ArrayAllocator* allocator, size_t count)
{
    const size_t bytes = count * 16;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ScratchHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554c50

// @f4 0x140554ca0
namespace f4m_140554ca0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_140554ca0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_140554ca0

// @f4 0x140554cf0
namespace f4m_140554cf0 {
// FUN_140554cf0: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140554cf0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140554cf0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140554cf0 {
    Item_140554cf0* FUN_140554cf0(size_t a_count);
};

Item_140554cf0* Allocator_140554cf0::FUN_140554cf0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140554cf0) < a_count ||
               (block = HeapAllocate_140554cf0(a_count * sizeof(Item_140554cf0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140554cf0*>(block);
}
}   // namespace f4m_140554cf0

// @f4 0x140554d60
namespace f4m_140554d60 {
// FUN_140554d60: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140554d60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140554d60(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140554d60 {
    Item_140554d60* FUN_140554d60(size_t a_count);
};

Item_140554d60* Allocator_140554d60::FUN_140554d60(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140554d60) < a_count ||
               (block = HeapAllocate_140554d60(a_count * sizeof(Item_140554d60))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140554d60*>(block);
}
}   // namespace f4m_140554d60

// @f4 0x140554ef0
namespace f4m_140554ef0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_140554ef0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_140554ef0

// @f4 0x140554f40
namespace f4m_140554f40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_140554f40(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_140554f40

// @f4 0x140554f90
namespace f4m_140554f90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_140554f90(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_140554f90

// @f4 0x140554fe0
namespace f4m_140554fe0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_140554fe0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_140554fe0
