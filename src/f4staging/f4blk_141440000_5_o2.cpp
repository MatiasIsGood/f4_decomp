// src/f4staging/f4blk_141440000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141445040
namespace f4m_141445040 {
struct ScriptObject;

struct ScriptVM
{
    virtual void Unk00();
    virtual bool Call(int unk, uint64_t handle);
};

extern ScriptVM* DAT_14671e578;

int FUN_1404de1a0();
ScriptObject** FUN_1426ef0f0(void* a1);
uint64_t FUN_1426ec110(ScriptObject* object);

// Checks a VM flag, then asks the VM to validate the handle of the script object.
bool FUN_141445040(void* a1)
{
    bool result = (FUN_1404de1a0() == 1);
    if (result)
    {
        ScriptObject* object = *FUN_1426ef0f0(a1);
        result = object && DAT_14671e578->Call(0, FUN_1426ec110(object));
    }
    if (!result)
        return false;
    return true;
}
}   // namespace f4m_141445040

// @f4 0x1414450a0
namespace f4m_1414450a0 {
struct ScriptObject;

struct ScriptVM
{
    virtual void Unk00();
    virtual bool Call(int unk, uint64_t handle);
};

extern ScriptVM* DAT_14671e578;

int FUN_1404de1a0();
ScriptObject** FUN_1426ef0f0(void* a1);
uint64_t FUN_1426ec110(ScriptObject* object);

// Checks a VM flag, then asks the VM to validate the handle of the script object.
bool FUN_1414450a0(void* a1)
{
    bool result = (FUN_1404de1a0() == 1);
    if (result)
    {
        ScriptObject* object = *FUN_1426ef0f0(a1);
        result = object && DAT_14671e578->Call(0, FUN_1426ec110(object));
    }
    if (!result)
        return false;
    return true;
}
}   // namespace f4m_1414450a0

// @f4 0x141445100
namespace f4m_141445100 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _141445100_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _141445100_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_141445100(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x40, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141445100

// @f4 0x141445180
namespace f4m_141445180 {
// src: RTTI (GameScript anonymous-namespace DisableFunctor); fields from this function
struct DisableFunctorView_141445180 {
    void* vtable;            // 00
    void* unk08;             // 08
    void* unk10;             // 10
    unsigned int unk18;      // 18
    unsigned char flags;     // 1c
};

// src: RTTI (slot 3 of GameScript's anonymous-namespace DisableFunctor vtable); name unknown. True when bit 0 or bit 2 is set.
bool FUN_141445180(DisableFunctorView_141445180* functor)
{
    return (functor->flags & 1) != 0 || (functor->flags & 4) != 0;
}
}   // namespace f4m_141445180

// @f4 0x1414451a0
namespace f4m_1414451a0 {
// src: RTTI (GameScript anonymous-namespace EnableFunctor); fields from this function
struct EnableFunctorView_1414451a0 {
    void* vtable;            // 00
    void* unk08;             // 08
    void* unk10;             // 10
    void* unk18;             // 18
    unsigned int unk20;      // 20
    unsigned char flags;     // 24
};

// src: RTTI (slot 3 of GameScript's anonymous-namespace EnableFunctor vtable); name unknown. True when bit 0 or bit 2 is set.
bool FUN_1414451a0(EnableFunctorView_1414451a0* functor)
{
    return (functor->flags & 1) != 0 || (functor->flags & 4) != 0;
}
}   // namespace f4m_1414451a0

// @f4 0x1414451c0
namespace f4m_1414451c0 {
struct Record_1414451c0
{
    unsigned __int64 field00, field08, field10;
    unsigned int field18;
    unsigned short field1c;
    unsigned char value;
};

// src: reasoned - reports whether the record byte is zero.
int IsRecordByteZero(const Record_1414451c0* record)
{
    return record->value == 0;
}
}   // namespace f4m_1414451c0

// @f4 0x1414451d0
namespace f4m_1414451d0 {
struct Record_1414451d0
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned char value;
};

// src: reasoned - reports whether the record byte is zero.
int IsRecordByteZero_1414451d0(const Record_1414451d0* record)
{
    return record->value == 0;
}
}   // namespace f4m_1414451d0

// @f4 0x1414451e0
namespace f4m_1414451e0 {
struct Record_1414451e0
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned char value;
};

// src: reasoned - reports whether the record byte is zero.
int IsRecordByteZero_1414451e0(const Record_1414451e0* record)
{
    return record->value == 0;
}
}   // namespace f4m_1414451e0

// @f4 0x1414451f0
namespace f4m_1414451f0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

class Callable_1414451f0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void* Slot02(void* argument);
};

struct Function_1414451f0 {
    char unk00[0x28];
    Callable_1414451f0* impl;  // 28
};

struct Arguments_1414451f0 {
    char unk00[0x18];
    void* value;  // 18
};

