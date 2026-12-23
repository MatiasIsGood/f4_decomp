// src/f4staging/f4blk_1425d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1425dc180
namespace f4m_1425dc180 {
extern "C" extern const void* DAT_143049550[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_1425dbe50(Obj* self, Obj* other);

Obj* FUN_1425dc180(Obj* self, Obj* other) {
    FUN_1425dbe50(self, other);
    self->vptr = DAT_143049550;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425dc180

// @f4 0x1425dc2c0
namespace f4m_1425dc2c0 {
extern "C" extern const void* DAT_1430495d8[];

struct Obj {
    const void** vptr;
    uint64_t unk08[0x8a];
    uint64_t unk458;
    uint64_t unk460;
};

extern "C" void FUN_1425dbfa0(Obj* self, Obj* other);

Obj* FUN_1425dc2c0(Obj* self, Obj* other) {
    FUN_1425dbfa0(self, other);
    self->vptr = DAT_1430495d8;
    self->unk458 = other->unk458;
    self->unk460 = other->unk460;
    return self;
}
}   // namespace f4m_1425dc2c0

// @f4 0x1425dc310
namespace f4m_1425dc310 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
    friend class bnet::_impl::FixedString<N, A, B, Alloc>;

    struct Vec : public std::_Container_base0
    {
        void clear() { _Orphan_all(); _Mylast = _Myfirst; }
        size_t capacity() const { return _Myend - _Myfirst; }
        const C& operator[](size_t pos) const { return _Myfirst[pos]; }
        C* _Myfirst;        // 0x00
        C* _Mylast;         // 0x08
        C* _Myend;          // 0x10
    };

    ~FixedString() throw();
    void Append(const C* ptr, size_t len);
    const C* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    Vec m_data;             // 0x00
    uint64_t m_length;      // 0x18
    C m_buffer[N];          // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString()
    {
        this->m_data._Myfirst = 0;
        this->m_data._Mylast = 0;
        this->m_data._Myend = 0;
        this->m_length = 0;
        this->m_buffer[0] = 0;
        this->m_data.clear();
    }
    FixedString(const FixedString& that)
    {
        this->m_data._Myfirst = 0;
        this->m_data._Mylast = 0;
        this->m_data._Myend = 0;
        this->m_length = 0;
        this->m_buffer[0] = 0;
        this->m_data.clear();
        this->Append(that.c_str(), that.length());
    }
};

}

// src: PC_PDB_2019 0x1425dc310
template _impl::FixedString<50, 1, 1, _impl::StdAllocator<char> >::FixedString(const _impl::FixedString<50, 1, 1, _impl::StdAllocator<char> >&);

}
}   // namespace f4m_1425dc310

// @f4 0x1425dc380
namespace f4m_1425dc380 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};

template <class T, class Alloc>
class vector {
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    ~vector();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
    typedef T value_type;
};

template <size_t N, int A, int B, class Allocator>
class FixedString;

namespace _detail {

template <class CharT, size_t N, int A, int B, class Allocator = bnet::_impl::StdAllocator<CharT> >
class FixedString {
    template <size_t, int, int, class> friend class bnet::_impl::FixedString;

    void Append(const CharT* str, unsigned __int64 len);
    std::vector<CharT, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    CharT m_buffer[N];
};

} // namespace _detail

template <size_t N, int A, int B, class Allocator>
class FixedString : public _detail::FixedString<char, N, A, B, Allocator> {
public:
    FixedString(const FixedString& other);
};

template <size_t N, int A, int B, class Allocator>
FixedString<N, A, B, Allocator>::FixedString(const FixedString& other) // src: PC_PDB_2019 0x1425dc380
{
    this->m_dynamicBuffer._Myfirst = 0;
    this->m_dynamicBuffer._Mylast = 0;
    this->m_dynamicBuffer._Myend = 0;
    this->m_length = 0;
    this->m_buffer[0] = 0;
    ((std::_Container_base0*)&this->m_dynamicBuffer)->_Orphan_all();
    this->m_dynamicBuffer._Mylast = this->m_dynamicBuffer._Myfirst;

    const unsigned __int64 len = other.m_length;
    const char* str = (other.m_dynamicBuffer._Myend != other.m_dynamicBuffer._Myfirst)
        ? other.m_dynamicBuffer._Myfirst
        : other.m_buffer;
    this->Append(str, len);
}

template FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(const FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> >&);

} // namespace _impl
} // namespace bnet
}   // namespace f4m_1425dc380

// @f4 0x1425dc3f0
namespace f4m_1425dc3f0 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};

template <class T, class Alloc>
class vector {
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    ~vector();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
    typedef T value_type;
};

