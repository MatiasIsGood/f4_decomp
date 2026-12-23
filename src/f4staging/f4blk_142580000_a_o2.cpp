// src/f4staging/f4blk_142580000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x14258a010
namespace f4m_14258a010 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern const void* DAT_14303bb38[];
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

void FUN_14258a010(Host* self, Src* src) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Node* n = (Node*)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, 0);
    if (!n) {
        std::_Xbad_alloc();
    }
    n->vptr = DAT_14303bb38;
    n->unk08 = src->unk00;
    n->unk10 = src->unk08;
    n->unk18 = src->unk10;
    n->unk38 = src->unk30;
    self->node = n;
}
}   // namespace f4m_14258a010

// @f4 0x14258a0a0
namespace f4m_14258a0a0 {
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

void FUN_14258a0a0(Host* self, Src* src) {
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
}   // namespace f4m_14258a0a0

// @f4 0x14258a130
namespace f4m_14258a130 {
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

void FUN_14258a130(Host* self, Src* src) {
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
}   // namespace f4m_14258a130

// @f4 0x14258a1c0
namespace f4m_14258a1c0 {
// FUN_14258a1c0: builds the heap-allocated implementation object of a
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

void FUN_14258a1c0(FunctionObject* target, BoundCall* source)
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
}   // namespace f4m_14258a1c0

// @f4 0x14258a250
namespace f4m_14258a250 {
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
void FUN_14258a250(ModsManagerResultFunction* function, const ModsManagerResultBind* bind)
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
}   // namespace f4m_14258a250

// @f4 0x14258a2e0
namespace f4m_14258a2e0 {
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

void FUN_14258a2e0(Host* self, Src* src) {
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
}   // namespace f4m_14258a2e0

// @f4 0x14258a370
namespace f4m_14258a370 {
void FUN_14258a390(void* apA, void* apB, void* apC, int aiD, void* apE);

void FUN_14258a370(void* apA, void* apB, void* apC)
{
	FUN_14258a390(apA, apB, apC, 0, 0);
}
}   // namespace f4m_14258a370

// @f4 0x14258a490
namespace f4m_14258a490 {
void FUN_14258a4b0(void* apA, void* apB, void* apC, int aiD, void* apE);

void FUN_14258a490(void* apA, void* apB, void* apC)
{
	FUN_14258a4b0(apA, apB, apC, 0, 0);
}
}   // namespace f4m_14258a490

// @f4 0x14258a4b0
namespace f4m_14258a4b0 {
namespace bnet { enum Platform { PLATFORM_NONE = 0 }; }

// src: PC_PDB_2019 0x14258a4b0
template void std::_Rotate<bnet::Platform*, __int64, bnet::Platform>(bnet::Platform*, bnet::Platform*, bnet::Platform*, __int64*, bnet::Platform*);
}   // namespace f4m_14258a4b0

// @f4 0x14258a570
namespace f4m_14258a570 {
// The result block the callee fills in; this caller does not read it.
struct Result8a570
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tag8a570
{
};

int FUN_14258a6a0(void* a_first, void* a_second, void* a_third, Result8a570* a_result, Tag8a570 a_tag);

// Drops its first argument and calls FUN_14258a6a0 with the other three, a local result block and a tag.
int FUN_14258a570(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Result8a570 result;
	return FUN_14258a6a0(a_first, a_second, a_third, &result, Tag8a570());
}
}   // namespace f4m_14258a570

// @f4 0x14258a5a0
namespace f4m_14258a5a0 {
// A byte iterator passed by value (one pointer).
struct ByteIterator
{
	const char* m_ptr;
};

// The tag that picks the non-scalar form of the copy.
struct NonscalarTag
{
};

// The stateless allocator wrapper, passed by reference.
struct ByteAllocator
{
	ByteAllocator() {}
	ByteAllocator(const ByteAllocator&) {}
};

char* FUN_14258a700(ByteIterator a_first, ByteIterator a_last, char* a_dest, ByteAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ByteIterator&, char*&)
{
	NonscalarTag tag;
	return tag;
}

inline char* UninitializedCopy(ByteIterator a_first, ByteIterator a_last, char* a_dest, ByteAllocator& a_allocator)
{
	return FUN_14258a700(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

// A byte vector with a stateless allocator.
struct ByteVector
{
	ByteAllocator GetAllocator() const { return ByteAllocator(); }

	char* FUN_14258a5a0(ByteIterator a_first, ByteIterator a_last, char* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator: the uninitialised copy, non-scalar form.
char* ByteVector::FUN_14258a5a0(ByteIterator a_first, ByteIterator a_last, char* a_dest)
{
	ByteAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_14258a5a0

// @f4 0x14258a5e0
namespace f4m_14258a5e0 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* FUN_14258a790(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_14258a5e0
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_14258a5e0::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return FUN_14258a790(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14258a5e0

// @f4 0x14258a610
namespace f4m_14258a610 {
struct Tag
{
};
void FUN_14258a7e0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_14258a610(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_14258a7e0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_14258a610

// @f4 0x14258a650
namespace f4m_14258a650 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* FUN_14258a840(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_14258a650
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_14258a650::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return FUN_14258a840(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14258a650

// @f4 0x14258a6a0
namespace f4m_14258a6a0 {
namespace bnet {
enum Platform { PLATFORM_NONE = 0 };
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
    template<class U, class V> void construct(U* p, const V& v) { ::new((void*)p) U(v); }
    template<class U> void destroy(U* p) { p->~U(); }
};
}
}
// src: PC_PDB_2019 0x14258a6a0
template bnet::Platform* std::_Uninit_copy<bnet::Platform*, bnet::Platform*, bnet::_impl::StdAllocator<bnet::Platform> >(bnet::Platform*, bnet::Platform*, bnet::Platform*, std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::Platform> >&, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_14258a6a0

// @f4 0x14258a6e0
namespace f4m_14258a6e0 {
struct Tag
{
};
void FUN_14258a6a0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_14258a6e0(void* apA, void* apB, void* apC, void* apD)
{
	FUN_14258a6a0(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_14258a6e0

// @f4 0x14258a700
namespace f4m_14258a700 {
struct MoveIt_14258a700
{
    char* cur;
    char& operator*() const { return *cur; }
    MoveIt_14258a700& operator++() { ++cur; return *this; }
    bool operator!=(const MoveIt_14258a700& o) const { return cur != o.cur; }
};
struct Alloc_14258a700 { int unk; };

char* FUN_14258a700(MoveIt_14258a700 first, MoveIt_14258a700 last, char* dest, Alloc_14258a700& al)
{
    char* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            if (dest)
                *dest = *first;
        }
    }
    catch (...)
    {
        for (; start != dest; ++start)
            ;
        throw;
    }
    return dest;
}
}   // namespace f4m_14258a700

// @f4 0x14258a740
namespace f4m_14258a740 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { public: typedef T value_type; };
} }

namespace std {
struct _Nonscalar_ptr_iterator_tag {};
template <class A> struct _Wrap_alloc : public A {};

// src: PC_PDB_2019 0x14258a740
template <class _FwdIt, class _Diff, class _Alloc, class _Ty>
void _Uninit_def_fill_n(_FwdIt _First, _Diff _Count, _Wrap_alloc<_Alloc>& _Al, _Ty*, _Nonscalar_ptr_iterator_tag)
{
    _FwdIt _Next = _First;
    try {
        for (; 0 < _Count; --_Count, ++_First)
            ::new ((void*)&*_First) _Ty();
    } catch (...) {
        for (; _Next != _First; ++_Next)
            ;
        throw;
    }
}

template void _Uninit_def_fill_n<char*, unsigned __int64, bnet::_impl::StdAllocator<char>, char>(char*, unsigned __int64, _Wrap_alloc<bnet::_impl::StdAllocator<char> >&, char*, _Nonscalar_ptr_iterator_tag);
}
}   // namespace f4m_14258a740

// @f4 0x14258a770
namespace f4m_14258a770 {
struct Tag
{
};
void FUN_14258a740(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void FUN_14258a770(void* apA, void* apB, void* apC)
{
	FUN_14258a740(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_14258a770

// @f4 0x14258a7c0
namespace f4m_14258a7c0 {
struct NonscalarPtrIteratorTag {};

void* FUN_14258a790(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_14258a7c0(void* first, void* last, void* dest, void* allocator)
{
    return FUN_14258a790(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14258a7c0

// @f4 0x14258a7e0
namespace f4m_14258a7e0 {
// Destroys one element through the allocator.
void FUN_14258ae90(void* allocator, void* element);

namespace bnet
{
	namespace _impl
	{
		template <class T> class StdAllocator
		{
		public:
			typedef T value_type;
			typedef T* pointer;
			typedef const T* const_pointer;
			typedef T& reference;
			typedef const T& const_reference;
			typedef size_t size_type;
			typedef ptrdiff_t difference_type;

			template <class U> struct rebind
			{
				typedef StdAllocator<U> other;
			};

			StdAllocator() {}
			template <class U> StdAllocator(const StdAllocator<U>&) {}

			T* allocate(size_t count);
			void deallocate(T* ptr, size_t count);
			template <class U> void destroy(U* ptr) { FUN_14258ae90(this, ptr); }
		};

		namespace _detail
		{
			template <class C, int N, int A, int B, class Alloc> class FixedString
			{
			public:
				FixedString(FixedString&& other);
				~FixedString();

				char m_storage[0x60];
			};
		}

		template <int N, int A, int B, class Alloc> class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
		{
		public:
			FixedString(FixedString&& other) : _detail::FixedString<char, N, A, B, Alloc>(static_cast<_detail::FixedString<char, N, A, B, Alloc>&&>(other)) {}
		};
	}
}

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > BnetString64;

// src: Visual C++ 2012 <xmemory> (std::_Uninit_move), instantiated in BSModsManager.cpp
template BnetString64* std::_Uninit_move<BnetString64*, BnetString64*, bnet::_impl::StdAllocator<BnetString64>, BnetString64>(
	BnetString64* _First, BnetString64* _Last, BnetString64* _Dest, std::_Wrap_alloc<bnet::_impl::StdAllocator<BnetString64> >& _Al,
	BnetString64*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_14258a7e0

// @f4 0x14258a840
namespace f4m_14258a840 {
// src: PC_PDB_2019 0x14258a840

namespace bnet
{
    enum Platform
    {
        Platform_None = 0
    };

    namespace _impl
    {
        template <class T>
        class StdAllocator
        {
        public:
            typedef T value_type;

            // Placement-constructs one element at the destination.
            template <class U>
            void construct(U* dest, const U& value)
            {
                if (dest)
                    ::new ((void*)dest) U(value);
            }

            // Trivial elements need no destruction.
            template <class U>
            void destroy(U* dest)
            {
                (void)dest;
            }
        };
    }

    template <class Alloc>
    class WrapAlloc : public Alloc
    {
    public:
        template <class U>
        void construct(U* dest, const U& value)
        {
            Alloc::construct(dest, value);
        }

        template <class U>
        void destroy(U* dest)
        {
            Alloc::destroy(dest);
        }
    };
}

namespace std
{
    struct _Nonscalar_ptr_iterator_tag
    {
    };
}

bnet::Platform* FUN_14258a840(bnet::Platform* first, bnet::Platform* last, bnet::Platform* dest,
                              bnet::WrapAlloc<bnet::_impl::StdAllocator<bnet::Platform> >& al,
                              bnet::Platform*, std::_Nonscalar_ptr_iterator_tag)
{
    bnet::Platform* next = dest;

    try
    {
        for (; first != last; ++dest, ++first)
            al.construct(dest, *first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            al.destroy(next);
        throw;
    }

    return dest;
}
}   // namespace f4m_14258a840

// @f4 0x14258a880
namespace f4m_14258a880 {
struct NonscalarPtrIteratorTag {};

void* FUN_14258a840(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_14258a880(void* first, void* last, void* dest, void* allocator)
{
    return FUN_14258a840(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14258a880

// @f4 0x14258a8a0
namespace f4m_14258a8a0 {
struct Tag
{
};
void FUN_14258a6a0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_14258a8a0(void* apA, void* apB, void* apC, void* apD)
{
	FUN_14258a6a0(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_14258a8a0

// @f4 0x14258a8c0
namespace f4m_14258a8c0 {
struct Tag
{
};
void FUN_14258a700(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_14258a8c0(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_14258a700(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_14258a8c0

// @f4 0x14258a8e0
namespace f4m_14258a8e0 {
struct Tag
{
};
void FUN_14258a740(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void FUN_14258a8e0(void* apA, void* apB, void* apC)
{
	FUN_14258a740(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_14258a8e0

// @f4 0x14258a900
namespace f4m_14258a900 {
struct NonscalarPtrIteratorTag {};

void* FUN_14258a790(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_14258a900(void* first, void* last, void* dest, void* allocator)
{
    return FUN_14258a790(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14258a900

// @f4 0x14258a920
namespace f4m_14258a920 {
// FUN_14258a920: passes its four arguments on to FUN_14258a7e0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_14258a920 {
};

void FUN_14258a7e0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_14258a920 a_tag);

void FUN_14258a920(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_14258a920 tag;
    FUN_14258a7e0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_14258a920

// @f4 0x14258a940
namespace f4m_14258a940 {
struct NonscalarPtrIteratorTag {};

void* FUN_14258a840(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_14258a940(void* first, void* last, void* dest, void* allocator)
{
    return FUN_14258a840(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14258a940

// @f4 0x14258aa10
namespace f4m_14258aa10 {
// MSVC 2012 std::_Container_base0 as the bnet code links it (dllimport _Orphan_all, as in work/0x14258ab40).
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {

enum Platform {};

// Stand-ins for the iterator tags (the real <xutility> cannot be included next to the dllimport
// _Container_base0).
struct InputTag_14258aa10 {};
struct ForwardTag_14258aa10 : InputTag_14258aa10 {};
struct BidiTag_14258aa10 : ForwardTag_14258aa10 {};
struct RandomTag_14258aa10 : BidiTag_14258aa10 {};

template <class It> struct IterTraits_14258aa10 { typedef RandomTag_14258aa10 iterator_category; };

template <class It>
inline typename IterTraits_14258aa10<It>::iterator_category IterCat_14258aa10(const It&)
{
    typename IterTraits_14258aa10<It>::iterator_category _Cat;
    return _Cat;
}

// Stand-in for std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform> > (24 bytes) with
// its VS2012 inline members; erase/_Insert named by address because the real std::vector cannot be used.
class PlatformVector_14258aa10 : public std::_Container_base0
{
public:
    class const_iterator
    {
    public:
        const_iterator(Platform* p) : _Ptr(p) {}
        Platform* _Ptr;
    };
    class iterator : public const_iterator
    {
    public:
        iterator(Platform* p) : const_iterator(p) {}
    };

    iterator FUN_14259a240(const_iterator _First, const_iterator _Last);     // erase
    void FUN_142589810(const_iterator _Where, Platform* _First, Platform* _Last, ForwardTag_14258aa10);  // _Insert

    iterator begin() { return iterator(_Myfirst); }
    iterator end() { return iterator(_Mylast); }
    bool empty() const { return _Myfirst == _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void clear()
    {
        this->_Orphan_all();
        this->_Mylast = this->_Myfirst;
    }

    iterator insert(const_iterator _Where, Platform* _First, Platform* _Last)
    {
        size_t _Off = _Where._Ptr - this->_Myfirst;
        FUN_142589810(_Where, _First, _Last, IterCat_14258aa10(_First));
        return iterator(begin()._Ptr + _Off);
    }

    void assign(Platform* _First, Platform* _Last)
    {
        FUN_14259a240(begin(), end());
        insert(begin(), _First, _Last);
    }

    Platform* _Myfirst;     // 0x00
    Platform* _Mylast;      // 0x08
    Platform* _Myend;       // 0x10
};

namespace _impl {

template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

template <class T, int N, int A, class Alloc>
class FixedVector : public PlatformVector_14258aa10
{
public:
    typedef PlatformVector_14258aa10 Base;

    void clear()
    {
        if (!Base::empty())
            Base::clear();
        m_size = 0;
    }

    size_t capacity() const { return !Base::empty() ? Base::capacity() : N; }

    template <class It>
    void assign(It first, It last)
    {
        clear();
        size_t n = last - first;
        if (n > capacity())
        {
            Base::assign(first, last);
        }
        else
        {
            for (size_t i = 0; i < n; ++i, ++first)
                ::new ((void*)&reinterpret_cast<T*>(m_buffer)[i]) T(*first);
        }
        m_size = n;
    }

    size_t m_size;                      // 0x18
    unsigned char m_buffer[N * sizeof(T)];  // 0x20
};

}

// src: PC_PDB_2019 0x14258aa10
template void _impl::FixedVector<Platform, 10, 1, _impl::StdAllocator<Platform> >::assign<Platform*>(Platform* first, Platform* last);

}
}   // namespace f4m_14258aa10

// @f4 0x14258aae0
namespace f4m_14258aae0 {
uint64_t FUN_14259a240(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_142589810(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t);

uint64_t FUN_14258aae0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint8_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_14259a240(arg1, reinterpret_cast<uintptr_t>(&outputValue1), value2, value1);
    const uint8_t value4 = outputValue1;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult2 = FUN_142589810(arg1, value5, arg2, arg3, static_cast<uint8_t>(static_cast<uint32_t>(value4)));
    return callResult2;
}
}   // namespace f4m_14258aae0

// @f4 0x14258ab40
namespace f4m_14258ab40 {
// MSVC 2012 std::_Container_base0 as the bnet code links it (dllimport _Orphan_all, as in work/0x1425dc310).
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

// Stand-ins for the iterator tags / std::move_iterator<vector<char>::iterator> (8 bytes, PDB layout
// {current}); the real <xutility> cannot be included next to the dllimport _Container_base0.
struct InputTag_14258ab40 {};
struct ForwardTag_14258ab40 : InputTag_14258ab40 {};
struct BidiTag_14258ab40 : ForwardTag_14258ab40 {};
struct RandomTag_14258ab40 : BidiTag_14258ab40 {};

struct MoveIter_14258ab40
{
    char* current;
};

template <class It> struct IterTraits_14258ab40 { typedef RandomTag_14258ab40 iterator_category; };

template <class It>
inline typename IterTraits_14258ab40<It>::iterator_category IterCat_14258ab40(const It&)
{
    typename IterTraits_14258ab40<It>::iterator_category _Cat;
    return _Cat;
}

// Stand-in for std::vector<char, bnet::_impl::StdAllocator<char> > (PDB: 24 bytes over _Vector_alloc);
// assign/_Insert named by address because the real std::vector cannot be used here.
class CharVector_14258ab40 : public std::_Container_base0
{
public:
    void FUN_14258ab40(MoveIter_14258ab40 _First, MoveIter_14258ab40 _Last);    // assign<move_iterator>
    void FUN_1425899e0(char* _Where, MoveIter_14258ab40 _First, MoveIter_14258ab40 _Last, ForwardTag_14258ab40);  // _Insert

    void clear()
    {
        this->_Orphan_all();
        this->_Mylast = this->_Myfirst;
    }
    char* begin() { return _Myfirst; }
    char* insert(char* _Where, MoveIter_14258ab40 _First, MoveIter_14258ab40 _Last)
    {
        size_t _Off = _Where - this->_Myfirst;
        FUN_1425899e0(_Where, _First, _Last, IterCat_14258ab40(_First));
        return begin() + _Off;
    }

    char* _Myfirst;     // 0x00
    char* _Mylast;      // 0x08
    char* _Myend;       // 0x10
};

void CharVector_14258ab40::FUN_14258ab40(MoveIter_14258ab40 _First, MoveIter_14258ab40 _Last)
{
    clear();
    insert(begin(), _First, _Last);
}
}   // namespace f4m_14258ab40

// @f4 0x14258acb0
namespace f4m_14258acb0 {
// src: PC_PDB_2019 0x14258acb0
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_14258dec0(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_14258dec0(this, &other); }
};

void FUN_14258acb0(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_14258acb0

// @f4 0x14258ace0
namespace f4m_14258ace0 {
// src: PC_PDB_2019 0x14258ace0
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_14258dec0(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_14258dec0(this, &other); }
};

void FUN_14258ace0(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_14258ace0

// @f4 0x14258ad90
namespace f4m_14258ad90 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258ad90 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void FUN_14258ad90(void* owner, PointerVector14258ad90* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258ad90

// @f4 0x14258add0
namespace f4m_14258add0 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258add0 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void FUN_14258add0(void* owner, PointerVector14258add0* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258add0

// @f4 0x14258ae10
namespace f4m_14258ae10 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258ae10 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void FUN_14258ae10(void* owner, PointerVector14258ae10* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258ae10

// @f4 0x14258ae50
namespace f4m_14258ae50 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258ae50 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void FUN_14258ae50(void* owner, PointerVector14258ae50* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258ae50

// @f4 0x14258ae90
namespace f4m_14258ae90 {
// Minimal declaration of the Standard Library container base: the orphan hook
// is imported from the CRT and invalidates iterators before storage is freed.
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

// The imported deallocation entry used by the container's allocator.
extern "C" __declspec(dllimport) void DAT_1465a34c0(void* block);

// A three-pointer Standard Library container: first, last and capacity.
struct ContainerStorage : std::_Container_base0 {
    void* first;
    void* last;
    void* capacity;
};

void FUN_14258ae90(void* owner, ContainerStorage* storage)
{
    (void)owner;
    if (storage != nullptr && storage->first != nullptr) {
        storage->_Orphan_all();
        DAT_1465a34c0(storage->first);
        storage->first = nullptr;
        storage->last = nullptr;
        storage->capacity = nullptr;
    }
}
}   // namespace f4m_14258ae90

// @f4 0x14258aed0
namespace f4m_14258aed0 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258aed0 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void FUN_14258aed0(void* owner, PointerVector14258aed0* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258aed0

// @f4 0x14258af10
namespace f4m_14258af10 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258af10 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void FUN_14258af10(void* owner, PointerVector14258af10* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258af10

// @f4 0x14258af50
namespace f4m_14258af50 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

struct PointerVector14258af50 : std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

extern void (*DAT_1465a34c0)(void* block);

// src: reasoned name (releases a vector's storage and resets it to empty)
void FUN_14258af50(void* owner, PointerVector14258af50* vector) {
    if (vector) {
        if (vector->first) {
            vector->_Orphan_all();
            DAT_1465a34c0(vector->first);
            vector->first = 0;
            vector->last = 0;
            vector->end = 0;
        }
    }
}
}   // namespace f4m_14258af50
