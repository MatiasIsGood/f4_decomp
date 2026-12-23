// src/f4staging/f4blk_142580000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <memory>
#include <string.h>

// @f4 0x1425890c0
namespace f4m_1425890c0 {
// Stand-ins for the game's globals and helpers.
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void FUN_141b0f450(void* target, void* guard);
extern void* FUN_141b0efd0(void* allocator, uint64_t size, int flags, int extra);
extern "C" __declspec(dllimport) __declspec(noreturn) void DAT_142c17848(void);
extern void* DAT_14303bb38;

// A heap-allocated callable wrapper: vtable pointer followed by the stored callable.
struct FuncImpl {
    void* vtable;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t f38;
};

// The callable object whose selected fields are copied into the wrapper.
struct Callable {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t f30;
};

struct CallbackOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImpl* callback;
};

void FUN_1425890c0(CallbackOwner* owner, Callable* callable)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FuncImpl* impl = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x48, 0, 0);
    if (!impl)
        DAT_142c17848();

    impl->vtable = &DAT_14303bb38;
    impl->f08 = callable->f00;
    impl->f10 = callable->f08;
    impl->f18 = callable->f10;
    impl->f38 = callable->f30;

    owner->callback = impl;
}
}   // namespace f4m_1425890c0

// @f4 0x142589150
namespace f4m_142589150 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303baf8[];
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

void FUN_142589150(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303baf8;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_142589150

// @f4 0x1425891e0
namespace f4m_1425891e0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303ba78[];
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

void FUN_1425891e0(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303ba78;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_1425891e0

// @f4 0x142589270
namespace f4m_142589270 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern const unsigned char DAT_14303ba38[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager::Allocate / MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* FUN_141b0efd0(__int64, int, int, bool);
void FUN_141b0f450(__int64, __int64);

// The bound member call arguments.  // src: PDB 1.10.155
struct BoundModCall
{
    __int64 pmfOffset;
    __int64 thisAdjust;
    __int64 pad10;
    __int64 pad18;
    __int64 callback;
    __int64 pad28;
};

// The heap copy of the bound call, behind the functor vftable.  // src: reasoned
struct ModFunctor
{
    void*   vftable;
    __int64 pmfOffset;
    __int64 thisAdjust;
    __int64 pad20;
    __int64 pad28;
    __int64 callback;
};

// The std::function object.  // src: reasoned
struct ModFunction
{
    char  storage[0x18];
    void* impl;
};

// Builds the callable object and stores it in the function object.
// std::_Func_class<...>::_Do_alloc  // src: PDB 1.10.155
void FUN_142589270(ModFunction* function, const BoundModCall* call)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450((__int64)(void*)DAT_1438cc980, (__int64)(void*)&DAT_1438cce00);

    ModFunctor* impl = (ModFunctor*)FUN_141b0efd0((__int64)(void*)DAT_1438cc980, 0x38, 0, false);
    if (!impl)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    impl->vftable = (void*)DAT_14303ba38;
    impl->pmfOffset = call->pmfOffset;
    impl->thisAdjust = call->thisAdjust;
    impl->callback = call->callback;
    function->impl = impl;
}
}   // namespace f4m_142589270

// @f4 0x142589300
namespace f4m_142589300 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern const void* const DAT_14303bab8;
void FUN_141b0f450(void* heap, uint32_t* initFlag);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

class BSModsManager;

// std::bind(&BSModsManager::callback, manager, _1, _2, _3, result) as laid out in memory.
struct ModsManagerResultBind {
    void* memberFunction;
    BSModsManager* manager;
    void* placeholders[3];
    void* result;
    void* tail;
};

// The heap-allocated holder std::function keeps for that bind expression.
struct ModsManagerResultBindImpl {
    const void* vtable;
    ModsManagerResultBind bind;
};

struct ModsManagerResultFunction {
    char storage[0x18];
    ModsManagerResultBindImpl* impl;
};

// src: RTTI (std::function<void(BSPlatform::BNetResult, unsigned __int64, const char*)> holding a
// std::bind of a BSModsManager member): stores a heap copy of the bind expression in the function object.
void FUN_142589300(ModsManagerResultFunction* function, const ModsManagerResultBind* bind)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ModsManagerResultBindImpl* impl =
        static_cast<ModsManagerResultBindImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(ModsManagerResultBindImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_14303bab8;
    impl->bind.memberFunction = bind->memberFunction;
    impl->bind.manager = bind->manager;
    impl->bind.result = bind->result;
    function->impl = impl;
}
}   // namespace f4m_142589300