namespace _detail {

template <class CharT, size_t N, int A, int B, class Allocator = bnet::_impl::StdAllocator<CharT> >
class FixedString {
private:
    void Append(const CharT* str, unsigned __int64 len);

public:
    std::vector<CharT, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    CharT m_buffer[N];

    FixedString(const FixedString& other);
};

template <class CharT, size_t N, int A, int B, class Allocator>
FixedString<CharT, N, A, B, Allocator>::FixedString(const FixedString& other) // src: PC_PDB_2019 0x1425dc3f0
{
    m_dynamicBuffer._Myfirst = 0;
    m_dynamicBuffer._Mylast = 0;
    m_dynamicBuffer._Myend = 0;
    m_length = 0;
    m_buffer[0] = 0;
    ((std::_Container_base0*)&m_dynamicBuffer)->_Orphan_all();
    m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;

    const unsigned __int64 len = other.m_length;
    const CharT* str = (other.m_dynamicBuffer._Myend != other.m_dynamicBuffer._Myfirst)
        ? other.m_dynamicBuffer._Myfirst
        : other.m_buffer;
    Append(str, len);
}

template FixedString<char, 50, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(const FixedString<char, 50, 1, 1, bnet::_impl::StdAllocator<char> >&);

} // namespace _detail
} // namespace _impl
} // namespace bnet
}   // namespace f4m_1425dc3f0

// @f4 0x1425dc460
namespace f4m_1425dc460 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};

template <class T, class Alloc>
class vector {
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    ~vector();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
    typedef T value_type;
};

namespace _detail {

template <class CharT, size_t N, int A, int B, class Allocator = bnet::_impl::StdAllocator<CharT> >
class FixedString {
public:
    FixedString(const FixedString& other);

private:
    void Append(const CharT* str, unsigned __int64 len);

    std::vector<CharT, Allocator> m_dynamicBuffer;   // +0x00
    unsigned __int64 m_length;                       // +0x18
    CharT m_buffer[N];                               // +0x20
};

// src: PC_PDB_2019 0x1425dc460
template <class CharT, size_t N, int A, int B, class Allocator>
FixedString<CharT, N, A, B, Allocator>::FixedString(const FixedString& other)
{
    this->m_dynamicBuffer._Myfirst = 0;
    this->m_dynamicBuffer._Mylast = 0;
    this->m_dynamicBuffer._Myend = 0;
    this->m_length = 0;
    this->m_buffer[0] = 0;
    ((std::_Container_base0*)&this->m_dynamicBuffer)->_Orphan_all();
    this->m_dynamicBuffer._Mylast = this->m_dynamicBuffer._Myfirst;

    const unsigned __int64 len = other.m_length;
    const char* str = (other.m_dynamicBuffer._Myend != other.m_dynamicBuffer._Myfirst)
        ? other.m_dynamicBuffer._Myfirst
        : other.m_buffer;
    this->Append(str, len);
}

template FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(
    const FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> >&);

}   // namespace _detail
}   // namespace _impl
}   // namespace bnet
}   // namespace f4m_1425dc460

// @f4 0x1425dc530
namespace f4m_1425dc530 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425dc530(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425dc530

// @f4 0x1425dc580
namespace f4m_1425dc580 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425dc580(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425dc580

// @f4 0x1425dc7b0
namespace f4m_1425dc7b0 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
    friend class bnet::_impl::FixedString<N, A, B, Alloc>;

    struct Vec : public std::_Container_base0
    {
        void clear() { _Orphan_all(); _Mylast = _Myfirst; }
        size_t capacity() const { return _Myend - _Myfirst; }
        const C& operator[](size_t pos) const { return _Myfirst[pos]; }
        C* _Myfirst;        // 0x00
        C* _Mylast;         // 0x08
        C* _Myend;          // 0x10
    };

    ~FixedString() throw();
    void Append(const C* ptr, size_t len);
    const C* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    Vec m_data;             // 0x00
    uint64_t m_length;      // 0x18
    C m_buffer[N];          // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString()
    {
        this->m_data._Myfirst = 0;
        this->m_data._Mylast = 0;
        this->m_data._Myend = 0;
        this->m_length = 0;
        this->m_buffer[0] = 0;
        this->m_data.clear();
    }
    FixedString(const FixedString& that)
    {
        this->m_data._Myfirst = 0;
        this->m_data._Mylast = 0;
        this->m_data._Myend = 0;
        this->m_length = 0;
        this->m_buffer[0] = 0;
        this->m_data.clear();
        this->Append(that.c_str(), that.length());
    }
};

}

namespace Status {

class ExtServerStatusResult
{
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& __that);

        _impl::FixedString<50, 1, 1, _impl::StdAllocator<char> > m_name;                // 0x00
        uint32_t m_value;                                                              // 0x58
        _impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > m_valueRepresentation; // 0x60
    };
};