// src: reasoned (std::function call operator): calls the held callable with the +0x18 value, or throws bad_function_call. Name unknown.
void* FUN_1414451f0(const Function_1414451f0* function, void* unused, const Arguments_1414451f0* arguments)
{
    Callable_1414451f0* impl = function->impl;
    void* value = arguments->value;
    if (!impl) {
        std::_Xbad_function_call();
    }
    return impl->Slot02(value);
}
}   // namespace f4m_1414451f0

// @f4 0x141445220
namespace f4m_141445220 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0fe8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_08aeb2b67f0f6c76e11e7ebc816b65a5>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_08aeb2b6_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0fe8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445220

// @f4 0x141445320
namespace f4m_141445320 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0f68;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_454aa4e702ce0b6f8956d050711fed66>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_454aa4e7_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0f68;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445320

// @f4 0x1414453a0
namespace f4m_1414453a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0fa8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_95c29fd74c394f17289570afade20edc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_95c29fd7_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0fa8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1414453a0

// @f4 0x141445420
namespace f4m_141445420 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0e68;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ad0c2d3e69eab858a59adca35b18951f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ad0c2d3e_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0e68;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445420

// @f4 0x1414454a0
namespace f4m_1414454a0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db1028;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c385c76f111362317b339a3f01aaffac>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_c385c76f_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db1028;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1414454a0

// @f4 0x141445520
namespace f4m_141445520 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0ee8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_cb557151c02e694f8fbfcbca8873445d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_cb557151_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0ee8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445520

// @f4 0x141445640
namespace f4m_141445640 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_08aeb2b6...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda08aeb2b6FuncImpl
{
    virtual Lambda08aeb2b6FuncImpl* _Copy(void* where) = 0;
    virtual Lambda08aeb2b6FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda08aeb2b6FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda08aeb2b6FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141445640

// @f4 0x1414456a0
namespace f4m_1414456a0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2836ae45...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda2836ae45FuncImpl
{
    virtual Lambda2836ae45FuncImpl* _Copy(void* where) = 0;
    virtual Lambda2836ae45FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2836ae45FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda2836ae45FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1414456a0

// @f4 0x141445700
namespace f4m_141445700 {
struct Callable;
struct CallableDispatch {
    void* callableMethods[5];
    void (*destroy)(Callable*, bool);
};

struct Callable {
    const CallableDispatch* dispatch;
};

struct MemoryManager;
struct ScrapHeap;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager*, int32_t*);
ScrapHeap* FUN_141b0e470(MemoryManager*);
void FUN_141b14580(ScrapHeap*, void*);

void FUN_141445700(Callable* callable, bool releaseStorage)
{
    callable->dispatch->destroy(callable, false);
    if (releaseStorage) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), callable);
    }
}
}   // namespace f4m_141445700

