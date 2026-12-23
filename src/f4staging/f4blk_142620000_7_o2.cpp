// src/f4staging/f4blk_142620000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <xmemory>
#include <stdint.h>
#include <vector>
#include <string.h>

// @f4 0x1426270e0
namespace f4m_1426270e0 {
struct BufferWriter
{
    char* begin;
    char* end;
    char* capacityEnd;
    size_t pendingCount;
};

void FUN_142626420(BufferWriter* writer);
void FUN_142627130(BufferWriter* writer);

void FUN_1426270e0(BufferWriter* writer)
{
    if (writer->begin == writer->end)
    {
        FUN_142626420(writer);
        writer->pendingCount = 0;
    }
    else
    {
        FUN_142627130(writer);
        writer->pendingCount = 0;
    }
}
}   // namespace f4m_1426270e0

// @f4 0x142627130
namespace f4m_142627130 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142627130 {
    void* a;
    void* b;
    void* c;
    char pad[0x68 - 0x18];
};

struct Vec_142627130 {
    Elem_142627130* first;
    Elem_142627130* last;

    void FUN_142627130();
};

void Vec_142627130::FUN_142627130()
{
    Elem_142627130* end = last;
    Elem_142627130* it = first;
    if (it != end) {
        for (; it != end; ++it) {
            if (it && it->a) {
                DAT_1465a34c0(it->a);
                it->a = 0;
                it->b = 0;
                it->c = 0;
            }
        }
        last = first;
        return;
    }
    last = it;
}
}   // namespace f4m_142627130

// @f4 0x1426271c0
namespace f4m_1426271c0 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& other);
    void* buf[12];
};
}}}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > Str;

struct Entry_1426271c0
{
    Entry_1426271c0(Entry_1426271c0&& other) : str((Str&&)other.str), value(other.value) {}
    Str str;
    uint32_t value;
};

void FUN_1426271c0(void* alloc, Entry_1426271c0* dest, Entry_1426271c0* src)
{
    new (dest) Entry_1426271c0((Entry_1426271c0&&)*src);
}
}   // namespace f4m_1426271c0