// @f4 0x142589390
namespace f4m_142589390 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303b9f8[];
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

void FUN_142589390(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303b9f8;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_142589390

// @f4 0x142589680
namespace f4m_142589680 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_142589680 {
    void* ptr00;
    void* ptr08;
    void* ptr10;
};

extern "C" void FUN_142589680(void* a, void* b, Cls_142589680* self)
{
    if (self == nullptr) {
        return;
    }
    if (self->ptr00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->ptr00);
        self->ptr00 = nullptr;
        self->ptr08 = nullptr;
        self->ptr10 = nullptr;
    }
}
}   // namespace f4m_142589680

// @f4 0x1425896c0
namespace f4m_1425896c0 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_1425896c0 {
    void* ptr00;
    void* ptr08;
    void* ptr10;
};

extern "C" void FUN_1425896c0(void* a, void* b, Cls_1425896c0* self)
{
    if (self == nullptr) {
        return;
    }
    if (self->ptr00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->ptr00);
        self->ptr00 = nullptr;
        self->ptr08 = nullptr;
        self->ptr10 = nullptr;
    }
}
}   // namespace f4m_1425896c0

// @f4 0x142589710
namespace f4m_142589710 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_1425896c0 {
    void* ptr00;
    void* ptr08;
    void* ptr10;
};

extern "C" void FUN_142589710(void* a, void* b, Cls_1425896c0* self)
{
    if (self == nullptr) {
        return;
    }
    if (self->ptr00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->ptr00);
        self->ptr00 = nullptr;
        self->ptr08 = nullptr;
        self->ptr10 = nullptr;
    }
}
}   // namespace f4m_142589710

// @f4 0x142589750
namespace f4m_142589750 {
// src: PC_PDB_2019 0x142589750

namespace bnet {
namespace _impl {

// The game's stateless allocator.
template <class T>
class StdAllocator
{
public:
    typedef T value_type;

    // Constructing through the allocator is a placement new of the value.
    template <class U, class V>
    static void construct(U *apPtr, V &&arValue)
    {
        ::new (static_cast<void *>(apPtr)) U(std::forward<V>(arValue));
    }
};

namespace _detail {

// The storage-and-algorithm part of the fixed-capacity string (96 bytes).
template <class T, int N, int A, int B, class TAlloc>
class FixedString
{
public:
    FixedString(FixedString &&arOther);

private:
    unsigned char mBytes[96];
};

} // namespace _detail

template <int N, int A, int B, class TAlloc>
class FixedString : public _detail::FixedString<char, N, A, B, TAlloc>
{
public:
    FixedString(FixedString &&arOther)
        : _detail::FixedString<char, N, A, B, TAlloc>(
              static_cast<_detail::FixedString<char, N, A, B, TAlloc> &&>(arOther))
    {
    }
};

} // namespace _impl
} // namespace bnet

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > FixedString64;
typedef bnet::_impl::StdAllocator<FixedString64> FixedString64Alloc;

// Constructs one value in place with the allocator's own construct.
template <class TAlloc, class T>
static void ConstructOne(int aiFormal, TAlloc &arAlloc, T *apPtr, T &&arValue)
{
    std::_Alloc_construct::_Fn(aiFormal, arAlloc, apPtr, std::forward<T>(arValue));
}

template void ConstructOne<FixedString64Alloc, FixedString64>(
    int, FixedString64Alloc &, FixedString64 *, FixedString64 &&);
}   // namespace f4m_142589750

// @f4 0x142589780
namespace f4m_142589780 {
namespace std
{
    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };
}