// src: PC_PDB_2019 0x1425dc7b0
ExtServerStatusResult::StatusEntry::StatusEntry(const StatusEntry& __that)
    : m_name(__that.m_name), m_value(__that.m_value), m_valueRepresentation(__that.m_valueRepresentation)
{
}

}
}
}   // namespace f4m_1425dc7b0

// @f4 0x1425dc880
namespace f4m_1425dc880 {
// src: placeholder name FUN_1425dc880 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425dc880)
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

void FUN_1425dc880(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425dc880

// @f4 0x1425dc900
namespace f4m_1425dc900 {
extern "C" {
    extern void* DAT_143049518;
    extern void* DAT_143038348;
}

struct CallbackBase_1425dc900 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425dc900() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425dc900 : public CallbackBase_1425dc900 {
    ~Callback_1425dc900();
};

// src: PC_PDB_2019 0x1425dc900
Callback_1425dc900::~Callback_1425dc900() {
    vftable = &DAT_143049518;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425dc900

// @f4 0x1425dc950
namespace f4m_1425dc950 {
extern "C" {
    extern void* DAT_1430495a0;
    extern void* DAT_143038348;
}

struct CallbackBase_1425dc950 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425dc950() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425dc950 : public CallbackBase_1425dc950 {
    ~Callback_1425dc950();
};

// src: PC_PDB_2019 0x1425dc950
Callback_1425dc950::~Callback_1425dc950() {
    vftable = &DAT_1430495a0;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425dc950

// @f4 0x1425dc9a0
namespace f4m_1425dc9a0 {
extern "C" {
    extern void* DAT_143049518;
    extern void* DAT_143038348;
}

struct CallbackBase_1425dc9a0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425dc9a0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425dc9a0 : public CallbackBase_1425dc9a0 {
    ~Callback_1425dc9a0();
};

// src: PC_PDB_2019 0x1425dc9a0
Callback_1425dc9a0::~Callback_1425dc9a0() {
    vftable = &DAT_143049518;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425dc9a0

// @f4 0x1425dc9f0
namespace f4m_1425dc9f0 {
extern "C" {
    extern void* DAT_1430495a0;
    extern void* DAT_143038348;
}

struct CallbackBase_1425dc9f0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425dc9f0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425dc9f0 : public CallbackBase_1425dc9f0 {
    ~Callback_1425dc9f0();
};

// src: PC_PDB_2019 0x1425dc9f0
Callback_1425dc9f0::~Callback_1425dc9f0() {
    vftable = &DAT_1430495a0;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425dc9f0

// @f4 0x1425dca40
namespace f4m_1425dca40 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425dca40(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dca40

// @f4 0x1425dca80
namespace f4m_1425dca80 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425dca80(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dca80

// @f4 0x1425dcac0
namespace f4m_1425dcac0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425dcac0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dcac0

// @f4 0x1425dcb00
namespace f4m_1425dcb00 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425dcb00(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dcb00

// @f4 0x1425dcb40
namespace f4m_1425dcb40 {
// Releases the held handle through its release callback, when one is set, and clears the handle.

struct CallbackHandle
{
	void FUN_1425dcb40();

	void* handle;                     // 00
	void (*release)(void* a_handle);  // 08
};

void CallbackHandle::FUN_1425dcb40()
{
	if (release)
		release(handle);
	handle = 0;
}
}   // namespace f4m_1425dcb40

// @f4 0x1425dcb80
namespace f4m_1425dcb80 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1425dcb80(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425dcb80

// @f4 0x1425dcbf0
namespace f4m_1425dcbf0 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_1425dcbf0 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x48];
    void* unk60;
    void* unk68;
    void* unk70;
};

extern "C" void FUN_1425dcbf0(Cls_1425dcbf0* self)
{
    if (self->unk60 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(&self->unk60);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk60);
        self->unk60 = nullptr;
        self->unk68 = nullptr;
        self->unk70 = nullptr;
    }
    if (self->unk00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->unk00);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
}
}   // namespace f4m_1425dcbf0

// @f4 0x1425dcc60
namespace f4m_1425dcc60 {
struct CallbackOwnedPointer1425dcc60 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425dcc60* MoveCallbackOwnedPointer_1425dcc60(CallbackOwnedPointer1425dcc60* destination, CallbackOwnedPointer1425dcc60* source)
{
    const CallbackOwnedPointer1425dcc60::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425dcc60::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425dcc60::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425dcc60

// @f4 0x1425dccd0
namespace f4m_1425dccd0 {
struct CallbackOwnedPointer1425dccd0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1425dccd0* MoveCallbackOwnedPointer_1425dccd0(CallbackOwnedPointer1425dccd0* destination, CallbackOwnedPointer1425dccd0* source)
{
    const CallbackOwnedPointer1425dccd0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1425dccd0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1425dccd0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1425dccd0

// @f4 0x1425dcd90
namespace f4m_1425dcd90 {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apA, void* apB);
};

void FUN_1425dcd90(char* apThis, int aiA, void* apB)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2(&aiA, &apB);
}
}   // namespace f4m_1425dcd90

// @f4 0x1425dcdd0
namespace f4m_1425dcdd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1425dc880(void*, int);

void* FUN_1425dcdd0(void* apArg1, int apArg2)
{
    FUN_1425dc880(apArg1, apArg2);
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
}   // namespace f4m_1425dcdd0

// @f4 0x1425dce30
namespace f4m_1425dce30 {
extern "C" {
    extern void* DAT_143049518;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425dce30 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425dce30() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425dce30 : public CallbackBase_1425dce30 {
    ~Callback_1425dce30() {
        vftable = &DAT_143049518;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425dce30
void* scalar_dtor_1425dce30(Callback_1425dce30* p, unsigned int flags) {
    p->~Callback_1425dce30();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425dce30

// @f4 0x1425dcec0
namespace f4m_1425dcec0 {
extern "C" {
    extern void* DAT_1430495a0;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425dcec0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425dcec0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425dcec0 : public CallbackBase_1425dcec0 {
    ~Callback_1425dcec0() {
        vftable = &DAT_1430495a0;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425dcec0
void* scalar_dtor_1425dcec0(Callback_1425dcec0* p, unsigned int flags) {
    p->~Callback_1425dcec0();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425dcec0

// @f4 0x1425dcf50
namespace f4m_1425dcf50 {
extern "C" {
    extern void* DAT_143049518;
    extern void* DAT_143038348;
    extern int DAT_1438cce00;
    extern void* DAT_1438cc980;
    void FUN_141b0f450(void* mgr, int* state);
    void FUN_141b0f2e0(void* mgr, void* p, int zero);
}

struct CallbackBase_1425dcf50 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425dcf50() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425dcf50 : public CallbackBase_1425dcf50 {
    ~Callback_1425dcf50() {
        vftable = &DAT_143049518;
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
};

// src: PC_PDB_2019 0x1425dcf50
void* scalar_dtor_1425dcf50(Callback_1425dcf50* p, unsigned int flags) {
    p->~Callback_1425dcf50();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return p;
}
}   // namespace f4m_1425dcf50

// @f4 0x1425dcfe0
namespace f4m_1425dcfe0 {
// bnet::CallbackBind binds a response callback to a listener object. This file holds the scalar
// deleting destructor the compiler writes for that class: it destroys the callback base and, when
// the delete flag is set, hands the storage back to the game's memory manager.

namespace bnet {

namespace Status {
class ExtServerStatusResult;
}

class HttpResponseInfo;

template <class T>
class UniquePtr {
public:
    T* m_pObject;
};

// The root of the callback hierarchy: the last destructor to run, so the vtable the object keeps.
class BaseCallback {
public:
    virtual ~BaseCallback() { }

    void* m_pOwner;   // +0x08
    void* m_pLink;    // +0x10
};

// A response callback: while it lives it owns a cleanup function (and the context it is called
// with), which the destructor releases once the request is over.
template <class T, class R>
class Callback : public BaseCallback {
public:
    typedef void (*CleanupFunction)(void*);

    virtual ~Callback() {
        if (m_pCleanup)
            m_pCleanup(m_pContext);
        m_pContext = 0;
    }

    void* m_pContext;             // +0x18
    CleanupFunction m_pCleanup;   // +0x20
};

}

namespace BSPlatform {
class BSCoreServicesManager;
}

namespace bnet {

// The callback above, bound to the manager object that receives the result.
template <class CallbackT, class ListenerT>
class CallbackBind : public CallbackT {
};

typedef CallbackBind<Callback<UniquePtr<Status::ExtServerStatusResult>, HttpResponseInfo>, BSPlatform::BSCoreServicesManager>
    ExtServerStatusCallbackBind;

}

// The game's memory manager and the operator delete that returns memory to it. The manager's
// init-state helper is protected: it is the allocation entry points, declared friends, that call it.
class MemoryManager {
public:
    void Deallocate(void* p, bool aligned);

    friend void* operator new(size_t size);
    friend void operator delete(void* p);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline void operator delete(void* p) {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(p, false);
}

// src: PC_PDB_2019 0x1425dcfe0
// Destroys the bound callback, then returns the object to the memory manager when the caller asked
// for the storage to be freed (flag bit 0); the object's address is always returned.
void* FUN_1425dcfe0(bnet::ExtServerStatusCallbackBind* self, unsigned int flags)
{
    self->bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo>::~Callback();
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace f4m_1425dcfe0
