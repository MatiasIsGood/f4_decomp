// src/f4staging/f4blk_142630000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>
#include <memory>
#include <stdexcept>
#include <intrin.h>

// @f4 0x1426330e0
namespace f4m_1426330e0 {
namespace bnet
{
namespace _impl
{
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

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

namespace _impl
{
// src: PDB 1.10.155
template <int Capacity, int, int, class Allocator>
class FixedString
{
public:
    std::vector<char, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[Capacity];
};
}
typedef _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > FixedString32;
}

typedef std::vector<bnet::FixedString32, bnet::_impl::StdAllocator<bnet::FixedString32> > StringVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::FixedString32> > StringAlloc;

bnet::FixedString32* FUN_142631630(bnet::FixedString32* first, bnet::FixedString32* last, bnet::FixedString32* dest,
                                   std::_Nonscalar_ptr_iterator_tag tag);
void FUN_142631750(bnet::FixedString32* first, size_t count, StringAlloc& al, bnet::FixedString32* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::FixedString32* first, size_t count, StringAlloc& al)
{
    FUN_142631750(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

struct StringVector : StringVec
{
    void FUN_1425991f0(); // src: reasoned name: vector storage cleanup (_Tidy)
    void FUN_142599b00();
    void FUN_142597da0(bnet::FixedString32* first, bnet::FixedString32* last);
    void FUN_142632990(size_t count);
    void resize(size_t _Newsize);
};

// src: PDB 1.10.155
void StringVector::resize(size_t _Newsize)
{
    if (_Newsize < size())
    {
        bnet::FixedString32* newLast = this->_Myfirst + _Newsize;
        if (newLast == this->_Myfirst)
            FUN_142599b00();
        else if (newLast != this->_Mylast)
        {
            bnet::FixedString32* ptr = FUN_142631630(this->_Mylast, this->_Mylast, newLast, std::_Ptr_cat(this->_Mylast, newLast));
            FUN_142597da0(ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        size_t _Count = _Newsize - size();
        if (_Unused_capacity() < _Count)
        {
            if (max_size() - size() < _Count)
                _Xlen();
            size_t wanted = size() + _Count;
            size_t capacity = this->capacity();
            capacity = max_size() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < wanted)
                capacity = wanted;
            FUN_142632990(capacity);
        }
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            FUN_1425991f0();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_1426330e0

// @f4 0x142633310
namespace f4m_142633310 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426333a0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142633310(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426333a0);
}
}   // namespace f4m_142633310

// @f4 0x142633350
namespace f4m_142633350 {
typedef void (*FreeFn)(void*);
extern FreeFn DAT_1465a34c0;

struct FixedVectorHeader {
    void* m_first;
    void* m_last;
    void* m_end;
    unsigned __int64 m_size;
};

// src: reasoned
void FUN_142633350(FixedVectorHeader* aVector)
{
    if (aVector != nullptr) {
        void* first = aVector->m_first;
        if (first != aVector->m_last) {
            aVector->m_last = first;
        }
        aVector->m_size = 0;
        if (first != nullptr) {
            DAT_1465a34c0(first);
            aVector->m_first = nullptr;
            aVector->m_last = nullptr;
            aVector->m_end = nullptr;
        }
        DAT_1465a34c0(aVector);
    }
}
}   // namespace f4m_142633350

// @f4 0x1426333a0
namespace f4m_1426333a0 {
typedef void (*DataReleaser)(void* data);

extern "C" DataReleaser DAT_1465a34c0;

struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

void FUN_1426333a0(ArrayBuffer* object)
{
    if (object == NULL)
        return;
    void* data = object->data;
    if (data != object->end)
        object->end = data;
    object->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        object->data = NULL;
        object->end = NULL;
        object->capacity = NULL;
    }
    DAT_1465a34c0(object);
}
}   // namespace f4m_1426333a0

// @f4 0x1426333f0
namespace f4m_1426333f0 {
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

struct SmallResponseStrings {
  StringView *first, *last, *limit;
  size_t count;
  StringView fixed[8];
  void FUN_142630670(size_t capacity);
  void FUN_142630710(size_t additional);
  void FUN_142634260(size_t needed);

  void reserve(size_t size) {
    if (size > (first != last ? size_t(limit - first) : 8) &&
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
      if (next > 8) {
        FUN_142634260(next);
        appendDynamic(value);
      } else {
        new (fixed + (next - 1)) StringView(value);
        ++count;
      }
    }
  }
};
int FUN_1426333f0(const ResponseNode *root, const char *key,
                  SmallResponseStrings *output) {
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
}   // namespace f4m_1426333f0

// @f4 0x142633600
namespace f4m_142633600 {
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

// Allocates a 0x48-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* FUN_142633600()
{
    void* memory = DAT_1465a34b8(0x48);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_142633600

// @f4 0x142633660
namespace f4m_142633660 {
struct MovePair_142633660 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142633660& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142633660 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142633660 pair;

    void FUN_142633660(MovePair_142633660* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142633660::FUN_142633660(MovePair_142633660* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142633660

// @f4 0x1426336b0
namespace f4m_1426336b0 {
namespace bnet {

class BaseTarget_1426336b0 {};
class DerivedSource_1426336b0 : public BaseTarget_1426336b0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426336b0> FUN_1426336b0(
    bnet::UniquePtr<bnet::DerivedSource_1426336b0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426336b0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426336b0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426336b0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426336b0>(static_cast<bnet::BaseTarget_1426336b0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426336b0

// @f4 0x1426336e0
namespace f4m_1426336e0 {
struct Request1426336e0;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426336b0(Request1426336e0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426336e0 {
    Request1426336e0* FUN_1426336e0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request1426336e0* Request1426336e0::FUN_1426336e0(void* name, void* unused, void* context)
{
    FUN_1426336b0(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_1426336e0

// @f4 0x1426337f0
namespace f4m_1426337f0 {
// src: PDB 1.10.155 0x1426337f0
void FUN_1426337f0(unsigned int* first, unsigned __int64 count)
{
    try {
        for (; count != 0; --count, ++first) {
            if (first != 0)
                *first = 0;
        }
    } catch (...) {
        throw;
    }
}
}   // namespace f4m_1426337f0

// @f4 0x142633820
namespace f4m_142633820 {
struct Tag
{
};
void FUN_1426337f0(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void FUN_142633820(void* apA, void* apB, void* apC)
{
	FUN_1426337f0(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_142633820

// @f4 0x142633840
namespace f4m_142633840 {
struct Tag
{
};
void FUN_1426337f0(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void FUN_142633840(void* apA, void* apB, void* apC)
{
	FUN_1426337f0(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_142633840

// @f4 0x1426338a0
namespace f4m_1426338a0 {
struct Empty {};

void* FUN_142633720(void* a, void* b, void* c, Empty d);

void* FUN_1426338a0(void* a, void* b, void* c, Empty d)
{
    if (a != b)
    {
        return FUN_142633720(a, b, c, d);
    }
    return c;
}
}   // namespace f4m_1426338a0

// @f4 0x1426338c0
namespace f4m_1426338c0 {
// src: PC_PDB_2019 0x1426338c0
struct UnwindBase
{
	~UnwindBase();
};

struct FixedVectorImpl2_1426338c0 : UnwindBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426338c0();
};

void FUN_142594e60(void* apThis);

FixedVectorImpl2_1426338c0::FixedVectorImpl2_1426338c0()
{
	m_p0 = 0;
	m_p1 = 0;
	m_p2 = 0;
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142594e60(this);
}
}   // namespace f4m_1426338c0

// @f4 0x142633900
namespace f4m_142633900 {
// src: PC_PDB_2019 0x142633900
struct UnwindBase
{
	~UnwindBase();
};

struct FixedVectorImpl2_142633900 : UnwindBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142633900();
};

void FUN_142594e60(void* apThis);

FixedVectorImpl2_142633900::FixedVectorImpl2_142633900()
{
	m_p0 = 0;
	m_p1 = 0;
	m_p2 = 0;
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142594e60(this);
}
}   // namespace f4m_142633900

// @f4 0x142633960
namespace f4m_142633960 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142633960;
void FUN_14260e0f0(SmallVec_142633960* self, size_t cap);
void FUN_142610640(SmallVec_142633960* self, const char* const* val);

struct SmallVec_142633960 {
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

struct CbSlot_142633960 {
    uint8_t unk00[0x18];
    ~CbSlot_142633960();
};

struct CbBase_142633960 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142633960 Clone() const;
};

struct Member215d8_142633960;
void FUN_142674c80(Member215d8_142633960* self);
struct Member215d8_142633960 {
    uint8_t unk00[0x1070];
    Member215d8_142633960() { FUN_142674c80(this); }
    ~Member215d8_142633960();
};

struct HttpRequestBase_142633960;
void FUN_14267e320(HttpRequestBase_142633960* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142633960 {
    virtual ~HttpRequestBase_142633960();
    uint8_t unk08[0x1158];
    SmallVec_142633960 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142633960(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142633f00 { void AddUserAgentHeader(const void* globalInfo); };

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
enum Platform { kZero = 0 };
template <class Cb>
class HttpRequest : public HttpRequestBase_142633960 {
public:
    Member215d8_142633960 m_215d8;
    CbSlot_142633960 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142633960& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::Platform, 10, 1, bnet::_impl::StdAllocator<bnet::Platform> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142633960& cb, bool a7)
    : HttpRequestBase_142633960(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142633f00*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142633960

// @f4 0x142633a70
namespace f4m_142633a70 {
struct ListPlatformsRequest
{
    void* vtable;
};

extern char DAT_1430556d8;

void FUN_142633960(ListPlatformsRequest* self, int kind, void* params, const char* path, int flags,
                   void* context, bool retry);
void FUN_14267e800(ListPlatformsRequest* self);
void FUN_14267e8f0(ListPlatformsRequest* self);

// src: RTTI
ListPlatformsRequest* ListPlatformsRequest_ctor(ListPlatformsRequest* self, void* params, void* context)
{
    try {
        FUN_142633960(self, 6, params, "/ugc-static/list/platforms", 0, context, false);
    } catch (...) {
        FUN_14267e8f0(self);
        throw;
    }
    self->vtable = &DAT_1430556d8;
    try {
        FUN_14267e800(self);
        FUN_14267e8f0(self);
    } catch (...) {
        FUN_14267e800(self);
        throw;
    }
    return self;
}
}   // namespace f4m_142633a70

// @f4 0x142633ae0
namespace f4m_142633ae0 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void FUN_142633ae0(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_142633ae0

// @f4 0x142633b30
namespace f4m_142633b30 {
extern "C" {
    extern void* DAT_143055658;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142633b30 {
    ~Member_142633b30() {
        FUN_14260c2a0(this);
    }
};

struct Base_142633b30 {
    void* vftable;
    ~Base_142633b30() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142633b30 : public Base_142633b30 {
    char unk08[0x215d0];
    Member_142633b30 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142633b30();
};

// src: PDB 1.10.155
HttpRequest_142633b30::~HttpRequest_142633b30() {
    vftable = &DAT_143055658;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142633b30

// @f4 0x142633b90
namespace f4m_142633b90 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142633b90(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142633b90

// @f4 0x142633bd0
namespace f4m_142633bd0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142633bd0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142633bd0

// @f4 0x142633c10
namespace f4m_142633c10 {
extern "C" {
    extern void* DAT_143055658;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142633c10 {
    ~Member_142633c10() {
        FUN_14260c2a0(this);
    }
};

struct Base_142633c10 {
    void* vftable;
    ~Base_142633c10() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142633c10 : public Base_142633c10 {
    char unk08[0x215d0];
    Member_142633c10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142633c10();
};

// src: PDB 1.10.155
HttpRequest_142633c10::~HttpRequest_142633c10() {
    vftable = &DAT_143055658;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142633c10

// @f4 0x142633c70
namespace f4m_142633c70 {
struct CallbackOwnedPointer142633c70 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142633c70* MoveCallbackOwnedPointer_142633c70(CallbackOwnedPointer142633c70* destination, CallbackOwnedPointer142633c70* source)
{
    const CallbackOwnedPointer142633c70::Release sourceRelease = source->release;
    const CallbackOwnedPointer142633c70::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142633c70::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142633c70

// @f4 0x142633da0
namespace f4m_142633da0 {
extern "C" void FUN_140003110(void* ptr);
extern "C" void* DAT_1465a34c0;

struct Cls_142633da0 {
    void* data;
    void* end;
    void* unk10;
    void* unk18;
};

extern "C" Cls_142633da0* FUN_142633da0(Cls_142633da0* self, uint32_t flags)
{
    void* p = self->data;
    if (p != self->end) {
        self->end = p;
    }
    self->unk18 = nullptr;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->data = nullptr;
        self->end = nullptr;
        self->unk10 = nullptr;
    }
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142633da0

// @f4 0x142633e00
namespace f4m_142633e00 {
extern "C" {
    extern void* DAT_143055658;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142633e00 {
    ~Member_142633e00() {
        FUN_14260c2a0(this);
    }
};

struct Base_142633e00 {
    void* vftable;
    ~Base_142633e00() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142633e00 : public Base_142633e00 {
    char unk08[0x215d0];
    Member_142633e00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142633e00() {
        vftable = &DAT_143055658;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142633e00(HttpRequest_142633e00* p, unsigned int flags) {
    p->~HttpRequest_142633e00();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142633e00

// @f4 0x142633e80
namespace f4m_142633e80 {
// HttpRequest vftable installed while the base subobjects are destroyed.  // src: PDB 1.10.155
extern const unsigned char DAT_143055658[];

extern "C" {
// MemoryManager deallocation used by the deleting destructor path.
void FUN_140003110(void* block);
// bnet::BaseHttpRequest::~BaseHttpRequest  // src: PDB 1.10.155
void FUN_14260c030(void* self);
// bnet::_impl::JsonBuilder::~JsonBuilder  // src: PDB 1.10.155
void FUN_14260c2a0(void* self);
}

// bnet::Ugc::ListPlatformsRequest layout.  // src: PDB 1.10.155
struct ListPlatformsRequest {
    const unsigned char* vftable;                       // 0x0000
    char pad0[0x215d8 - 0x08];                          // 0x0008
    char jsonBuilder[0x22648 - 0x215d8];                // 0x215d8
    void* callbackArgument;                             // 0x22648
    void* callbackFunction;                             // 0x22650
};

// bnet::Ugc::ListPlatformsRequest::`vector_deleting_destructor'  // src: PDB 1.10.155
ListPlatformsRequest* FUN_142633e80(ListPlatformsRequest* self, int flags)
{
    try {
        self->vftable = DAT_143055658;

        void (*callback)(void*) = (void (*)(void*))self->callbackFunction;
        if (callback != nullptr)
            callback(self->callbackArgument);
        self->callbackArgument = nullptr;

        FUN_14260c2a0(&self->jsonBuilder);
        __nop();
        FUN_14260c030(self);

        if ((flags & 1) != 0)
            FUN_140003110(self);

        return self;
    } catch (...) {
        FUN_140003110(self);
        throw;
    }
}
}   // namespace f4m_142633e80
