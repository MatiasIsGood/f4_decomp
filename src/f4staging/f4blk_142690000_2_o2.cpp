// src/f4staging/f4blk_142690000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <memory>
#include <utility>

// @f4 0x142692270
namespace f4m_142692270 {
// addr: 0x1426d1710
// src: reasoned

struct S_FUN_14268ec60_1426d1710
{
    S_FUN_14268ec60_1426d1710(const S_FUN_14268ec60_1426d1710& other);
};

void FUN_142692270(void* unused, S_FUN_14268ec60_1426d1710* ptr, const S_FUN_14268ec60_1426d1710& val)
{
    ::new (ptr) S_FUN_14268ec60_1426d1710(val);
}
}   // namespace f4m_142692270

// @f4 0x1426922a0
namespace f4m_1426922a0 {
// src: PC_PDB_2019 0x1426922a0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_14268ed30(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_14268ed30(this, &other); }
};

void FUN_1426922a0(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426922a0

// @f4 0x1426922d0
namespace f4m_1426922d0 {
// src: PC_PDB_2019 0x1426922d0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_14268ede0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_14268ede0(this, &other); }
};

void FUN_1426922d0(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426922d0

// @f4 0x142692300
namespace f4m_142692300 {
// src: placeholder name FUN_142692300 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_14268f020(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_14268f020(this, &other); }
};

void FUN_142692300(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142692300

// @f4 0x142692330
namespace f4m_142692330 {
// src: placeholder name FUN_142692330 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_14268f600(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_14268f600(this, &other); }
};

void FUN_142692330(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142692330

// @f4 0x142692520
namespace f4m_142692520 {
// src: PDB 1.10.155

struct Item_142692520;
void FUN_14268ede0(Item_142692520* dst, const Item_142692520* src);
void FUN_142691df0(void* self, size_t count);

struct Item_142692520 {
    uint8_t unk00[0x4bd8];
    Item_142692520(const Item_142692520& o) { FUN_14268ede0(this, &o); }
};

struct Vec_142692520 {
    Item_142692520* _Myfirst;
    Item_142692520* _Mylast;
    Item_142692520* _Myend;

    void construct(Item_142692520* _Ptr, const Item_142692520& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_142692520(_Val);
    }
    void push_back(const Item_142692520& _Val);
};

void Vec_142692520::push_back(const Item_142692520& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            FUN_142691df0(this, 1);
        }
        const Item_142692520& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            FUN_142691df0(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_142692520

// @f4 0x142692600
namespace f4m_142692600 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142692600 {
    char data[0x4bd8];
};
struct Vector_142692600 {
    Element_142692600* first;
    Element_142692600* last;
    Element_142692600* end;
};
void FUN_142691d00(Vector_142692600* vector, size_t count);

// Reserves room for count 0x4bd8-byte elements.
void FUN_142692600(Vector_142692600* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x36017A0A56485) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142691d00(vector, count);
    }
}
}   // namespace f4m_142692600

// @f4 0x142692660
namespace f4m_142692660 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142692660(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142692660

// @f4 0x1426926a0
namespace f4m_1426926a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426926a0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426926a0

// @f4 0x142692830
namespace f4m_142692830 {
struct Arg;
void FUN_142692850(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_142692830(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_142692850(a, b, c, d, false);
}
}   // namespace f4m_142692830

// @f4 0x1426929d0
namespace f4m_1426929d0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142692a40(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426929d0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142692a40);
}
}   // namespace f4m_1426929d0

// @f4 0x142692a10
namespace f4m_142692a10 {
extern void* DAT_1465a34c0;

void FUN_1426937c0(void* apArg1);

void FUN_142692a10(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1426937c0(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142692a10

// @f4 0x142692a40
namespace f4m_142692a40 {
extern void* DAT_1465a34c0;

void FUN_1426937c0(void* apArg1);

void FUN_142692a40(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1426937c0(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142692a40

// @f4 0x142692a70
namespace f4m_142692a70 {
extern void FUN_142626b60(void* self, size_t newCap);
extern void FUN_142626cf0(void* self, size_t count);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

    template <class T, class Alloc>
    class vector {
    public:
        T* _Myfirst;
        T* _Mylast;
        T* _Myend;

        void clear() {
            if (_Myfirst != _Mylast) {
                _Mylast = _Myfirst;
            }
        }
        bool empty() const { return _Myfirst == _Mylast; }
        size_t size() const { return static_cast<size_t>(_Mylast - _Myfirst); }
        size_t capacity() const { return static_cast<size_t>(_Myend - _Myfirst); }

        void reserve(size_t count) {
            if (capacity() < count) {
                if (count > static_cast<size_t>(0x1fffffffffffffffULL)) {
                    _Xlength_error("vector<T> too long");
                }
                FUN_142626b60(this, count);
            }
        }

        void push_back(const T& val) {
            if (&val < _Mylast && _Myfirst <= &val) {
                size_t idx = static_cast<size_t>(&val - _Myfirst);
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(_Myfirst[idx]);
                ++_Mylast;
            } else {
                if (_Mylast == _Myend) {
                    FUN_142626cf0(this, 1);
                }
                new (_Mylast) T(val);
                ++_Mylast;
            }
        }
    };
}

namespace bnet {
    class ElementNode;
    template <class T> class CustomArrayAllocator { void* unk00; };
}

extern int FUN_14269fb20(const bnet::ElementNode* self, const char* path, const bnet::ElementNode** outNode, int expectedType);
extern void FUN_142693fd0(void* self, size_t newCap);

namespace bnet {
    namespace _impl {
        template <class T> class StdAllocator {};

        template <class T, class Alloc>
        class Array {
        public:
            Alloc m_alloc;
            size_t m_size;
            T* m_data;

            size_t Size() const { return m_size; }
            const T* Begin() const { return m_data; }
            const T* End() const { return m_data + m_size; }
        };

        template <class T, size_t N, bool B, class Alloc>
        class FixedVector {
        public:
            std::vector<T, Alloc> m_vec;
            size_t m_size;
            T m_inlineBuf[N];

            void Clear() {
                m_vec.clear();
                m_size = 0;
            }

            size_t Capacity() const {
                return !m_vec.empty() ? m_vec.capacity() : N;
            }

            void Reserve(size_t count) {
                if (count > Capacity()) {
                    m_vec.reserve(count);
                }
            }

            void PushBack(const T& val);
        };

        template <>
        inline void FixedVector<const ElementNode*, 5, true, StdAllocator<const ElementNode*> >::PushBack(const ElementNode* const& val) {
            if (!m_vec.empty()) {
                m_vec.push_back(val);
                m_size = m_vec.size();
            } else {
                size_t newSize = m_size + 1;
                if (newSize > 5) {
                    FUN_142693fd0(this, newSize);
                    m_vec.push_back(val);
                    m_size = m_vec.size();
                } else {
                    new (&m_inlineBuf[newSize - 1]) (const ElementNode*)(val);
                    ++m_size;
                }
            }
        }
    }

    class ElementNode {
    public:
        enum ErrorCode {
            kOk = 0
        };

        uint8_t unk00[0x28];
        _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;
        uint8_t unk40[0x08];

        const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const {
            return m_children;
        }

        template <class VecT>
        ErrorCode GetElementNodeArray(const char* path, VecT& out) const;
    };

    // src: PDB 1.10.155
    template <>
    ElementNode::ErrorCode ElementNode::GetElementNodeArray<_impl::FixedVector<const ElementNode*, 5, true, _impl::StdAllocator<const ElementNode*> > >(
        const char* path,
        _impl::FixedVector<const ElementNode*, 5, true, _impl::StdAllocator<const ElementNode*> >& out) const {
        out.Clear();
        const ElementNode* arrNode;
        ErrorCode err = static_cast<ErrorCode>(FUN_14269fb20(this, path, &arrNode, 2));
        if (err == kOk) {
            const ElementNode* it = arrNode->GetChildren().Begin();
            out.Reserve(arrNode->GetChildren().Size());
            for (; it != arrNode->GetChildren().End(); ++it) {
                out.PushBack(it);
            }
        }
        return err;
    }
}
}   // namespace f4m_142692a70

// @f4 0x142692c40
namespace f4m_142692c40 {
extern void* (*DAT_1465a34b8)(size_t size);
struct Block_142692c40 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block_142692c40* InitBlock_142692c40(Block_142692c40* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x1588-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* FUN_142692c40()
{
    void* memory = DAT_1465a34b8(0x1588);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_142692c40

// @f4 0x142692ca0
namespace f4m_142692ca0 {
class Object_FUN_142693360
{
public:
    Object_FUN_142693360();
    char data[8];
};

Object_FUN_142693360* FUN_142692ca0(void* memory, void* unused)
{
    return new (memory) Object_FUN_142693360;
}
}   // namespace f4m_142692ca0

// @f4 0x142692ce0
namespace f4m_142692ce0 {
struct MovePair_142692ce0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142692ce0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142692ce0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142692ce0 pair;

    void FUN_142692ce0(MovePair_142692ce0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142692ce0::FUN_142692ce0(MovePair_142692ce0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142692ce0

// @f4 0x142692d30
namespace f4m_142692d30 {
namespace bnet {

class BaseTarget_142692d30 {};
class DerivedSource_142692d30 : public BaseTarget_142692d30 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142692d30> FUN_142692d30(
    bnet::UniquePtr<bnet::DerivedSource_142692d30>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142692d30*))
{
    bnet::UniquePtr<bnet::DerivedSource_142692d30> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142692d30>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142692d30>(static_cast<bnet::BaseTarget_142692d30*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142692d30

// @f4 0x142692d60
namespace f4m_142692d60 {
struct Request142692d60;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142692d30(Request142692d60* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142692d60 {
    Request142692d60* FUN_142692d60(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request142692d60* Request142692d60::FUN_142692d60(void* name, void* unused, void* context)
{
    FUN_142692d30(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_142692d60

// @f4 0x142692d90
namespace f4m_142692d90 {
typedef uint8_t SlotStorage448[0x448];
extern void FUN_142693960(SlotStorage448*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride448(SlotStorage448* begin, SlotStorage448* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142693960(begin);
        }
    }
}
}   // namespace f4m_142692d90

// @f4 0x142692dd0
namespace f4m_142692dd0 {
typedef uint8_t SlotStorage448[0x448];
extern void FUN_142693960(SlotStorage448*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride448_142692dd0(SlotStorage448* begin, SlotStorage448* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142693960(begin);
        }
    }
}
}   // namespace f4m_142692dd0

// @f4 0x142692e20
namespace f4m_142692e20 {
struct Empty {};

void FUN_1426935f0(void*);

void FUN_142692e20(void* a, void* b, void* c, Empty d)
{
    if (c != 0)
    {
        FUN_1426935f0(c);
    }
}
}   // namespace f4m_142692e20

// @f4 0x142692e50
namespace f4m_142692e50 {
// The element type; its constructor from another element is FUN_142693360.
struct Element_142692e50;

Element_142692e50* FUN_142693360(Element_142692e50* a_this, Element_142692e50& a_source);

struct Element_142692e50
{
    void* m_unk00;

    Element_142692e50(Element_142692e50&& a_source) { FUN_142693360(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_142692e50
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_142692e50(std::_Wrap_int, ElementAllocator_142692e50&, Element_142692e50* a_where, Element_142692e50&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_142692e50(std::forward<Element_142692e50>(a_value));
}
}   // namespace f4m_142692e50

// @f4 0x142692e90
namespace f4m_142692e90 {
struct Tag
{
};
void FUN_142692ed0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_142692e90(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_142692ed0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142692e90

// @f4 0x142692ed0
namespace f4m_142692ed0 {
// src: PDB 1.10.155

struct Elem_142692ed0 {
    uint8_t unk00[0x448];
    __forceinline Elem_142692ed0(Elem_142692ed0& o);
    ~Elem_142692ed0();
};
void FUN_142693360(Elem_142692ed0* dst, Elem_142692ed0* src);
inline Elem_142692ed0::Elem_142692ed0(Elem_142692ed0& o) { FUN_142693360(this, &o); }

// src: exception rollback destroys a constructed element only when its slot is non-null.
void DestroyElement_FUN_142693960(Elem_142692ed0* element);

struct Alloc_142692ed0 {
    void destroy(Elem_142692ed0* p) { if (p) DestroyElement_FUN_142693960(p); }
};

Elem_142692ed0* UninitMove_142692ed0(Elem_142692ed0* _First, Elem_142692ed0* _Last, Elem_142692ed0* _Dest, Alloc_142692ed0& _Al) {
    Elem_142692ed0* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_142692ed0(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_142692ed0

// @f4 0x142692f30
namespace f4m_142692f30 {
// FUN_142692f30: passes its four arguments on to FUN_142692ed0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142692f30 {
};

void FUN_142692ed0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142692f30 a_tag);

void FUN_142692f30(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142692f30 tag;
    FUN_142692ed0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142692f30

// @f4 0x142692f80
namespace f4m_142692f80 {
// src: placeholder name FUN_142692f80 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_142693360(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_142693360(this, &other); }
};

void FUN_142692f80(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142692f80

// @f4 0x142692fb0
namespace f4m_142692fb0 {
// src: PC_PDB_2019 0x142692fb0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_142693360(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_142693360(this, &other); }
};

void FUN_142692fb0(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_142692fb0
