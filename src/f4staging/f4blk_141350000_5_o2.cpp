// src/f4staging/f4blk_141350000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141355240
namespace f4m_141355240 {
extern char DAT_142d91178;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_141355240(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d91178;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141355240

// @f4 0x141355350
namespace f4m_141355350 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_141355350();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_141355350()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_141355350

// @f4 0x141355390
namespace f4m_141355390 {
struct BSTArray_141355390 {
    BSTArrayBase base;   
};

void FUN_1412e9f50(BSTArray_141355390* array, uint8_t flag);
void FUN_141b10fc0(void* functor);
void FUN_141b11250(BSTArray_141355390* array);

struct BSTArrayHolder_141355390 {
    uint64_t unk00;   
    BSTArray_141355390 array;  
};

void FUN_141355390(BSTArrayHolder_141355390* holder)
{
    BSTArray_141355390* array = &holder->array;
    FUN_1412e9f50(array, 1);
    FUN_141b10fc0((uint8_t*)array + 0x10);
    FUN_141b11250(array);
}
}   // namespace f4m_141355390

// @f4 0x1413553d0
namespace f4m_1413553d0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4edbfa5e {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4edbfa5e* ScalarDeletingDestructor(uint32_t flags);
};

void FUN_141b41e60(void** str);                            // BSFixedString destructor
void FUN_14270a140(CachedErrorMessageImpl_4edbfa5e* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4edbfa5e* CachedErrorMessageImpl_4edbfa5e::ScalarDeletingDestructor(uint32_t flags)
{
    FUN_141b41e60(&message);
    FUN_14270a140(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413553d0

// @f4 0x141355440
namespace f4m_141355440 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141355440(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141355440

// @f4 0x141355490
namespace f4m_141355490 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141355490(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141355490

// @f4 0x1413554e0
namespace f4m_1413554e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141353c00(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1413554e0(void* apArg1, int apArg2)
{
    FUN_141353c00(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413554e0

// @f4 0x141355540
namespace f4m_141355540 {
struct ScriptObject;

void FUN_141354470(ScriptObject* object);

// Initializes the object and returns it.
ScriptObject* FUN_141355540(ScriptObject* object)
{
    FUN_141354470(object);
    return object;
}
}   // namespace f4m_141355540

// @f4 0x141355560
namespace f4m_141355560 {
struct BSFixedString_141355560 {
    const char* data;
    bool operator==(const BSFixedString_141355560& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_141355560 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142d91160[];
    void FUN_142b57d10();
    int atexit(void (*fn)());
    BSFixedString_141355560* FUN_141b41d40(BSFixedString_141355560* self, const char* s);
    void FUN_140550b00(void* buf, const char* fmt, const char* arg);
    BSFixedString_141355560* FUN_141b41e70(BSFixedString_141355560* self, const char* s);
    BSFixedString_141355560* FUN_141b41ed0(BSFixedString_141355560* self, const BSFixedString_141355560& rhs);
}

struct BSStringT_141355560 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_141355560() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_141355560 {
    void* vtbl;
    const char** pStr;
    BSFixedString_141355560 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x141355560
    void GetErrorMsg(BSFixedString_141355560* arMessage) const;
};

void CachedErrorMessageImpl_141355560::GetErrorMsg(BSFixedString_141355560* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_141355560 b;
            FUN_140550b00(&b, DAT_142d91160, s);
            const char* c = b.CStr();
            FUN_141b41e70(const_cast<BSFixedString_141355560*>(&cachedMsg), c);
        }
    }
    FUN_141b41ed0(arMessage, cachedMsg);
}
}   // namespace f4m_141355560

// @f4 0x141355640
namespace f4m_141355640 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d911d8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_54a6f70cd8572b5a19dc8d526b478c14>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_54a6f70c_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d911d8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141355640

// @f4 0x1413556c0
namespace f4m_1413556c0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d91198;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ea9bd934_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d91198;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413556c0

// @f4 0x141355740
namespace f4m_141355740 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_54a6f70c...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda54a6f70cFuncImpl
{
    virtual Lambda54a6f70cFuncImpl* _Copy(void* where) = 0;
    virtual Lambda54a6f70cFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda54a6f70cFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda54a6f70cFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141355740

// @f4 0x1413557a0
namespace f4m_1413557a0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ea9bd934...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaea9bd934FuncImpl
{
    virtual Lambdaea9bd934FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaea9bd934FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaea9bd934FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaea9bd934FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413557a0

// @f4 0x141355800
namespace f4m_141355800 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141354200(void*);

void FUN_141355800(Object* apArg1)
{
    FUN_141354200(&apArg1->m8);
}
}   // namespace f4m_141355800

// @f4 0x141355810
namespace f4m_141355810 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141354080(void*);

void FUN_141355810(Object* apArg1)
{
    FUN_141354080(&apArg1->m8);
}
}   // namespace f4m_141355810

// @f4 0x141355820
namespace f4m_141355820 {
void* FUN_141355820(void* value)
{
    return value;
}
}   // namespace f4m_141355820

// @f4 0x141355830
namespace f4m_141355830 {
void* FUN_141355830(void* value)
{
    return value;
}
}   // namespace f4m_141355830

// @f4 0x141355840
namespace f4m_141355840 {
void* FUN_141355840(void* value)
{
    return value;
}
}   // namespace f4m_141355840

// @f4 0x141355850
namespace f4m_141355850 {
void* FUN_141355850(void* value)
{
    return value;
}
}   // namespace f4m_141355850

// @f4 0x141355860
namespace f4m_141355860 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141355860(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141355860

// @f4 0x141355870
namespace f4m_141355870 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141355870(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141355870

// @f4 0x141355880
namespace f4m_141355880 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d911d8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_54a6f70cd8572b5a19dc8d526b478c14>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_54a6f70c_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d911d8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141355880

// @f4 0x141355900
namespace f4m_141355900 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d91198;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ea9bd934_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d91198;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141355900

// @f4 0x141355980
namespace f4m_141355980 {
// src: reasoned name

extern unsigned char DAT_1438109c0[];

void* FUN_141355980()
{
    return DAT_1438109c0;
}
}   // namespace f4m_141355980

// @f4 0x141355990
namespace f4m_141355990 {
// src: reasoned name

extern unsigned char DAT_143810980[];

void* FUN_141355990()
{
    return DAT_143810980;
}
}   // namespace f4m_141355990

// @f4 0x1413559a0
namespace f4m_1413559a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1413559a0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1413559a0

// @f4 0x1413559f0
namespace f4m_1413559f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1413559f0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1413559f0

// @f4 0x141355a40
namespace f4m_141355a40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141355a40(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141355a40

// @f4 0x141355a90
namespace f4m_141355a90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141355a90(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141355a90

// @f4 0x141355b00
namespace f4m_141355b00 {
// Empty scatter table stored in the callback manager. Only its footprint and the
// fields the constructor clears are needed here.
// src: PDB 1.10.155 BSTScatterTable<unsigned int,BSTSmartPointer<GameScript::SoundMgrInternal::WaitingOnSoundScripts,...>,...>
struct ScatterTable
{
    char gapKernel;                 // 0x20
    unsigned int uiSize;            // 0x24
    unsigned int uiFree;            // 0x28
    unsigned int uiLastFree;        // 0x2c
    void* pTerminator;              // 0x30
    char gapAllocator;              // 0x38
    void* pTable;                   // 0x40
};

namespace GameScript
{

// Script sound callback manager singleton. src: PDB 1.10.155 GameScript::SoundCallbackMgr
struct SoundCallbackMgr
{
    const unsigned char* vftable;   // 0x00
    char gap8[4];                   // 0x08
    volatile BSSpinLock lock;       // 0x0c
    char gap14[0xc];                // 0x14
    ScatterTable waitingSounds;     // 0x20

    SoundCallbackMgr();             // src: PDB 1.10.155 GameScript::SoundCallbackMgr::SoundCallbackMgr
};

// Singleton instance slot. src: PDB 1.10.155 BSTSingletonSDMBase<...>::QInstancePtr::pinstanceS
extern SoundCallbackMgr* DAT_145add0c8;

// Class vftable. src: PDB 1.10.155 GameScript::SoundCallbackMgr::`vftable'
extern const unsigned char DAT_142d91220[];

// Shared empty-table terminator. src: PDB 1.10.155 BSTScatterTableKernel<...>::QTerminatorAddr::deadbeef
extern unsigned char DAT_143810e68[];

SoundCallbackMgr::SoundCallbackMgr()
{
    unsigned __int64* past = (unsigned __int64*)this + 1;
    if (past != nullptr)
        DAT_145add0c8 = (SoundCallbackMgr*)(past - 1);
    else
        DAT_145add0c8 = nullptr;
    vftable = DAT_142d91220;
    lock.owningThread = 0;
    lock.lockCount = 0;
    (void)lock;
    waitingSounds.uiSize = 0;
    waitingSounds.uiFree = 0;
    waitingSounds.pTerminator = DAT_143810e68;
    waitingSounds.uiLastFree = 0;
    waitingSounds.pTable = nullptr;
}

} // namespace GameScript
}   // namespace f4m_141355b00

// @f4 0x141355b60
namespace f4m_141355b60 {
// FUN_141355b60: GameScript::SoundCallbackMgr destructor body: clears the callback table
// (running FUN_141357820 on each entry) and drops the global instance pointer.

namespace GameScript
{
    class SoundCallbackMgr;
}

struct SoundCallbackTable
{
    void FUN_1413568d0(void (*a_callback)(void*), bool a_clear);
};

void FUN_141357820(void* a_entry);

extern GameScript::SoundCallbackMgr* DAT_145add0c8;

namespace GameScript
{
    class SoundCallbackMgr
    {
    public:
        virtual ~SoundCallbackMgr() {}

        void FUN_141355b60();

        unsigned char pad08[0x18];
        SoundCallbackTable callbacks;
    };
}

void GameScript::SoundCallbackMgr::FUN_141355b60()
{
    this->GameScript::SoundCallbackMgr::~SoundCallbackMgr();
    callbacks.FUN_1413568d0(FUN_141357820, true);
    DAT_145add0c8 = 0;
}
}   // namespace f4m_141355b60

// @f4 0x141355e40
namespace f4m_141355e40 {
enum StorageError { Written, NoSpace };
typedef unsigned __int64 StorageSize;
struct ScratchMemory {
  char *memory;
  char *data() const { return memory; }
};
struct StreamBuffer {
  StorageSize capacity;
  ScratchMemory storage;
  char *cursor;
  StorageSize used() const { return cursor - storage.data(); }
  StorageSize remaining() const { return capacity - used(); }
  void rewind() { cursor = storage.data(); }
};
struct BSStorage;
extern StorageError FUN_140466520(BSStorage *, StorageSize);
struct BSStorage {
  virtual ~BSStorage();
  virtual StorageSize getSize() const = 0;
  virtual StorageSize getPosition() const = 0;
  virtual StorageError seek(StorageSize, unsigned) const = 0;
  virtual StorageError read(StorageSize, void *) const = 0;
  virtual StorageError write(StorageSize, const void *) = 0;
  unsigned refs, flags;
  StreamBuffer *buffer;
  bool buffered;
  template <class T> StorageError put(T value) {
    StorageError error;
    if (buffered && buffer) {
      error = FUN_140466520(this, sizeof(T));
      if (error == Written) {
        StreamBuffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = write(sizeof(T), &value);
    }
    return error;
  }
};

struct StoredValue {
  void *header;
  void *payload;
};
struct Entry {
  unsigned key;
  StoredValue *value;
  Entry *next;
};
struct SoundCallbackMgr;
struct Iterator {
  enum Position { First, End };
  Iterator(const SoundCallbackMgr &table, Position position);
  Entry *entry;
  Entry *limit;
  ~Iterator() {}
  bool atOccupiedOrEnd() const { return entry >= limit || entry->next != 0; }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  Iterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  Entry *operator->() const { return entry; }
  bool operator!=(const Iterator &other) const { return entry != other.entry; }
};

struct SoundCallbackMgr {
  void *methods;
  unsigned refs;
  BSSpinLock lock;
  unsigned state;
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
inline Iterator::Iterator(const SoundCallbackMgr &t, Position position)
    : entry(0), limit(0) {
  if (position == First) {
    if (t.entries) {
      limit = t.entries + t.capacity;
      entry = t.entries;
      skip();
    }
  } else {
    entry = t.entries ? t.entries + t.capacity : 0;
    limit = entry;
  }
}

extern void FUN_1400244d0(BSSpinLock *, const char *);
struct ScopedLock {
  BSSpinLock *lock;
  ScopedLock(BSSpinLock &object) : lock(&object) { FUN_1400244d0(lock, 0); }
  void release() {
    if (lock) {
      long n = lock->lockCount;
      long left = n - 1;
      if (!left) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long *)&lock->lockCount, left, n);
      } else
        _InterlockedDecrement((long *)&lock->lockCount);
    }
  }
};
inline StorageError flush(BSStorage *output) {
  StorageError error = Written;
  if (output->buffer->used()) {
    output->buffered = false;
    error =
        output->write(output->buffer->used(), output->buffer->storage.data());
    output->buffered = true;
    output->buffer->rewind();
  }
  return error;
}
extern bool FUN_141358e80(BSStorage *, void *const *);
bool FUN_141355e40(SoundCallbackMgr *table, BSStorage *output) {
  ScopedLock locker(table->lock);
  bool success = output->put(table->capacity - table->freeCount) == Written;
  if (success) {
    bool completed = true;
    Iterator current(*table, Iterator::First);
    Iterator end(*table, Iterator::End);
    enum VisitResult { Stop, Continue };
    VisitResult action = Continue;
    auto reserve = [output](StorageSize count) -> StorageError {
      StorageError error = Written;
      if (output->buffer->remaining() < count) {
        error = flush(output);
        if (error == Written && output->buffer->remaining() < count)
          error = NoSpace;
      }
      return error;
    };
    while (current != end && action == Continue) {

      bool entryWritten;
      if (completed) {
        unsigned value = current->key;
        StorageError error = Written;
        if (output->buffered && output->buffer) {
          error = reserve(sizeof(value));
          if (error == Written) {
            StreamBuffer *active = output->buffer;
            *reinterpret_cast<unsigned *>(active->cursor) = value;
            active->cursor += sizeof(value);
          }
        } else
          error = output->write(sizeof(value), &value);
        entryWritten = error == Written && current->value &&
                       FUN_141358e80(output, &current->value->payload);
      } else
        entryWritten = false;
      completed = entryWritten;
      action = completed ? Continue : Stop;
      ++current;
    }
    success = completed;
  }
  locker.release();
  return success;
}
}   // namespace f4m_141355e40
