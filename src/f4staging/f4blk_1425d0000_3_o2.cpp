// src/f4staging/f4blk_1425d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <vector>
#include "BSTArray.h"

// @f4 0x1425d31e0
namespace f4m_1425d31e0 {
extern void (*DAT_142c176f8)(void *);
extern const char *FUN_1425acaf0(int language);

namespace bnet {
enum Platform : int;
namespace _impl {
template <class T> class StdAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  void deallocate(T *, size_t);
  T *allocate(size_t);
};
namespace _detail {
template <class T, int Capacity, int Dynamic, int Validate, class Alloc>
class FixedString {
  std::vector<T, Alloc> m_dynamicBuffer;
  size_t m_length;
  T m_buffer[Capacity];
  void Append(const T *);

public:
  FixedString() : m_length(0) {
    m_buffer[0] = 0;
    DAT_142c176f8(&m_dynamicBuffer);
    m_dynamicBuffer.clear();
  }
  FixedString(const T *value) : m_length(0) {
    m_buffer[0] = 0;
    DAT_142c176f8(&m_dynamicBuffer);
    m_dynamicBuffer.clear();
    Append(value);
  }
};
} // namespace _detail
template <int N, int D = 1, int V = 1, class A = StdAllocator<char>>
class FixedString : public _detail::FixedString<char, N, D, V, A> {
  typedef _detail::FixedString<char, N, D, V, A> Base;

public:
  FixedString() {}
  FixedString(const char *s) : Base(s) {}
};
template <class T, int N, int Dynamic = 1, class A = StdAllocator<T>>
class FixedVector : private std::vector<T, A> {
  size_t m_size;
  unsigned char m_buffer[sizeof(T) * N];
  void CopyStaticToDynamic(size_t newSize);

public:
  FixedVector() : m_size(0) {}
  ~FixedVector();
  void PushBack(const T &value) {
    if (!this->empty()) {
      this->std::vector<T, A>::push_back(value);
      m_size = this->size();
    } else {
      size_t n = m_size + 1;
      if (n > N) {
        CopyStaticToDynamic(n);
        this->std::vector<T, A>::push_back(value);
        m_size = this->size();
      } else {
        ::new (m_buffer + (n - 1) * sizeof(T)) T(value);
        ++m_size;
      }
    }
  }
};
} // namespace _impl
template <class T, int> struct Optional {
  T m_value;
  bool m_set;
  Optional() : m_set(false) {}
};
class UgcCreationInfo {
  _impl::FixedString<128> m_title;
  _impl::FixedString<512, 1, 0> m_description;
  bool m_notesSet;
  _impl::FixedString<256> m_notes;
  _impl::FixedVector<_impl::FixedString<64>, 40> m_categories;
  bool m_langSet;
  _impl::FixedString<50> m_lang;
  bool m_productNameSet;
  _impl::FixedString<128> m_productName;
  _impl::FixedVector<Platform, 10> m_platforms;
  _impl::FixedVector<_impl::FixedString<10>, 16> m_requiredMods;
  _impl::FixedVector<_impl::FixedString<32>, 16> m_requiredDlcs;
  Optional<bool, 1> m_wip, m_cc_isCreationClubContent, m_isBundle;
  _impl::FixedString<96> m_cc_authorEmail;

public:
  UgcCreationInfo(const char *, const char *, Platform);
};

// src: PC_PDB_2019 0x1425d31e0
UgcCreationInfo::UgcCreationInfo(const char *title, const char *description,
                                 Platform platform)
    : m_title(title), m_description(description), m_notesSet(false),
      m_langSet(false), m_lang(FUN_1425acaf0(2)), m_productNameSet(false) {
  m_platforms.PushBack(platform);
}
} // namespace bnet
}   // namespace f4m_1425d31e0

// @f4 0x1425d3450
namespace f4m_1425d3450 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1425d3450();
};

void ObjectStub::FUN_1425d3450()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1425d3450

