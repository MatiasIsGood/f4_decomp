// src/f4staging/f4blk_142630000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdexcept>
#include <stdint.h>
#include <memory>
#include <utility>

// @f4 0x142631020
namespace f4m_142631020 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void FUN_1425991f0(void* v); // std::vector::~vector

struct Vector_142631070
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void FUN_142599b00(); // std::vector::clear
    ~Vector_142631070() { FUN_1425991f0(this); }
};

struct Obj_142631070
{
    Vector_142631070 items;
    unsigned __int64 count;
    ~Obj_142631070();
};

void FUN_142595c90(Obj_142631070* self);

inline Obj_142631070::~Obj_142631070()
{
    if (items.empty())
        FUN_142595c90(this);
    else
        items.FUN_142599b00();
    count = 0;
}

void FUN_142631020(Obj_142631070* p)
{
    if (p)
    {
        p->~Obj_142631070();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142631020

// @f4 0x142631070
namespace f4m_142631070 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void FUN_1425991f0(void* v); // std::vector::~vector

struct Vector_142631070
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void FUN_142599b00(); // std::vector::clear
    ~Vector_142631070() { FUN_1425991f0(this); }
};

struct Obj_142631070
{
    Vector_142631070 items;
    unsigned __int64 count;
    ~Obj_142631070();
};

void FUN_142595c90(Obj_142631070* self);

inline Obj_142631070::~Obj_142631070()
{
    if (items.empty())
        FUN_142595c90(this);
    else
        items.FUN_142599b00();
    count = 0;
}

void FUN_142631070(Obj_142631070* p)
{
    if (p)
    {
        p->~Obj_142631070();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142631070

// @f4 0x1426310c0
namespace f4m_1426310c0 {
struct StringView {
  const char *text;
  size_t length;
};
struct ResponseValue {
  unsigned type;
  char metadata[20];
  StringView string;
  char children[32];
};
struct ArrayElements {
  size_t count;
  ResponseValue *items;
  ResponseValue *begin() const { return items; }
  ResponseValue *end() const { return items + count; }
};
struct ResponseNode {
  char header[48];
  ArrayElements elements;
};
int FUN_14269fb20(const ResponseNode *, const char *, const ResponseNode **,
                  unsigned);

struct ShortResponseStrings {
  StringView *first, *last, *limit;
  size_t count;
  StringView fixed[16];
  void FUN_142630670(size_t capacity);
  void FUN_142630710(size_t additional);
  void FUN_142632500(size_t needed);

  void reserve(size_t size) {
    if (size > (first != last ? size_t(limit - first) : 16) &&
        size_t(limit - first) < size) {
      if (size > size_t(-1) / sizeof(StringView))
        std::_Xlength_error("vector<T> too long");
      FUN_142630670(size);
    }
  }
  void appendDynamic(const StringView &value) {
    if (&value < last && first <= &value) {
      const size_t index = &value - first;
      if (last == limit)
        FUN_142630710(1);
      const StringView &existing = first[index];
      new (last) StringView(existing);
    } else {
      if (last == limit)
        FUN_142630710(1);
      new (last) StringView(value);
    }
    ++last;
    count = last - first;
  }
  void push(const StringView &value) {
    if (first != last) {
      appendDynamic(value);
    } else {
      const size_t next = count + 1;
      if (next > 16) {
        FUN_142632500(next);
        appendDynamic(value);
      } else {
        new (fixed + (next - 1)) StringView(value);
        ++count;
      }
    }
  }
};
int FUN_1426310c0(const ResponseNode *root, const char *key,
                  ShortResponseStrings *output) {
  if (output->first != output->last)
    output->last = output->first;
  output->count = 0;
  const ResponseNode *array;
  int result = FUN_14269fb20(root, key, &array, 2);
  if (result == 0) {
    ResponseValue *item = array->elements.begin();
    output->reserve(array->elements.count);
    for (; item != array->elements.end(); ++item) {
      if (item->type != 3)
        return 26;
      StringView value = item->string;
      output->push(value);
    }
  }
  return result;
}
}   // namespace f4m_1426310c0

// @f4 0x1426312d0
namespace f4m_1426312d0 {
struct BufferBlock
{
    void* owner;
    BufferBlock* next;
    uint8_t* readPosition;
    uint8_t* writePosition;
    uint8_t storage[0x400];

    BufferBlock() : owner(0), next(0), readPosition(0), writePosition(0) {}
};

extern void* (*DAT_1465a34b8)(size_t bytes);

BufferBlock* FUN_1426312d0()
{
    void* storage = DAT_1465a34b8(sizeof(BufferBlock));
    return storage ? new (storage) BufferBlock : 0;
}
}   // namespace f4m_1426312d0

// @f4 0x142631340
namespace f4m_142631340 {
// A bnet string with a 32-character inline buffer (FixedString<char, 32>); its move constructor is FUN_14261ae50.
struct FixedString32_142631340;

FixedString32_142631340* FUN_14261ae50(FixedString32_142631340* a_this, FixedString32_142631340& a_source);

struct FixedString32_142631340 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString32_142631340(FixedString32_142631340&& a_source) { FUN_14261ae50(this, a_source); }
};

// Move-constructs a string into the memory at a_memory; returns it, or null when a_memory is null.
FixedString32_142631340* FUN_142631340(void* a_memory, FixedString32_142631340&& a_source)
{
    return new (a_memory) FixedString32_142631340(static_cast<FixedString32_142631340&&>(a_source));
}
}   // namespace f4m_142631340

// @f4 0x142631380
namespace f4m_142631380 {
struct MovePair_142631380 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142631380& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142631380 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142631380 pair;

    void FUN_142631380(MovePair_142631380* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142631380::FUN_142631380(MovePair_142631380* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142631380

// @f4 0x1426313d0
namespace f4m_1426313d0 {
namespace bnet {

class BaseTarget_1426313d0 {};
class DerivedSource_1426313d0 : public BaseTarget_1426313d0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426313d0> FUN_1426313d0(
    bnet::UniquePtr<bnet::DerivedSource_1426313d0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426313d0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426313d0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426313d0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426313d0>(static_cast<bnet::BaseTarget_1426313d0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426313d0

// @f4 0x142631400
namespace f4m_142631400 {
extern const char DAT_1425fbb30[];
void FUN_1426313d0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142631400(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1426313d0(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_142631400

// @f4 0x142631430
namespace f4m_142631430 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142631430

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_1425bf7b0(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_142631430(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_1425bf7b0(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_1425bf7b0(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_1425bf7b0(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_1425bf7b0(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142631430

// @f4 0x1426315f0
namespace f4m_1426315f0 {
// A bnet string with a 32-character inline buffer (FixedString<char, 32>); its move constructor is FUN_14261ae50.
struct FixedString32_142631340;

FixedString32_142631340* FUN_14261ae50(FixedString32_142631340* a_this, FixedString32_142631340& a_source);

struct FixedString32_142631340 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString32_142631340(FixedString32_142631340&& a_source) { FUN_14261ae50(this, a_source); }
};

// The string's allocator (stateless, without a construct member of its own).
struct StringAllocator_1426315f0
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the string at
// a_where, moved from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_1426315f0(std::_Wrap_int, StringAllocator_1426315f0&, FixedString32_142631340* a_where, FixedString32_142631340&& a_value)
{
    ::new (static_cast<void*>(a_where)) FixedString32_142631340(std::forward<FixedString32_142631340>(a_value));
}
}   // namespace f4m_1426315f0

// @f4 0x142631630
namespace f4m_142631630 {
extern void (*DAT_1465a34c0)(void*);

template<class Char> struct DynamicCharacters {
    Char* first;
    Char* last;
    Char* limit;

    void Release() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class Char, size_t N, bool Expand, bool Terminate, class Alloc>
class FixedString {
public:
    DynamicCharacters<Char> heap;
    size_t length;
    Char local[N];
    private:
    void Append(const Char*, size_t);
public:
    size_t Capacity() const { return heap.limit - heap.first; }
    const Char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    FixedString& operator=(FixedString&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
}}}
typedef bnet::_impl::_detail::FixedString<char, 32, true, true, bnet::_impl::StdAllocator<char> > String;
static_assert(sizeof(String) == 64, "fixed string stride");

// src: the bound append helper and the forward traversal of consecutive string objects.
String* FUN_142631630(String* first, String* last, String* destination)
{
    for (; first != last; ++first, ++destination)
        *destination = std::move(*first);
    return destination;
}
}   // namespace f4m_142631630

// @f4 0x142631710
namespace f4m_142631710 {
struct Tag
{
};
void FUN_1426317b0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_142631710(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426317b0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142631710

// @f4 0x142631750
namespace f4m_142631750 {
void FUN_14258ae10(void*, uint64_t*);

void FUN_142631750(uint64_t* first, uint64_t count, void* alloc)
{
    uint64_t* last = first;
    try
    {
        for (; 0 < count; first = first + 8, --count)
        {
            if (first != 0)
            {
                *first = 0;
                first[1] = 0;
                first[2] = 0;
                first[3] = 0;
                *(uint8_t*)(first + 4) = 0;
                *(first + 1) = *first;
            }
        }
    }
    catch (...)
    {
        for (; last != first; last = last + 8)
        {
            FUN_14258ae10(alloc, last);
        }
        throw;
    }
}
}   // namespace f4m_142631750

// @f4 0x1426317b0
namespace f4m_1426317b0 {
// Move-constructs a range of fixed-size strings into uninitialized storage (uninitialized move),
// destroying the already built strings if a constructor throws. Returns the end of the destination.
// src: names from shared map: bnet::_impl::_detail::FixedString<char,32,1,1,StdAllocator<char>> move ctor; reasoned: FUN_1426317b0
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, bool A, bool B, class Al> class FixedString {
public:
    __int64 data[8];
    FixedString(FixedString&& o);
    ~FixedString();
};
}
} }
typedef bnet::_impl::_detail::FixedString<char, 32, true, true, bnet::_impl::StdAllocator<char> > Str;
void FUN_14258ae10(void* al, Str* p);
inline void construct(Str* where, Str&& v) { ::new ((void*)where) Str(static_cast<Str&&>(v)); }

Str* FUN_1426317b0(Str* first, Str* last, Str* dest, void* al)
{
    Str* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Str&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            FUN_14258ae10(al, next);
        throw;
    }
    return dest;
}
}   // namespace f4m_1426317b0

// @f4 0x142631810
namespace f4m_142631810 {
struct Tag
{
};
void FUN_142631750(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_142631810(void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_142631750(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_142631810

// @f4 0x142631830
namespace f4m_142631830 {
// FUN_142631830: passes its four arguments on to FUN_1426317b0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142631830 {
};

void FUN_1426317b0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142631830 a_tag);

void FUN_142631830(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142631830 tag;
    FUN_1426317b0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142631830

// @f4 0x1426318a0
namespace f4m_1426318a0 {
class Value_FUN_14261ae50
{
public:
    Value_FUN_14261ae50(const Value_FUN_14261ae50& other);
    char data[0x40];
};

class Allocator_1426318a0
{
public:
    void FUN_1426318a0(Value_FUN_14261ae50* p, const Value_FUN_14261ae50& v);
};

void Allocator_1426318a0::FUN_1426318a0(Value_FUN_14261ae50* p, const Value_FUN_14261ae50& v)
{
    ::new (p) Value_FUN_14261ae50(v);
}
}   // namespace f4m_1426318a0

// @f4 0x1426318d0
namespace f4m_1426318d0 {
namespace bnet {
namespace _impl {
template <typename T>
class StdAllocator {};
namespace _detail {
template <typename CharT, int N, int A, int B, typename Alloc>
class FixedString {
public:
    FixedString(FixedString&& other);
};
}
}
}

void FUN_1426318d0(void*, bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >* dest,
                   bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&& src) {
    ::new (static_cast<void*>(dest)) bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >(static_cast<bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&&>(src));
}
}   // namespace f4m_1426318d0

// @f4 0x142631970
namespace f4m_142631970 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142631970;
void FUN_14260e0f0(SmallVec_142631970* self, size_t cap);
void FUN_142610640(SmallVec_142631970* self, const char* const* val);

struct SmallVec_142631970 {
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

struct CbSlot_142631970 {
    uint8_t unk00[0x18];
    ~CbSlot_142631970();
};

struct CbBase_142631970 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142631970 Clone() const;
};

struct Member215d8_142631970;
void FUN_142674c80(Member215d8_142631970* self);
struct Member215d8_142631970 {
    uint8_t unk00[0x1070];
    Member215d8_142631970() { FUN_142674c80(this); }
    ~Member215d8_142631970();
};

struct HttpRequestBase_142631970;
void FUN_14267e320(HttpRequestBase_142631970* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142631970 {
    virtual ~HttpRequestBase_142631970();
    uint8_t unk08[0x1158];
    SmallVec_142631970 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142631970(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142632090 { void AddUserAgentHeader(const void* globalInfo); };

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

template <class Cb>
class HttpRequest : public HttpRequestBase_142631970 {
public:
    Member215d8_142631970 m_215d8;
    CbSlot_142631970 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142631970& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142631970& cb, bool a7)
    : HttpRequestBase_142631970(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142632090*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142631970

// @f4 0x142631b70
namespace f4m_142631b70 {
// FUN_142631b70: releases a buffer-backed vector: empties it, resets its counter and frees its
// storage through the installed free callback.

extern void (*DAT_1465a34c0)(void* a_block);

struct CallbackVector
{
    void FUN_142631b70();

    char* begin;
    char* end;
    char* capacityEnd;
    unsigned long long counter;
};

void CallbackVector::FUN_142631b70()
{
    char* first = begin;
    if (first != end) {
        end = first;
    }
    counter = 0;
    if (first) {
        DAT_1465a34c0(first);
        begin = 0;
        end = 0;
        capacityEnd = 0;
    }
}
}   // namespace f4m_142631b70

// @f4 0x142631bc0
namespace f4m_142631bc0 {
extern "C" {
    extern void* DAT_1430551f8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142631bc0 {
    ~Member_142631bc0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142631bc0 {
    void* vftable;
    ~Base_142631bc0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142631bc0 : public Base_142631bc0 {
    char unk08[0x215d0];
    Member_142631bc0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142631bc0();
};

// src: PDB 1.10.155
HttpRequest_142631bc0::~HttpRequest_142631bc0() {
    vftable = &DAT_1430551f8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142631bc0

// @f4 0x142631c20
namespace f4m_142631c20 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142631c20(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142631c20

// @f4 0x142631c60
namespace f4m_142631c60 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142631c60(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142631c60

// @f4 0x142631ca0
namespace f4m_142631ca0 {
extern "C" {
    extern void* DAT_1430551f8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142631ca0 {
    ~Member_142631ca0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142631ca0 {
    void* vftable;
    ~Base_142631ca0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142631ca0 : public Base_142631ca0 {
    char unk08[0x215d0];
    Member_142631ca0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142631ca0();
};

// src: PDB 1.10.155
HttpRequest_142631ca0::~HttpRequest_142631ca0() {
    vftable = &DAT_1430551f8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142631ca0

// @f4 0x142631d00
namespace f4m_142631d00 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_1425bf7b0(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_142631d00(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_1425bf7b0(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_142631d00

// @f4 0x142631d70
namespace f4m_142631d70 {
struct InlineBuffer;

void FUN_1425926e0(InlineBuffer* destination, InlineBuffer* source);
void FUN_1425bf7b0(InlineBuffer* destination, const char* data, size_t size);

struct InlineBuffer
{
    char* allocationBegin;
    char* cursor;
    char* allocationEnd;
    size_t size;
    char inlineData[32];

    void Clear()
    {
        size = 0;
        inlineData[0] = '\0';
        cursor = allocationBegin;
    }

    InlineBuffer* FUN_142631d70(InlineBuffer& source);
};

InlineBuffer* InlineBuffer::FUN_142631d70(InlineBuffer& source)
{
    Clear();
    if (source.allocationEnd - source.allocationBegin != 0)
    {
        FUN_1425926e0(this, &source);
        size = source.size;
    }
    else
    {
        FUN_1425bf7b0(this, source.inlineData, source.size);
    }
    source.Clear();
    return this;
}
}   // namespace f4m_142631d70

// @f4 0x142631de0
namespace f4m_142631de0 {
struct ManagedCallbackValue {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
ManagedCallbackValue* TransferManagedCallbackValue(ManagedCallbackValue* destination, ManagedCallbackValue* source)
{
    const ManagedCallbackValue::Release sourceRelease = source->release;
    const ManagedCallbackValue::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const ManagedCallbackValue::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142631de0

// @f4 0x142631f30
namespace f4m_142631f30 {
extern void FUN_142595c90(void*);
extern void FUN_142599b00(void*);
extern void FUN_1425991f0(void*);

struct SBase {
    ~SBase() {
        FUN_1425991f0(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            FUN_142595c90(this);
        } else {
            FUN_142599b00(this);
        }
        f18 = nullptr;
    }
};

void* FUN_142631f30(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace f4m_142631f30

// @f4 0x142631f90
namespace f4m_142631f90 {
extern "C" {
    extern void* DAT_1430551f8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142631f90 {
    ~Member_142631f90() {
        FUN_14260c2a0(this);
    }
};

struct Base_142631f90 {
    void* vftable;
    ~Base_142631f90() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142631f90 : public Base_142631f90 {
    char unk08[0x215d0];
    Member_142631f90 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142631f90() {
        vftable = &DAT_1430551f8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142631f90(HttpRequest_142631f90* p, unsigned int flags) {
    p->~HttpRequest_142631f90();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142631f90