// @f4 0x142627280
namespace f4m_142627280 {
extern void* DAT_1465a34c0;

void FUN_142627280(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_142627280

// @f4 0x142627380
namespace f4m_142627380 {
extern void FUN_142626480(void* self, uint64_t newCap);
extern void FUN_1426274d0(void* self, const uint64_t* val);

void FUN_142627380(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x40) {
            FUN_142626480(self, nextCount);
            FUN_1426274d0(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        FUN_1426274d0(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_142627380

// @f4 0x142627400
namespace f4m_142627400 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);

    ~FixedString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }

};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<64,true,true,bnet::_impl::StdAllocator<char> > NameString;

namespace bnet {
template<class T> struct Count {
    T value;
    unsigned int count;
    Count(Count&& source) : value(std::move(source.value)), count(source.count) {}
};
}
typedef bnet::Count<NameString> Element;
static_assert(sizeof(Element) == 104, "counted name stride");

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector {
public:
    void push_back(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlineCountVector {
public:
    void FUN_142626570(size_t capacity);
    void FUN_142627400(Element&& item);
private:
    bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[40];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlineCountVector::FUN_142627400(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 40) {
            FUN_142626570(required);
            dynamic.push_back(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_142627400

// @f4 0x1426274d0
namespace f4m_1426274d0 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void FUN_142626cf0(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void FUN_1426274d0(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            FUN_142626cf0(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            FUN_142626cf0(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_1426274d0

// @f4 0x142627560
namespace f4m_142627560 {
// src: reasoned from disassembly and VS2012 std::vector::push_back(value_type&&)

namespace bnet {
namespace _impl {
template <class T>
class StdAllocator : public std::allocator<T> {
public:
    StdAllocator() throw() {}
};

namespace _detail {
template <class Char, int N1, int N2, int N3, class Alloc>
class FixedString {
public:
    void* ptr;
    char pad[0x58];
    FixedString(FixedString&&);
    ~FixedString();
};
}

template <int N1, int N2, int N3, class Alloc>
class FixedString : public _detail::FixedString<char, N1, N2, N3, Alloc> {
public:
    FixedString(FixedString&& o) : _detail::FixedString<char, N1, N2, N3, Alloc>((_detail::FixedString<char, N1, N2, N3, Alloc>&&)o) {}
};
}

template <class T>
struct Count {
    T value;
    unsigned int count;
    Count(Count&& o) : value((T&&)o.value), count(o.count) {}
};
}

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > FixedString64;
typedef bnet::Count<FixedString64> Elem;
typedef bnet::_impl::StdAllocator<Elem> ElemAlloc;

class bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector {
public:
    Elem* _Myfirst;
    Elem* _Mylast;
    Elem* _Myend;

    void _Reserve(size_t _Count);

    bool _Inside(const Elem* _Ptr) const {
        return (_Ptr < _Mylast && _Myfirst <= _Ptr);
    }

    std::_Wrap_alloc<ElemAlloc> _Getal() const {
        return std::_Wrap_alloc<ElemAlloc>();
    }

    void push_back(Elem&& _Val);
};

void bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector::push_back(Elem&& _Val) {
    if (_Inside(&_Val)) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            _Reserve(1);
        this->_Getal().construct(this->_Mylast,
            std::forward<Elem>(this->_Myfirst[_Idx]));
        ++_Mylast;
    } else {
        if (_Mylast == _Myend)
            _Reserve(1);
        this->_Getal().construct(this->_Mylast,
            std::forward<Elem>(_Val));
        ++_Mylast;
    }
}
}   // namespace f4m_142627560

// @f4 0x142627640
namespace f4m_142627640 {
struct _142627640_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall FUN_142626b60(void* v, size_t n);

struct _142627640_Vec {
    _142627640_Item* first;
    _142627640_Item* last;
    _142627640_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_142626b60(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 64;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _142627640_Helper {
    // src: reasoned name
    static void EnsureVecCap_142627640(_142627640_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _142627640_Helper::EnsureVecCap_142627640(_142627640_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_142627640

// @f4 0x1426276a0
namespace f4m_1426276a0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void FUN_142626b60(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void FUN_1426276a0(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142626b60(vector, count);
    }
}
}   // namespace f4m_1426276a0

// @f4 0x1426276e0
namespace f4m_1426276e0 {
struct _1426276e0_Item {
    uint8_t data[0x68];
};

extern "C" void __fastcall FUN_142626bf0(void* v, size_t n);


struct _1426276e0_Vec {
    _1426276e0_Item* first;
    _1426276e0_Item* last;
    _1426276e0_Item* end;

    // src: reasoned name
    void Reserve_1426276e0(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _1426276e0_Vec::Reserve_1426276e0(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x276276276276276ull) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142626bf0(this, n);
    }
}
}   // namespace f4m_1426276e0

// @f4 0x142627740
namespace f4m_142627740 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142627740(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142627740

// @f4 0x142627780
namespace f4m_142627780 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142627780(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142627780

// @f4 0x142627b00
namespace f4m_142627b00 {
namespace bnet {

class BaseTarget_142627b00 {};
class DerivedSource_142627b00 : public BaseTarget_142627b00 {};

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
bnet::UniquePtr<bnet::BaseTarget_142627b00> FUN_142627b00(
    bnet::UniquePtr<bnet::DerivedSource_142627b00>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142627b00*))
{
    bnet::UniquePtr<bnet::DerivedSource_142627b00> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142627b00>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142627b00>(static_cast<bnet::BaseTarget_142627b00*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142627b00

// @f4 0x142627b30
namespace f4m_142627b30 {
struct Request142627b30;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142627b00(Request142627b30* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142627b30 {
    Request142627b30* FUN_142627b30(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request142627b30* Request142627b30::FUN_142627b30(void* name, void* unused, void* context)
{
    FUN_142627b00(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_142627b30

// @f4 0x142627ba0
namespace f4m_142627ba0 {
// src: PC_PDB_2019 0x142627ba0
struct UnwindBase
{
	~UnwindBase();
};

struct FixedVectorImpl2_142627ba0 : UnwindBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142627ba0();
};

void FUN_142628390(void* apThis);

FixedVectorImpl2_142627ba0::FixedVectorImpl2_142627ba0()
{
	m_p0 = 0;
	m_p1 = 0;
	m_p2 = 0;
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142628390(this);
}
}   // namespace f4m_142627ba0

// @f4 0x142627be0
namespace f4m_142627be0 {
// src: PC_PDB_2019 0x142627be0
struct UnwindBase
{
	~UnwindBase();
};

struct FixedVectorImpl2_142627be0 : UnwindBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142627be0();
};

void FUN_142628390(void* apThis);

FixedVectorImpl2_142627be0::FixedVectorImpl2_142627be0()
{
	m_p0 = 0;
	m_p1 = 0;
	m_p2 = 0;
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142628390(this);
}
}   // namespace f4m_142627be0

// @f4 0x142627c20
namespace f4m_142627c20 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142627c20;
void FUN_14260e0f0(SmallVec_142627c20* self, size_t cap);
void FUN_142610640(SmallVec_142627c20* self, const char* const* val);

struct SmallVec_142627c20 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            FUN_142610640(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                FUN_14260e0f0(this, next);
                FUN_142610640(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_142627c20 {
    uint8_t unk00[0x18];
    ~CbSlot_142627c20();
};

struct CbBase_142627c20 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142627c20 Clone() const;
};

struct Member215d8_142627c20;
void FUN_142674c80(Member215d8_142627c20* self);
struct Member215d8_142627c20 {
    uint8_t unk00[0x1070];
    Member215d8_142627c20() { FUN_142674c80(this); }
    ~Member215d8_142627c20();
};

struct HttpRequestBase_142627c20;
void FUN_14267e320(HttpRequestBase_142627c20* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142627c20 {
    virtual ~HttpRequestBase_142627c20();
    uint8_t unk08[0x1158];
    SmallVec_142627c20 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142627c20(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426282b0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
namespace UgcType { enum UploadStatus { kZero = 0 }; }
template <class Cb>
class HttpRequest : public HttpRequestBase_142627c20 {
public:
    Member215d8_142627c20 m_215d8;
    CbSlot_142627c20 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142627c20& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UgcType::UploadStatus, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142627c20& cb, bool a7)
    : HttpRequestBase_142627c20(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426282b0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142627c20

// @f4 0x142627d20
namespace f4m_142627d20 {
struct CbBase_142627c20;
extern const char DAT_1430536d0[];
extern const char DAT_1430536f8[];

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
namespace UgcType { enum UploadStatus : int; }
typedef UgcType::UploadStatus UploadResult;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UploadResult,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142627c20&, bool);
    virtual ~HttpRequest();
    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267eca0(const void*, bool);
    void FUN_14267e8d0(const char*);
};
typedef HttpRequest<Callback<UploadResult,HttpResponseInfo> > UploadRequestBase;
struct UploadBytes {
    unsigned char* first;
    unsigned char* last;
    unsigned char* limit;
    UploadBytes() : first(nullptr), last(nullptr), limit(nullptr) {}
    void FUN_14261eea0(size_t size);
};
typedef Callback<UgcType::UploadStatus, HttpResponseInfo> UploadCallback;
template<class C> class UgcUploadRequest;
template<> class UgcUploadRequest<UploadCallback> : public UploadRequestBase {
public:
    UgcUploadRequest(const void* options, const void* service, const char* firstHeader, const char* secondHeader, const void* data, size_t size, const void* endpoint, const CbBase_142627c20& callback);
private:
    unsigned char storage[0x22668 - sizeof(UploadRequestBase)];
    UploadBytes bytes;
    void FUN_142627830(const char*, const char* const*);
    void FUN_142627990(const char*, const char* const*);
};
// src: request RTTI, header keys and the byte vector used for the upload.
UgcUploadRequest<UploadCallback>::UgcUploadRequest(const void* options, const void* service, const char* firstHeader, const char* secondHeader, const void* data, size_t size, const void* endpoint, const CbBase_142627c20& callback)
    : UploadRequestBase(6, service, endpoint, 1, callback, true)
{
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267eca0(options, true);
    FUN_142627830(DAT_1430536d0, &firstHeader);
    FUN_142627990(DAT_1430536f8, &secondHeader);
    FUN_14267e8d0("application/octet-stream");
    bytes.FUN_14261eea0(size);
    memcpy(bytes.first, data, size);
}
}
}   // namespace f4m_142627d20

// @f4 0x142627e60
namespace f4m_142627e60 {
struct Object;

struct Object
{
	void** pVtable;
};

extern char DAT_1430536b8[];
extern void* DAT_143053648[];
void FUN_142627d20(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* FUN_142627e60(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	FUN_142627d20(apThis, auiArg1, auiArg2, auiArg3, auiArg4, auiArg5, auiArg6, DAT_1430536b8, auiArg7);
	apThis->pVtable = DAT_143053648;
	return apThis;
}
}   // namespace f4m_142627e60

// @f4 0x142627ed0
namespace f4m_142627ed0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142627ed0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142627ed0

// @f4 0x142627f00
namespace f4m_142627f00 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142627f00(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142627f00

// @f4 0x142627f30
namespace f4m_142627f30 {
extern "C" {
    extern void* DAT_143053548;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142627f30 {
    ~Member_142627f30() {
        FUN_14260c2a0(this);
    }
};

struct Base_142627f30 {
    void* vftable;
    ~Base_142627f30() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142627f30 : public Base_142627f30 {
    char unk08[0x215d0];
    Member_142627f30 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142627f30();
};

// src: PDB 1.10.155
HttpRequest_142627f30::~HttpRequest_142627f30() {
    vftable = &DAT_143053548;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142627f30

// @f4 0x142627f90
namespace f4m_142627f90 {
extern void (*DAT_1465a34c0)(void*);

namespace bnet
{
    class HttpResponseInfo;

    class UgcType
    {
    public:
        enum UploadStatus { UploadStatus_None = 0 };
    };

    template <typename Sig, typename Arg>
    class Callback;

    class HttpRequestBase_FUN_14260c030
    {
    public:
        ~HttpRequestBase_FUN_14260c030();
        virtual void* FUN_vdtor(uint32_t flags);
        char base[0x215d0];
    };

    class Buffer_FUN_14260c2a0
    {
    public:
        ~Buffer_FUN_14260c2a0();
        char data[0x70];
    };

    template <typename T>
    class HttpRequest : public HttpRequestBase_FUN_14260c030
    {
    public:
        virtual ~HttpRequest();
        Buffer_FUN_14260c2a0 buffer;    // 0x215d8
        char pad[0x22648 - 0x215d8 - 0x70];
        void* callbackContext;          // 0x22648
        void (*callbackRelease)(void*); // 0x22650
        char pad2[0x22668 - 0x22658];
    };

    template <typename T>
    HttpRequest<T>::~HttpRequest()
    {
        if (callbackRelease)
            callbackRelease(callbackContext);
        callbackContext = 0;
    }

    class HttpRequestOwner_FUN_142627f90 : public HttpRequest<Callback<UgcType::UploadStatus, HttpResponseInfo> >
    {
    public:
        void FUN_142627f90();

        void* extraBegin;               // 0x22668
        void* extraEnd;                 // 0x22670
        void* extraCap;                 // 0x22678
    };

    void HttpRequestOwner_FUN_142627f90::FUN_142627f90()
    {
        if (extraBegin)
        {
            DAT_1465a34c0(extraBegin);
            extraBegin = 0;
            extraEnd = 0;
            extraCap = 0;
        }
        this->HttpRequest<Callback<UgcType::UploadStatus, HttpResponseInfo> >::~HttpRequest();
    }

    template class HttpRequest<Callback<UgcType::UploadStatus, HttpResponseInfo> >;
}
}   // namespace f4m_142627f90