extern void (*DAT_1465a34c0)(void* storage);

struct BufferRange : std::_Container_base0
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* allocationEnd;

    void Release()
    {
        if (begin)
        {
            _Orphan_all();
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            allocationEnd = 0;
        }
    }
};

struct CallbackContext;
struct Event;

void FUN_142589780(CallbackContext* context, const Event* event, BufferRange* buffer)
{
    if (buffer)
        buffer->Release();
}
}   // namespace f4m_142589780

// @f4 0x142589810
namespace f4m_142589810 {
// src: reasoned - VC11 std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform>>::_Insert(where, first, last, forward_iterator_tag)
enum Platform { };                        // src: reasoned (bnet::Platform, 4-byte enum)
struct PlatformAlloc { };                 // src: reasoned (stateless StdAllocator)
struct ScalarPtrTag { };                  // src: reasoned
inline ScalarPtrTag PtrCat(Platform*&, Platform*&) { ScalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
struct PlatformIter { Platform* ptr; };   // src: reasoned (vector iterator)
namespace std { struct _Container_base0 { __declspec(dllimport) void _Orphan_all(); }; __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }
struct PlatformVector : std::_Container_base0 { Platform* first; Platform* last; Platform* end; };
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);
Platform* FUN_14258a840(Platform* first, Platform* last, Platform* dest, PlatformAlloc& al, Platform* valType, ScalarPtrTag tag);
Platform* FUN_14258a6a0(Platform* first, Platform* last, Platform* dest, PlatformAlloc& al, ScalarPtrTag tag);
void FUN_14258a4b0(Platform* first, Platform* mid, Platform* last, long long* dist, Platform* valType);
inline void Rotate(Platform* first, Platform* mid, Platform* last) { if (first != mid && mid != last) FUN_14258a4b0(first, mid, last, 0, 0); }  // src: reasoned (inlined std::rotate)

void FUN_142589810(PlatformVector* self, PlatformIter where, Platform* first, Platform* last)
{
  size_t count = last - first;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x3fffffffffffffffull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t need = (size_t)(self->last - self->first) + count;
    size_t capacity = self->end - self->first;
    capacity = 0x3fffffffffffffffull - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < need)
      capacity = need;
    Platform* newvec = (Platform*)DAT_1465a34b8(capacity * sizeof(Platform));
    Platform* ptr = newvec;
    try
    {
      PlatformAlloc al;
      ptr = FUN_14258a840(self->first, where.ptr, newvec, al, 0, ScalarPtrTag());
      ptr = FUN_14258a6a0(first, last, ptr, al, ScalarPtrTag());
      FUN_14258a840(where.ptr, self->last, ptr, al, 0, ScalarPtrTag());
    }
    catch (...)
    {
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
      DAT_1465a34c0(self->first);
    self->_Orphan_all();
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    PlatformAlloc al;
    FUN_14258a6a0(first, last, self->last, al, ScalarPtrTag());
    Rotate(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_142589810

// @f4 0x142589bd0
namespace f4m_142589bd0 {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *FUN_142589bd0(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace f4m_142589bd0

// @f4 0x142589c10
namespace f4m_142589c10 {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *FUN_142589c10(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace f4m_142589c10

// @f4 0x142589cb0
namespace f4m_142589cb0 {
// Global engine allocator state: guard word and the allocator instance.
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

// The vtable of the bound _Func_impl for a BSModsManager callback. src: RTTI in the executable.
extern void* DAT_14303bb38;

// CRT allocator failure path. src: import table.
namespace std {
__declspec(dllimport) void _Xbad_alloc();
}

// Engine memory manager helpers. src: modding community.
extern "C" void FUN_141b0f450(void* manager, void* guard);
extern "C" void* FUN_141b0efd0(void* manager, uint32_t size, uint32_t alignment, uint32_t flags);

// A bound callable whose four used slots are copied into a new function object.
struct BoundCallable {
    void* slot00;   // +0x00
    void* slot08;   // +0x08
    void* slot10;   // +0x10
    void* slot18;   // +0x18
    void* slot20;   // +0x20
    void* slot28;   // +0x28
    void* slot30;   // +0x30
    void* slot38;   // +0x38
};

// A std::function-style closure: vtable then the stored callable.
struct ModsCallback {
    void* vtable;   // +0x00
    void* slot08;   // +0x08
    void* slot10;   // +0x10
    void* slot18;   // +0x18
    void* slot20;   // +0x20
    void* slot28;   // +0x28
    void* slot30;   // +0x30
    void* slot38;   // +0x38
    void* slot40;   // +0x40
};

struct ModsManager {
    void* field00;   // +0x00
    void* field08;   // +0x08
    void* field10;   // +0x10
    ModsCallback* callback;  // +0x18
};

// Installs a BSModsManager result callback built from the supplied bound callable.
// src: RTTI vtable of the stored _Func_impl (BSModsManager, BNetResult, BSTArray).
void FUN_142589cb0(ModsManager* self, const BoundCallable* bound)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ModsCallback* closure = (ModsCallback*)FUN_141b0efd0(&DAT_1438cc980, 0x48, 0, 0);
    if (!closure) {
        std::_Xbad_alloc();
        __assume(0);
    }

    closure->vtable = &DAT_14303bb38;
    closure->slot08 = bound->slot00;
    closure->slot10 = bound->slot08;
    closure->slot18 = bound->slot10;
    closure->slot38 = bound->slot30;
    self->callback = closure;
}
}   // namespace f4m_142589cb0

// @f4 0x142589d40
namespace f4m_142589d40 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303baf8[];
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

void FUN_142589d40(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303baf8;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_142589d40

// @f4 0x142589dd0
namespace f4m_142589dd0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303ba78[];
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

void FUN_142589dd0(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303ba78;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_142589dd0

// @f4 0x142589e60
namespace f4m_142589e60 {
// FUN_142589e60: builds the heap-allocated implementation object of a
// std::function<void(BNetResult, unsigned __int64, BNetResult*)> out of a
// bind object and stores it in the function object's _Impl slot.

extern int DAT_1438cce00;
extern int DAT_1438cc980;
extern void* DAT_14303ba38;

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

void FUN_142589e60(FunctionObject* target, BoundCall* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallImpl* impl = (CallImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_14303ba38;
    impl->function = source->function;
    impl->object = source->object;
    impl->argument = source->argument;
    target->impl = impl;
}
}   // namespace f4m_142589e60

// @f4 0x142589ef0
namespace f4m_142589ef0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
extern const void* const DAT_14303bab8;
void FUN_141b0f450(void* heap, uint32_t* initFlag);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

class BSModsManager;

// std::bind(&BSModsManager::callback, manager, _1, _2, _3, result) as laid out in memory.
struct ModsManagerResultBind {
    void* memberFunction;
    BSModsManager* manager;
    void* placeholders[3];
    void* result;
    void* tail;
};

// The heap-allocated holder std::function keeps for that bind expression.
struct ModsManagerResultBindImpl {
    const void* vtable;
    ModsManagerResultBind bind;
};

struct ModsManagerResultFunction {
    char storage[0x18];
    ModsManagerResultBindImpl* impl;
};

// src: RTTI (std::function<void(BSPlatform::BNetResult, unsigned __int64, const char*)> holding a
// std::bind of a BSModsManager member): stores a heap copy of the bind expression in the function object.
void FUN_142589ef0(ModsManagerResultFunction* function, const ModsManagerResultBind* bind)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ModsManagerResultBindImpl* impl =
        static_cast<ModsManagerResultBindImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(ModsManagerResultBindImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_14303bab8;
    impl->bind.memberFunction = bind->memberFunction;
    impl->bind.manager = bind->manager;
    impl->bind.result = bind->result;
    function->impl = impl;
}
}   // namespace f4m_142589ef0

// @f4 0x142589f80
namespace f4m_142589f80 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303b9f8[];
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

void FUN_142589f80(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303b9f8;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_142589f80
