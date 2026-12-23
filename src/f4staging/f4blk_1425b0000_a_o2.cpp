// src/f4staging/f4blk_1425b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <new>
#include <memory>

// @f4 0x1425ba070
namespace f4m_1425ba070 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void FUN_1425ba070(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_1425ba070

// @f4 0x1425ba0a0
namespace f4m_1425ba0a0 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void FUN_1425ba0a0(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_1425ba0a0

// @f4 0x1425ba0d0
namespace f4m_1425ba0d0 {
// Completion callback (captured state: where to store the status, and two destinations): records the status and,
// on success (0), copies the two returned values with FUN_140044040. Real names unknown.

struct Value1425ba0d0;
void FUN_140044040(Value1425ba0d0* destination, const char* source, size_t length);

struct Callback1425ba0d0
{
    void operator()(const int& status, void* unused, const char* const& first, const char* const& second) const;

    int* result;                  // 00
    Value1425ba0d0* firstOut;     // 08
    Value1425ba0d0* secondOut;    // 10
};

void Callback1425ba0d0::operator()(const int& status, void* unused, const char* const& first,
                                   const char* const& second) const
{
    const char* firstValue = first;
    int code = status;
    const char* secondValue = second;
    *result = code;
    if (code == 0) {
        FUN_140044040(firstOut, firstValue, 0);
        FUN_140044040(secondOut, secondValue, 0);
    }
}
}   // namespace f4m_1425ba0d0

// @f4 0x1425ba1d0
namespace f4m_1425ba1d0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_143046108[];
    void FUN_141b0f450(void* a, void* b);
    void* FUN_141b0efd0(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void FUN_1425ba1d0(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_143046108;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_1425ba1d0

// @f4 0x1425ba260
namespace f4m_1425ba260 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char DAT_1430460c8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager::Allocate / MemoryManager::UpdateInitState
void* FUN_141b0efd0(__int64, int, int, bool);
void FUN_141b0f450(__int64, __int64);

// The bound member call: the wrapped pointer to member, the placeholders the
// call is bound with and the legal document array the manager fills.  // src: PDB 1.10.155
struct BoundLegalDocsCall
{
    __int64 pmfOffset;   // byte offset carried by the pointer to member
    __int64 thisAdjust;  // pointer adjustor of the pointer to member
    __int64 target;      // the wrapped member function
    __int64 pad18;
    __int64 pad20;
    __int64 pad28;
    __int64 documents;   // the bound legal document array
};

// The heap copy of the bound call, behind the functor vftable.  // src: reasoned
struct LegalDocsFunctor
{
    void*   vftable;
    __int64 pmfOffset;
    __int64 thisAdjust;
    __int64 target;
    __int64 pad20;
    __int64 pad28;
    __int64 pad30;
    __int64 documents;
};

// The std::function object: small-object storage, then the implementation.  // src: reasoned
struct LegalDocsFunction
{
    char  storage[0x18];
    void* impl;
};

// Builds the callable object <call> and stores it in the function object.
// src: PDB 1.10.155 - std::_Func_class<...>::_Do_alloc
void FUN_1425ba260(LegalDocsFunction* function, const BoundLegalDocsCall* call)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450((__int64)(void*)DAT_1438cc980, (__int64)(void*)&DAT_1438cce00);

    LegalDocsFunctor* impl = (LegalDocsFunctor*)FUN_141b0efd0((__int64)(void*)DAT_1438cc980, 0x48, 0, false);
    if (!impl)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    impl->vftable = (void*)DAT_1430460c8;
    impl->pmfOffset = call->pmfOffset;
    impl->thisAdjust = call->thisAdjust;
    impl->target = call->target;
    impl->documents = call->documents;
    function->impl = impl;
}
}   // namespace f4m_1425ba260

// @f4 0x1425ba2f0
namespace f4m_1425ba2f0 {
// FUN_1425ba2f0: builds the heap-allocated implementation object of a
// std::function<void(BNetResult, unsigned __int64, BNetResult*)> out of a
// bind object and stores it in the function object's _Impl slot.

extern int DAT_1438cce00;
extern int DAT_1438cc980;
extern void* DAT_143046048;

void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct BoundCall {
    void* function;    // +0x00
    void* object;      // +0x08
    void* reserved10;  // +0x10
    void* reserved18;  // +0x18
    void* argument;    // +0x20
};

struct CallImpl {
    void* vtable;      // +0x00
    void* function;    // +0x08
    void* object;      // +0x10
    void* reserved18;  // +0x18
    void* reserved20;  // +0x20
    void* argument;    // +0x28
    void* allocator;   // +0x30
};

struct FunctionObject {
    void* local00;     // +0x00
    void* local08;     // +0x08
    void* local10;     // +0x10
    void* impl;        // +0x18
};

void FUN_1425ba2f0(FunctionObject* target, BoundCall* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallImpl* impl = (CallImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143046048;
    impl->function = source->function;
    impl->object = source->object;
    impl->argument = source->argument;
    target->impl = impl;
}
}   // namespace f4m_1425ba2f0

// @f4 0x1425ba570
namespace f4m_1425ba570 {
struct MemoryManager;
struct EntitlementList;
struct CallbackOperations;
enum class BNetResult : int32_t;

struct AccountManager {};

typedef void (AccountManager::*EntitlementHandler)(BNetResult, uint64_t, const EntitlementList&,
                                                  BNetResult*, EntitlementList*);

struct EntitlementCallback
{
    EntitlementHandler handler;
    EntitlementList* entitlementOutput;
    BNetResult* resultOutput;
    __declspec(align(8)) std::_Ph<3> entitlements;
    __declspec(align(8)) std::_Ph<2> requestId;
    __declspec(align(8)) std::_Ph<1> result;
    AccountManager* accountManager;

    EntitlementCallback(const EntitlementCallback& source) throw()
        : handler(source.handler), entitlementOutput(source.entitlementOutput),
          resultOutput(source.resultOutput), accountManager(source.accountManager) {}
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const CallbackOperations DAT_143046108;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateCallback(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    if (!memory)
        std::_Xbad_alloc();
    return memory;
}

struct CallbackImplementation
{
    const CallbackOperations* operations;
    EntitlementCallback callback;
    std::allocator<CallbackImplementation> allocator;

    explicit CallbackImplementation(const EntitlementCallback& source) throw()
        : operations(&DAT_143046108), callback(source) {}
};

struct CallbackFunction
{
    void* inlineStorage[3];
    CallbackImplementation* implementation;

    void FUN_1425ba570(const EntitlementCallback& callback);
};

void CallbackFunction::FUN_1425ba570(const EntitlementCallback& callback)
{
    void* memory = AllocateCallback(sizeof(CallbackImplementation));
    implementation = new (memory) CallbackImplementation(callback);
}
}   // namespace f4m_1425ba570

// @f4 0x1425ba600
namespace f4m_1425ba600 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char DAT_1430460c8[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager::Allocate / MemoryManager::UpdateInitState
void* FUN_141b0efd0(__int64, int, int, bool);
void FUN_141b0f450(__int64, __int64);

// The bound member function call: the wrapped pointer to member plus the fixed
// account pointer, followed by the bound placeholders of the call.
struct BoundAccountCall  // src: PDB 1.10.155
{
    __int64 offset;    // byte offset carried by the pointer to member
    __int64 thisAdjust; // pointer adjustor of the pointer to member
    __int64 target;    // the wrapped member function
    __int64 pad18;
    __int64 pad20;
    __int64 pad28;
    __int64 account;   // the fixed account the call is bound to
};

// The heap copy of the bound call, behind the functor vftable.  src: reasoned
struct CallFunctor
{
    void*          vftable;   // identifies the bound-call implementation
    __int64        offset;
    __int64        thisAdjust;
    __int64        target;
    __int64        pad20;
    __int64        pad28;
    __int64        pad30;
    __int64        account;
};

// A std::function whose implementation slot sits after the vftable and the
// small-object storage.
struct FuncClass
{
    char  pad[0x18];
    void* impl;
};

// Builds the callable object <_Val> into the function object.  src: PDB 1.10.155
void FUN_1425ba600(FuncClass* function, const BoundAccountCall* call)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450((__int64)(void*)DAT_1438cc980, (__int64)(void*)&DAT_1438cce00);

    CallFunctor* impl = (CallFunctor*)FUN_141b0efd0((__int64)(void*)DAT_1438cc980, 0x48, 0, false);
    if (!impl)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    impl->vftable = (void*)DAT_1430460c8;
    impl->offset = call->offset;
    impl->thisAdjust = call->thisAdjust;
    impl->target = call->target;
    impl->account = call->account;
    function->impl = impl;
}
}   // namespace f4m_1425ba600

// @f4 0x1425ba690
namespace f4m_1425ba690 {
// FUN_1425ba690: builds the heap-allocated implementation object of a
// std::function<void(BNetResult, unsigned __int64, BNetResult*)> out of a
// bind object and stores it in the function object's _Impl slot.

extern int DAT_1438cce00;
extern int DAT_1438cc980;
extern void* DAT_143046048;

void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct BoundCall {
    void* function;    // +0x00
    void* object;      // +0x08
    void* reserved10;  // +0x10
    void* reserved18;  // +0x18
    void* argument;    // +0x20
};

struct CallImpl {
    void* vtable;      // +0x00
    void* function;    // +0x08
    void* object;      // +0x10
    void* reserved18;  // +0x18
    void* reserved20;  // +0x20
    void* argument;    // +0x28
    void* allocator;   // +0x30
};

struct FunctionObject {
    void* local00;     // +0x00
    void* local08;     // +0x08
    void* local10;     // +0x10
    void* impl;        // +0x18
};

void FUN_1425ba690(FunctionObject* target, BoundCall* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallImpl* impl = (CallImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143046048;
    impl->function = source->function;
    impl->object = source->object;
    impl->argument = source->argument;
    target->impl = impl;
}
}   // namespace f4m_1425ba690

// @f4 0x1425ba7b0
namespace f4m_1425ba7b0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_143046108[];
    void FUN_141b0f450(void* a, void* b);
    void* FUN_141b0efd0(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void FUN_1425ba7b0(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_143046108;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_1425ba7b0

// @f4 0x1425ba840
namespace f4m_1425ba840 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_1430460c8[];
    void FUN_141b0f450(void* a, void* b);
    void* FUN_141b0efd0(void* a, int sz, int b, int c);
}
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Node {
    const void** vptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[2];
    uint64_t unk30;
    uint64_t unk38;
};

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18[2];
    uint64_t unk28;
    uint64_t unk30;
};

struct Host {
    uint64_t unk00[3];
    Node* node;
};

void FUN_1425ba840(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_1430460c8;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_1425ba840

// @f4 0x1425ba8d0
namespace f4m_1425ba8d0 {
struct MemoryManager;
struct EntitlementList;
struct CallbackOperations;
enum class BNetResult : int32_t;

struct AccountManager {};

typedef void (AccountManager::*AccountHandler)(BNetResult, uint64_t, BNetResult*);

struct AccountCallback
{
    AccountHandler handler;
    BNetResult* resultOutput;
    __declspec(align(8)) std::_Ph<2> requestId;
    __declspec(align(8)) std::_Ph<1> result;
    AccountManager* accountManager;

    AccountCallback(const AccountCallback& source) throw()
        : handler(source.handler),
          resultOutput(source.resultOutput), accountManager(source.accountManager) {}
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const CallbackOperations DAT_143046048;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateCallback(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    if (!memory)
        std::_Xbad_alloc();
    return memory;
}

struct CallbackImplementation
{
    const CallbackOperations* operations;
    AccountCallback callback;
    std::allocator<CallbackImplementation> allocator;

    explicit CallbackImplementation(const AccountCallback& source) throw()
        : operations(&DAT_143046048), callback(source) {}
};

struct CallbackFunction
{
    void* inlineStorage[3];
    CallbackImplementation* implementation;

    void FUN_1425ba8d0(const AccountCallback& callback);
};

void CallbackFunction::FUN_1425ba8d0(const AccountCallback& callback)
{
    void* memory = AllocateCallback(sizeof(CallbackImplementation));
    implementation = new (memory) CallbackImplementation(callback);
}
}   // namespace f4m_1425ba8d0

// @f4 0x1425ba960
namespace f4m_1425ba960 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* FUN_1425ba990(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_1425ba960
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_1425ba960::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return FUN_1425ba990(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425ba960

// @f4 0x1425ba990
namespace f4m_1425ba990 {
namespace bnet {
namespace _impl {
template<class T> struct StdAllocator {
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef unsigned __int64 size_type;
    typedef __int64 difference_type;
    template<class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U>&) {}
    T* allocate(unsigned __int64 n) { return (T*)::operator new(n * sizeof(T)); }
    void deallocate(T* p, unsigned __int64) { ::operator delete(p); }
    template<class U, class V> void construct(U* p, V&& v) { ::new((void*)p) U((V&&)v); }
    template<class U> void destroy(U* p) { p->~U(); }
};
}
}
// src: PC_PDB_2019 0x1425ba990
template int* std::_Uninit_move<int*, int*, bnet::_impl::StdAllocator<int>, int>(int*, int*, int*, std::_Wrap_alloc<bnet::_impl::StdAllocator<int> >&, int*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_1425ba990

// @f4 0x1425ba9d0
namespace f4m_1425ba9d0 {
struct NonscalarPtrIteratorTag {};

void* FUN_1425ba990(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1425ba9d0(void* first, void* last, void* dest, void* allocator)
{
    return FUN_1425ba990(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425ba9d0

// @f4 0x1425ba9f0
namespace f4m_1425ba9f0 {
// Selects the scalar (memmove) implementation of the uninitialized move.  // src: PDB 1.10.155
struct ScalarPtrIteratorTag {};

// std::_Uninit_move<int *, int *, bnet::_impl::StdAllocator<int>, int>  // src: PDB 1.10.155
int *FUN_1425ba990(int *first, int *last, int *dest, void *alloc,
    int *valueType, ScalarPtrIteratorTag tag);

// std::_Uninitialized_move<int *, int *, std::_Wrap_alloc<bnet::_impl::StdAllocator<int> > >  // src: PDB 1.10.155
int *FUN_1425ba9f0(int *first, int *last, int *dest, void *alloc)
{
    return FUN_1425ba990(first, last, dest, alloc, nullptr, ScalarPtrIteratorTag());
}
}   // namespace f4m_1425ba9f0