// @f4 0x141445760
namespace f4m_141445760 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_95c29fd7...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda95c29fd7FuncImpl
{
    virtual Lambda95c29fd7FuncImpl* _Copy(void* where) = 0;
    virtual Lambda95c29fd7FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda95c29fd7FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda95c29fd7FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141445760

// @f4 0x1414457c0
namespace f4m_1414457c0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ad0c2d3e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaad0c2d3eFuncImpl
{
    virtual Lambdaad0c2d3eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaad0c2d3eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaad0c2d3eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaad0c2d3eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1414457c0

// @f4 0x141445820
namespace f4m_141445820 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c385c76f...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac385c76fFuncImpl
{
    virtual Lambdac385c76fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac385c76fFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac385c76fFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac385c76fFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141445820

// @f4 0x141445880
namespace f4m_141445880 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_cb557151...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdacb557151FuncImpl
{
    virtual Lambdacb557151FuncImpl* _Copy(void* where) = 0;
    virtual Lambdacb557151FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdacb557151FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdacb557151FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141445880

// @f4 0x1414458e0
namespace f4m_1414458e0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d82ec403...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad82ec403FuncImpl
{
    virtual Lambdad82ec403FuncImpl* _Copy(void* where) = 0;
    virtual Lambdad82ec403FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad82ec403FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdad82ec403FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1414458e0

// @f4 0x141445940
namespace f4m_141445940 {
struct ExtraDataList;

// src: RTTI (std::_Func_impl of a lambda taking ExtraDataList&); the lambda's captures
struct LambdaImpl_141445940 {
    void* vtable;     // 00
    void* capture0;   // 08
    bool capture1;    // 10
};

void FUN_140086740(ExtraDataList* list, void* value, bool flag);

// src: RTTI (slot 2, _Do_call, of a std::_Func_impl<lambda, ..., void, ExtraDataList&>); calls the lambda body.
void FUN_141445940(LambdaImpl_141445940* impl, ExtraDataList* list)
{
    FUN_140086740(list, impl->capture0, impl->capture1);
}
}   // namespace f4m_141445940

// @f4 0x141445960
namespace f4m_141445960 {
void FUN_140089b00(void* target, void* value);
void FUN_1403f71a0(void* object);

// src: reasoned; the lambda captures (a value and a pointer to a held object)
struct Lambda_141445960 {
    void* vtable;     // 00
    void* value;      // 08
    void** held;      // 10
};

// src: reasoned; applies the captured value to the argument, then FUN_1403f71a0 on the held object when set. Name unknown.
void FUN_141445960(const Lambda_141445960* lambda, void* target)
{
    FUN_140089b00(target, lambda->value);
    void* held = *lambda->held;
    if (held) {
        FUN_1403f71a0(held);
    }
}
}   // namespace f4m_141445960

// @f4 0x1414459a0
namespace f4m_1414459a0 {
struct ExtraDataList;

// src: RTTI (std::_Func_impl of a lambda taking ExtraDataList&); the lambda's captures
struct LambdaImpl_1414459a0 {
    void* vtable;     // 00
    void* capture0;   // 08
    bool capture1;    // 10
};

void FUN_140086740(ExtraDataList* list, void* value, bool flag);

// src: RTTI (slot 2, _Do_call, of a second std::_Func_impl<lambda, ..., void, ExtraDataList&>); calls the lambda body.
void FUN_1414459a0(LambdaImpl_1414459a0* impl, ExtraDataList* list)
{
    FUN_140086740(list, impl->capture0, impl->capture1);
}
}   // namespace f4m_1414459a0

// @f4 0x1414459c0
namespace f4m_1414459c0 {
struct ExtraDataList;

// src: RTTI (std::_Func_impl of a lambda taking ExtraDataList&); the lambda's captures
struct LambdaImpl_1414459c0 {
    void* vtable;     // 00
    void* capture0;   // 08
    bool capture1;    // 10
};

void FUN_140086740(ExtraDataList* list, void* value, bool flag);

// src: RTTI (slot 2, _Do_call, of a third std::_Func_impl<lambda, ..., void, ExtraDataList&>); calls the lambda body.
void FUN_1414459c0(LambdaImpl_1414459c0* impl, ExtraDataList* list)
{
    FUN_140086740(list, impl->capture0, impl->capture1);
}
}   // namespace f4m_1414459c0

// @f4 0x1414459e0
namespace f4m_1414459e0 {
struct ExtraDataList;
struct ObjectReference;

struct ExtraDataCopy
{
    const void* dispatch;
    const ExtraDataList* source;
    ObjectReference** owner;