// @f4 0x1425d34a0
namespace f4m_1425d34a0 {
extern "C" void FUN_1425d34a0(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace f4m_1425d34a0

// @f4 0x1425d34f0
namespace f4m_1425d34f0 {
// src: placeholder name FUN_1425d34f0 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425d34f0)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void FUN_142597100(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { FUN_142597100(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

extern void *DAT_14303b1d0;

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    void *vtable;
    ~BSAsyncRequestBase() { vtable = &DAT_14303b1d0; }
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void FUN_1425d34f0(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425d34f0

// @f4 0x1425d3570
namespace f4m_1425d3570 {
// src: placeholder name FUN_1425d3570 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425d3570)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void FUN_142597100(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { FUN_142597100(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

extern void *DAT_14303b1d0;

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    void *vtable;
    ~BSAsyncRequestBase() { vtable = &DAT_14303b1d0; }
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void FUN_1425d3570(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425d3570

// @f4 0x1425d35f0
namespace f4m_1425d35f0 {
// src: placeholder name FUN_1425d35f0 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425d35f0)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void FUN_142597100(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { FUN_142597100(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

extern void *DAT_14303b1d0;

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    void *vtable;
    ~BSAsyncRequestBase() { vtable = &DAT_14303b1d0; }
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void FUN_1425d35f0(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425d35f0

// @f4 0x1425d3670
namespace f4m_1425d3670 {
// src: placeholder name FUN_1425d3670 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425d3670)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void FUN_142597100(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { FUN_142597100(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

extern void *DAT_14303b1d0;

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    void *vtable;
    ~BSAsyncRequestBase() { vtable = &DAT_14303b1d0; }
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void FUN_1425d3670(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425d3670

// @f4 0x1425d36f0
namespace f4m_1425d36f0 {
namespace bnet { namespace VCCS { namespace Fulfillment { enum EntitlementId { EntitlementId_dummy }; } } }

struct BSTArrayHeapAllocator_FUN_141b11250 : BSTArrayHeapAllocator
{
    ~BSTArrayHeapAllocator_FUN_141b11250();
};

struct BSTArrayBase_FUN_141b10fc0 : BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0();
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray();
};

// src: PC_PDB_2019 0x1425d36f0
template <>
BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>::~BSTArray()
{
    if (data)
    {
        Deallocate();
        size = 0;
    }
}

template class BSTArray<bnet::VCCS::Fulfillment::EntitlementId, BSTArrayHeapAllocator>;
}   // namespace f4m_1425d36f0

// @f4 0x1425d3730
namespace f4m_1425d3730 {
extern "C" {
    extern void* DAT_1430484f0;
    extern void* DAT_143038348;
}

struct CallbackBase_1425d3730 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d3730() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d3730 : public CallbackBase_1425d3730 {
    ~Callback_1425d3730();
};

// src: PC_PDB_2019 0x1425d3730
Callback_1425d3730::~Callback_1425d3730() {
    vftable = &DAT_1430484f0;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425d3730

// @f4 0x1425d3780
namespace f4m_1425d3780 {
extern "C" {
    extern void* DAT_143048758;
    extern void* DAT_143038348;
}

struct CallbackBase_1425d3780 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d3780() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d3780 : public CallbackBase_1425d3780 {
    ~Callback_1425d3780();
};

// src: PC_PDB_2019 0x1425d3780
Callback_1425d3780::~Callback_1425d3780() {
    vftable = &DAT_143048758;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425d3780

// @f4 0x1425d37d0
namespace f4m_1425d37d0 {
extern "C" {
    extern void* DAT_143048460;
    extern void* DAT_143038348;
}

struct CallbackBase_1425d37d0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d37d0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d37d0 : public CallbackBase_1425d37d0 {
    ~Callback_1425d37d0();
};

// src: PC_PDB_2019 0x1425d37d0
Callback_1425d37d0::~Callback_1425d37d0() {
    vftable = &DAT_143048460;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425d37d0

// @f4 0x1425d3820
namespace f4m_1425d3820 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425d3820(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425d3820

// @f4 0x1425d3830
namespace f4m_1425d3830 {
extern "C" {
    extern void* DAT_14303b6e0;
    extern void* DAT_143038348;
}

struct CallbackBase_1425d3830 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d3830() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d3830 : public CallbackBase_1425d3830 {
    ~Callback_1425d3830();
};

// src: PC_PDB_2019 0x1425d3830
Callback_1425d3830::~Callback_1425d3830() {
    vftable = &DAT_14303b6e0;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425d3830

// @f4 0x1425d3880
namespace f4m_1425d3880 {
extern "C" {
    extern void* DAT_1430484f0;
    extern void* DAT_143038348;
}

struct CallbackBase_1425d3880 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d3880() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d3880 : public CallbackBase_1425d3880 {
    ~Callback_1425d3880();
};

// src: PC_PDB_2019 0x1425d3880
Callback_1425d3880::~Callback_1425d3880() {
    vftable = &DAT_1430484f0;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425d3880

// @f4 0x1425d38d0
namespace f4m_1425d38d0 {
extern "C" {
    extern void* DAT_143048758;
    extern void* DAT_143038348;
}

struct CallbackBase_1425d38d0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d38d0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d38d0 : public CallbackBase_1425d38d0 {
    ~Callback_1425d38d0();
};

// src: PC_PDB_2019 0x1425d38d0
Callback_1425d38d0::~Callback_1425d38d0() {
    vftable = &DAT_143048758;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425d38d0

// @f4 0x1425d3920
namespace f4m_1425d3920 {
extern "C" {
    extern void* DAT_143048460;
    extern void* DAT_143038348;
}

struct CallbackBase_1425d3920 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d3920() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d3920 : public CallbackBase_1425d3920 {
    ~Callback_1425d3920();
};

// src: PC_PDB_2019 0x1425d3920
Callback_1425d3920::~Callback_1425d3920() {
    vftable = &DAT_143048460;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425d3920

// @f4 0x1425d3970
namespace f4m_1425d3970 {
extern "C" {
    extern void* DAT_14303b380;
    extern void* DAT_143038348;
}

struct CallbackBase_1425d3970 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d3970() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d3970 : public CallbackBase_1425d3970 {
    ~Callback_1425d3970();
};

// src: PC_PDB_2019 0x1425d3970
Callback_1425d3970::~Callback_1425d3970() {
    vftable = &DAT_14303b380;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425d3970

// @f4 0x1425d39c0
namespace f4m_1425d39c0 {
extern "C" {
    extern void* DAT_14303b270;
    extern void* DAT_143038348;
}

struct CallbackBase_1425d39c0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d39c0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d39c0 : public CallbackBase_1425d39c0 {
    ~Callback_1425d39c0();
};

// src: PC_PDB_2019 0x1425d39c0
Callback_1425d39c0::~Callback_1425d39c0() {
    vftable = &DAT_14303b270;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425d39c0

// @f4 0x1425d3a10
namespace f4m_1425d3a10 {
extern "C" {
    extern void* DAT_14303b780;
    extern void* DAT_143038348;
}

struct CallbackBase_1425d3a10 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d3a10() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d3a10 : public CallbackBase_1425d3a10 {
    ~Callback_1425d3a10();
};

// src: PC_PDB_2019 0x1425d3a10
Callback_1425d3a10::~Callback_1425d3a10() {
    vftable = &DAT_14303b780;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425d3a10

// @f4 0x1425d3a60
namespace f4m_1425d3a60 {
extern "C" {
    extern void* DAT_14303b608;
    extern void* DAT_143038348;
}

struct CallbackBase_1425d3a60 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425d3a60() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425d3a60 : public CallbackBase_1425d3a60 {
    ~Callback_1425d3a60();
};

// src: PC_PDB_2019 0x1425d3a60
Callback_1425d3a60::~Callback_1425d3a60() {
    vftable = &DAT_14303b608;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425d3a60

// @f4 0x1425d3ab0
namespace f4m_1425d3ab0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3ab0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3ab0

// @f4 0x1425d3af0
namespace f4m_1425d3af0 {
struct CallbackResource
{
    void* resource;
    void (*release)(void* resource);

    void FUN_1425d3af0();
};

void CallbackResource::FUN_1425d3af0()
{
    if (release)
        release(resource);
    resource = 0;
}
}   // namespace f4m_1425d3af0

// @f4 0x1425d3b30
namespace f4m_1425d3b30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3b30(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3b30

// @f4 0x1425d3b70
namespace f4m_1425d3b70 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3b70(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3b70

// @f4 0x1425d3bb0
namespace f4m_1425d3bb0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3bb0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3bb0

// @f4 0x1425d3bf0
namespace f4m_1425d3bf0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3bf0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3bf0

// @f4 0x1425d3c30
namespace f4m_1425d3c30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3c30(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3c30

// @f4 0x1425d3c70
namespace f4m_1425d3c70 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3c70(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3c70

// @f4 0x1425d3cb0
namespace f4m_1425d3cb0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3cb0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3cb0

// @f4 0x1425d3cf0
namespace f4m_1425d3cf0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3cf0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3cf0

// @f4 0x1425d3d30
namespace f4m_1425d3d30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3d30(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3d30

// @f4 0x1425d3d70
namespace f4m_1425d3d70 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3d70(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3d70

// @f4 0x1425d3db0
namespace f4m_1425d3db0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3db0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3db0

// @f4 0x1425d3df0
namespace f4m_1425d3df0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3df0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3df0

// @f4 0x1425d3e30
namespace f4m_1425d3e30 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425d3e30(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425d3e30

// @f4 0x1425d3e70
namespace f4m_1425d3e70 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1425d3e70();
};

void ObjectStub::FUN_1425d3e70()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1425d3e70

// @f4 0x1425d3ec0
namespace f4m_1425d3ec0 {
extern "C" void FUN_1425d3ec0(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace f4m_1425d3ec0

// @f4 0x1425d3f10
namespace f4m_1425d3f10 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1425d3f10();
};

void ObjectStub::FUN_1425d3f10()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1425d3f10

// @f4 0x1425d3f60
namespace f4m_1425d3f60 {
extern "C" void FUN_1425d3f60(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(p, p != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    void* q = *reinterpret_cast<void**>(base + 0x18);
    if (q != nullptr) {
        void** vtable = *reinterpret_cast<void***>(q);
        typedef void (*Fn)(void*, bool);
        Fn fn = reinterpret_cast<Fn>(vtable[4]);
        fn(q, q != base);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
}
}   // namespace f4m_1425d3f60

// @f4 0x1425d3fb0
namespace f4m_1425d3fb0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430488f8[];
}

void FUN_1425d3fb0(void* self)
{
    *(void**)self = DAT_1430488f8;
}
}   // namespace f4m_1425d3fb0

// @f4 0x1425d3fc0
namespace f4m_1425d3fc0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_1430488b8[];
}

void FUN_1425d3fc0(void* self)
{
    *(void**)self = DAT_1430488b8;
}
}   // namespace f4m_1425d3fc0

// @f4 0x1425d3fd0
namespace f4m_1425d3fd0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143048838[];
}

void FUN_1425d3fd0(void* self)
{
    *(void**)self = DAT_143048838;
}
}   // namespace f4m_1425d3fd0

// @f4 0x1425d3fe0
namespace f4m_1425d3fe0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143048878[];
}

void FUN_1425d3fe0(void* self)
{
    *(void**)self = DAT_143048878;
}
}   // namespace f4m_1425d3fe0

// @f4 0x1425d3ff0
namespace f4m_1425d3ff0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143048838[];
}

void FUN_1425d3ff0(void* self)
{
    *(void**)self = DAT_143048838;
}
}   // namespace f4m_1425d3ff0