    void FUN_1414459e0(ExtraDataList& destination);
};

void FUN_1400899e0(ExtraDataList* destination, const ExtraDataList* source, bool copyAll);
void FUN_1403f71a0(ObjectReference* owner);

void ExtraDataCopy::FUN_1414459e0(ExtraDataList& destination)
{
    FUN_1400899e0(&destination, source, true);
    ObjectReference* reference = *owner;
    if (reference)
        return FUN_1403f71a0(reference);
}
}   // namespace f4m_1414459e0

// @f4 0x141445a20
namespace f4m_141445a20 {
void *FUN_1400983b0(void *dest, uint32_t size, uint8_t mode);

struct WriterTarget_141445a20
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68(uint32_t flags);
};

struct NativeWriter_141445a20
{
    uint64_t unk00;
    uint8_t mode;
    uint8_t unk09[7];
    WriterTarget_141445a20 **target;
};

void FUN_141445a20(NativeWriter_141445a20 *writer, void *buffer)
{
    FUN_1400983b0(buffer, 0x20, writer->mode);
    WriterTarget_141445a20 *target = *writer->target;
    if (target)
        target->unk68(0x80000000);
}
}   // namespace f4m_141445a20

// @f4 0x141445a70
namespace f4m_141445a70 {
void FUN_1400899e0(void* target, void* value, bool flag);
void FUN_1403f71a0(void* object);

// src: reasoned; the lambda captures (a value and a pointer to a held object)
struct Lambda_141445a70 {
    void* vtable;     // 00
    void* value;      // 08
    void** held;      // 10
};

// src: reasoned; applies the captured value to the argument (flag false), then FUN_1403f71a0 on the held object when set. Name unknown.
void FUN_141445a70(const Lambda_141445a70* lambda, void* target)
{
    FUN_1400899e0(target, lambda->value, false);
    void* held = *lambda->held;
    if (held) {
        FUN_1403f71a0(held);
    }
}
}   // namespace f4m_141445a70

// @f4 0x141445ab0
namespace f4m_141445ab0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141403110(void*);

void FUN_141445ab0(Object* apArg1)
{
    FUN_141403110(&apArg1->m8);
}
}   // namespace f4m_141445ab0

// @f4 0x141445ac0
namespace f4m_141445ac0 {
void* FUN_141445ac0(void* value)
{
    return value;
}
}   // namespace f4m_141445ac0

// @f4 0x141445ad0
namespace f4m_141445ad0 {
void* FUN_141445ad0(void* value)
{
    return value;
}
}   // namespace f4m_141445ad0

// @f4 0x141445ae0
namespace f4m_141445ae0 {
void* FUN_141445ae0(void* value)
{
    return value;
}
}   // namespace f4m_141445ae0

// @f4 0x141445af0
namespace f4m_141445af0 {
void* FUN_141445af0(void* value)
{
    return value;
}
}   // namespace f4m_141445af0

// @f4 0x141445b00
namespace f4m_141445b00 {
void* FUN_141445b00(void* value)
{
    return value;
}
}   // namespace f4m_141445b00

// @f4 0x141445b10
namespace f4m_141445b10 {
void* FUN_141445b10(void* value)
{
    return value;
}
}   // namespace f4m_141445b10

// @f4 0x141445b20
namespace f4m_141445b20 {
void* FUN_141445b20(void* value)
{
    return value;
}
}   // namespace f4m_141445b20

// @f4 0x141445b30
namespace f4m_141445b30 {
void* FUN_141445b30(void* value)
{
    return value;
}
}   // namespace f4m_141445b30

// @f4 0x141445b40
namespace f4m_141445b40 {
void* FUN_141445b40(void* value)
{
    return value;
}
}   // namespace f4m_141445b40

// @f4 0x141445b50
namespace f4m_141445b50 {
void* FUN_141445b50(void* value)
{
    return value;
}
}   // namespace f4m_141445b50

// @f4 0x141445b60
namespace f4m_141445b60 {
void* FUN_141445b60(void* value)
{
    return value;
}
}   // namespace f4m_141445b60

// @f4 0x141445b70
namespace f4m_141445b70 {
void* FUN_141445b70(void* value)
{
    return value;
}
}   // namespace f4m_141445b70

// @f4 0x141445b80
namespace f4m_141445b80 {
void* FUN_141445b80(void* value)
{
    return value;
}
}   // namespace f4m_141445b80

// @f4 0x141445b90
namespace f4m_141445b90 {
void* FUN_141445b90(void* value)
{
    return value;
}
}   // namespace f4m_141445b90

// @f4 0x141445ba0
namespace f4m_141445ba0 {
void* FUN_141445ba0(void* value)
{
    return value;
}
}   // namespace f4m_141445ba0

// @f4 0x141445bb0
namespace f4m_141445bb0 {
void* FUN_141445bb0(void* value)
{
    return value;
}
}   // namespace f4m_141445bb0

// @f4 0x141445bc0
namespace f4m_141445bc0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141445bc0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141445bc0

// @f4 0x141445bd0
namespace f4m_141445bd0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141445bd0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141445bd0

// @f4 0x141445be0
namespace f4m_141445be0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141445be0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141445be0

// @f4 0x141445bf0
namespace f4m_141445bf0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141445bf0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141445bf0

// @f4 0x141445c00
namespace f4m_141445c00 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141445c00(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141445c00

// @f4 0x141445c10
namespace f4m_141445c10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141445c10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141445c10

// @f4 0x141445c20
namespace f4m_141445c20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141445c20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141445c20

// @f4 0x141445c30
namespace f4m_141445c30 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141445c30(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141445c30

// @f4 0x141445c40
namespace f4m_141445c40 {
class NiPointer {
public:
    bool FUN_141445c40();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_141445c40()
{
    return pointer == this;
}
}   // namespace f4m_141445c40

// @f4 0x141445c50
namespace f4m_141445c50 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0fe8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_08aeb2b67f0f6c76e11e7ebc816b65a5>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_08aeb2b6_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0fe8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445c50

// @f4 0x141445cd0
namespace f4m_141445cd0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0f28;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2836ae453004c671939bf2a4b23d7d4b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2836ae45_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0f28;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445cd0

// @f4 0x141445d50
namespace f4m_141445d50 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0f68;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_454aa4e702ce0b6f8956d050711fed66>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_454aa4e7_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0f68;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445d50

// @f4 0x141445dd0
namespace f4m_141445dd0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0fa8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_95c29fd74c394f17289570afade20edc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_95c29fd7_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0fa8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445dd0

// @f4 0x141445e50
namespace f4m_141445e50 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0e68;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ad0c2d3e69eab858a59adca35b18951f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ad0c2d3e_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0e68;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445e50

// @f4 0x141445ed0
namespace f4m_141445ed0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db1028;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c385c76f111362317b339a3f01aaffac>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_c385c76f_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db1028;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445ed0

// @f4 0x141445f50
namespace f4m_141445f50 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db0ee8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_cb557151c02e694f8fbfcbca8873445d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_cb557151_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db0ee8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141445f50
