// src/f4staging/f4blk_142580000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>
#include "MemoryManager.h"
#include <vector>
#include <memory>

// @f4 0x142588010
namespace f4m_142588010 {
namespace BSPlatform {
class __single_inheritance BSModsManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;
template <class Type>
class UniquePtr;

// A pair of pointers that changes hands when moved.
struct SharedHandle {
    SharedHandle(SharedHandle&& other) : object(other.object), control(other.control)
    {
        other.object = 0;
        other.control = 0;
    }

    void* object;
    void* control;
};

// A request id that starts out invalid.
struct RequestId {
    RequestId() : value(-1) {}

    int64_t value;
    uint64_t unk08;
};

// A length-counted text buffer that starts empty.
template <size_t Capacity>
struct TextBuffer {
    TextBuffer() : length(0) { text[0] = 0; }

    size_t length;
    char text[Capacity];
};

// A completion callback for a request.  src: RTTI
template <class Result, class Info>
class Callback {
public:
    Callback(Callback&& other)
        : unk08(other.unk08), unk10(other.unk10), handle(static_cast<SharedHandle&&>(other.handle)), unk28(other.unk28)
    {
    }

    virtual Callback* FUN_142588010() = 0;

    void* unk08;
    bool unk10;
    SharedHandle handle;
    void* unk28;
    RequestId requestId;
    TextBuffer<0x208> firstText;
    TextBuffer<0x200> secondText;
};

// A callback bound to a member function of an object.  src: RTTI
template <class Base, class Target>
class CallbackBind : public Base {
public:
    CallbackBind(CallbackBind&& other)
        : Base(static_cast<Base&&>(other)), target(other.target), method(other.method)
    {
    }

    virtual Base* FUN_142588010();

    Target* target;
    void (Target::*method)();
};

extern void* (*DAT_1465a34b8)(size_t size);

// Moves this callback into a newly allocated copy; returns null when the allocation fails.
template <class Base, class Target>
Base* CallbackBind<Base, Target>::FUN_142588010()
{
    return new (DAT_1465a34b8(sizeof(CallbackBind))) CallbackBind(static_cast<CallbackBind&&>(*this));
}

template Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>*
CallbackBind<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo>, BSPlatform::BSModsManager>::FUN_142588010();

}
}   // namespace f4m_142588010

// @f4 0x1425880c0
namespace f4m_1425880c0 {
// src: PC_PDB_2019 0x1425880c0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b7b8;
void FUN_14258ccd0(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		FUN_14258ccd0(this, &source);
		vtable = &DAT_14303b7b8;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *FUN_1425880c0(const BoundCallback *source)
{
	void *memory = DAT_1465a34b8(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425880c0

// @f4 0x142588140
namespace f4m_142588140 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b780[];
    extern void* DAT_14303b7b8[];
}

struct _142588140_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142588140_MovePair(_142588140_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142588140_Sub1 {
    uint64_t m00;
    _142588140_Sub1() : m00((uint64_t)-1) {}
};

struct _142588140_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142588140_Sub2() : m00(0), m08(0) {}
};

struct _142588140_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142588140_MovePair mp;
    uint64_t p28;
    _142588140_Sub1 s1;
    uint8_t pad38[8];
    _142588140_Sub2 s2;
    uint8_t pad50[0x200];
    _142588140_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142588140_Base(_142588140_Base& o)
        : vtbl(DAT_14303b780), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142588140_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142588140_CallbackWrapper : public _142588140_Base {
    _142588140_Tail tail;

    _142588140_CallbackWrapper(_142588140_CallbackWrapper& o)
        : _142588140_Base(o)
    {
        vtbl = DAT_14303b7b8;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142588140_CallbackWrapper* MoveClone();
};

_142588140_CallbackWrapper* _142588140_CallbackWrapper::MoveClone() {
    return new _142588140_CallbackWrapper(*this);
}
}   // namespace f4m_142588140

// @f4 0x1425881f0
namespace f4m_1425881f0 {
// src: PC_PDB_2019 0x1425881f0
// Clone of a bound callback: allocate 0x468 bytes through the engine allocator, copy-construct the callback
// base in place, store the bound callback's vtable, copy the two bound fields and return the new object.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_14303b640;
void FUN_14258ce20(void *dst, const void *src);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	BoundCallback(const BoundCallback &source)
	{
		FUN_14258ce20(this, &source);
		vtable = &DAT_14303b640;
		first = source.first;
		second = source.second;
	}
};

BoundCallback *FUN_1425881f0(const BoundCallback *source)
{
	void *memory = DAT_1465a34b8(0x468);
	return ::new (memory) BoundCallback(*source);
}
}   // namespace f4m_1425881f0

// @f4 0x142588270
namespace f4m_142588270 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b608[];
    extern void* DAT_14303b640[];
}

struct _142588270_MovePair {
    uint64_t p18;
    uint64_t p20;
    _142588270_MovePair(_142588270_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _142588270_Sub1 {
    uint64_t m00;
    _142588270_Sub1() : m00((uint64_t)-1) {}
};

struct _142588270_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142588270_Sub2() : m00(0), m08(0) {}
};

struct _142588270_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _142588270_MovePair mp;
    uint64_t p28;
    _142588270_Sub1 s1;
    uint8_t pad38[8];
    _142588270_Sub2 s2;
    uint8_t pad50[0x200];
    _142588270_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142588270_Base(_142588270_Base& o)
        : vtbl(DAT_14303b608), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _142588270_Tail {
    uint64_t q0;
    uint64_t q1;
};

struct _142588270_CallbackWrapper : public _142588270_Base {
    _142588270_Tail tail;

    _142588270_CallbackWrapper(_142588270_CallbackWrapper& o)
        : _142588270_Base(o)
    {
        vtbl = DAT_14303b640;
        tail = o.tail;
    }

    // Move-clones callback wrapper onto the allocator heap.
    // src: reasoned name
    _142588270_CallbackWrapper* MoveClone();
};

_142588270_CallbackWrapper* _142588270_CallbackWrapper::MoveClone() {
    return new _142588270_CallbackWrapper(*this);
}
}   // namespace f4m_142588270

// @f4 0x142588330
namespace f4m_142588330 {
extern void (*DAT_1465a34c0)(void* block); // frees vector storage
struct Vector_142588330;
extern void (*DAT_142c176f8)(Vector_142588330* container); // import: std::_Container_base0::_Orphan_all

// A std::vector-shaped buffer (VS2012: empty container base, then first/last/end).
struct Vector_142588330
{
    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

// Frees the vector's storage and empties it.
void FUN_142588330(Vector_142588330* vector)
{
    if (vector)
    {
        if (vector->first)
        {
            DAT_142c176f8(vector);
            DAT_1465a34c0(vector->first);
            vector->first = NULL;
            vector->last = NULL;
            vector->end = NULL;
        }
    }
}
}   // namespace f4m_142588330

// @f4 0x142588370
namespace f4m_142588370 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

extern "C" void FUN_142588370(void* self)
{
    if (self == nullptr) {
        return;
    }
    if (*reinterpret_cast<void**>(self) != nullptr) {
        reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(__fastcall*)(void*)>(DAT_1465a34c0)(*reinterpret_cast<void**>(self));
        *reinterpret_cast<void**>(self) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = nullptr;
    }
}
}   // namespace f4m_142588370

// @f4 0x1425883b0
namespace f4m_1425883b0 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

extern "C" void FUN_1425883b0(void* self)
{
    if (self == nullptr) {
        return;
    }
    if (*reinterpret_cast<void**>(self) != nullptr) {
        reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(self);
        reinterpret_cast<void(__fastcall*)(void*)>(DAT_1465a34c0)(*reinterpret_cast<void**>(self));
        *reinterpret_cast<void**>(self) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = nullptr;
    }
}
}   // namespace f4m_1425883b0

// @f4 0x1425883f0
namespace f4m_1425883f0 {
// FUN_1425883f0: 54 bytes.
extern void (*DAT_1465a34c0)(void*);

namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

struct VecHolder_1425883f0 : public std::_Container_base0 {
    void* first;
    void* last;
    void* end;
};

void FUN_1425883f0(VecHolder_1425883f0* v)
{
    if (v) {
        if (v->first) {
            v->_Orphan_all();
            DAT_1465a34c0(v->first);
            v->first = 0;
            v->last = 0;
            v->end = 0;
        }
    }
}
}   // namespace f4m_1425883f0

// @f4 0x142588460
namespace f4m_142588460 {
// src: PC_PDB_2019 0x142588460

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator
{
};

namespace _detail {

// The string with an inline buffer of N characters; its move constructor is out of line.
template <class C, unsigned int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& a_rhs);
};

}  // namespace _detail

template <unsigned int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString(FixedString&& a_rhs) :
        _detail::FixedString<char, N, A, B, Alloc>(std::move(a_rhs))
    {
    }
};

class Memory
{
public:
    // Constructs a T from arg1 in the memory at ptr (nothing when ptr is null).
    template <class T, class A1>
    static T* PlacementNew(void* ptr, A1&& arg1)
    {
        return new (ptr) T(std::forward<A1>(arg1));
    }
};

template FixedString<64, 1, 1, StdAllocator<char> >* Memory::PlacementNew<FixedString<64, 1, 1, StdAllocator<char> >, FixedString<64, 1, 1, StdAllocator<char> > >(void* ptr, FixedString<64, 1, 1, StdAllocator<char> >&& arg1);

}  // namespace _impl
}  // namespace bnet
}   // namespace f4m_142588460

// @f4 0x1425884d0
namespace f4m_1425884d0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1425860a0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_142586200(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_1425884d0(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1425860a0(list, key, 0, last);
            if (found != 0) {
                FUN_142586200(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_142586200(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1425884d0

// @f4 0x142588550
namespace f4m_142588550 {
// src: PC_PDB_2019 0x142588550 UniquePtr::StaticCast, pointer and deleter layout
// Release and Reset are inferred names for the ownership transfer.
namespace bnet_std { struct void_t; }
namespace BSPlatform { class BSModsManager; }
namespace bnet {
class HttpResponseInfo;
template<class P, class R> class Callback {};
template<class C, class T> class CallbackBind : public C {};
template<class T> class UniquePtr;
typedef Callback<bnet_std::void_t, HttpResponseInfo> ResponseCallback;
typedef CallbackBind<ResponseCallback, BSPlatform::BSModsManager> BoundCallback;

template<class T> class UniquePtr {
    T* m_ptr;
    void (*m_deleter)(T*);
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(UniquePtr&& p) : m_ptr(p.Release()), m_deleter(p.m_deleter) { p.m_deleter = nullptr; }
    ~UniquePtr() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }

    T* Release() {
        T* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(T* p, void (*d)(T*)) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
protected:
    template<class U, class V>
    static UniquePtr<U> StaticCast(UniquePtr<V>&& ptr, void (*newDeleter)(U*)) {
        U* object = static_cast<U*>(ptr.Release());
        UniquePtr<U> result;
        result.Reset(object, newDeleter);
        return result;
    }
};
template UniquePtr<ResponseCallback> UniquePtr<BoundCallback>::StaticCast<ResponseCallback, BoundCallback>(
    UniquePtr<BoundCallback>&&, void (*)(ResponseCallback*));
}
}   // namespace f4m_142588550

// @f4 0x142588580
namespace f4m_142588580 {
extern const char DAT_142587520[];
void FUN_142588550(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142588580(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142588550(self, input, DAT_142587520, key, 0);
    return self;
}
}   // namespace f4m_142588580

// @f4 0x1425885b0
namespace f4m_1425885b0 {
// src: PC_PDB_2019 0x1425885b0
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

namespace _impl {

template <class T>
class StdAllocator {};

template <int Capacity, int Param1, int Param2, class Allocator>
class FixedString {};

template <class T, int Capacity, int Param1, class Allocator>
class FixedVector {};

} // namespace _impl

class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> > ModIdString;
typedef _impl::FixedVector<ModIdString, 16, 1, _impl::StdAllocator<ModIdString> > ModIdVector;
typedef Callback<UniquePtr<const ModIdVector>, HttpResponseInfo> ModListCallback;
typedef CallbackBind<ModListCallback, BSPlatform::BSModsManager> ModListCallbackBind;

template UniquePtr<ModListCallback> UniquePtr<ModListCallbackBind>::StaticCast<ModListCallback, ModListCallbackBind>(
    UniquePtr<ModListCallbackBind>&& ptr,
    void (*newDeleter)(ModListCallback*));

} // namespace bnet
}   // namespace f4m_1425885b0

// @f4 0x1425885e0
namespace f4m_1425885e0 {
extern const char DAT_142587550[];
void FUN_1425885b0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425885e0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425885b0(self, input, DAT_142587550, key, 0);
    return self;
}
}   // namespace f4m_1425885e0

// @f4 0x142588610
namespace f4m_142588610 {
// src: PC_PDB_2019 0x142588610 UniquePtr::StaticCast, pointer and deleter layout
// Release and Reset are inferred names for the ownership transfer.
namespace BSPlatform { class BSModsManager; }
namespace bnet {
class HttpResponseInfo;
class UgcContent;
namespace _impl {
    template<class T> class StdAllocator;
    template<class T, unsigned N, bool B, class A> class FixedVector;
}
template<class P, class R> class Callback {};
template<class C, class T> class CallbackBind : public C {};
template<class T> class UniquePtr;
typedef Callback<UniquePtr<_impl::FixedVector<UgcContent, 25, 1, _impl::StdAllocator<UgcContent> > >, HttpResponseInfo> ResponseCallback;
typedef CallbackBind<ResponseCallback, BSPlatform::BSModsManager> BoundCallback;

template<class T> class UniquePtr {
    T* m_ptr;
    void (*m_deleter)(T*);
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(UniquePtr&& p) : m_ptr(p.Release()), m_deleter(p.m_deleter) { p.m_deleter = nullptr; }
    ~UniquePtr() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }

    T* Release() {
        T* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(T* p, void (*d)(T*)) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
protected:
    template<class U, class V>
    static UniquePtr<U> StaticCast(UniquePtr<V>&& ptr, void (*newDeleter)(U*)) {
        U* object = static_cast<U*>(ptr.Release());
        UniquePtr<U> result;
        result.Reset(object, newDeleter);
        return result;
    }
};
template UniquePtr<ResponseCallback> UniquePtr<BoundCallback>::StaticCast<ResponseCallback, BoundCallback>(
    UniquePtr<BoundCallback>&&, void (*)(ResponseCallback*));
}
}   // namespace f4m_142588610

// @f4 0x142588640
namespace f4m_142588640 {
extern const char DAT_142587580[];
void FUN_142588610(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142588640(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142588610(self, input, DAT_142587580, key, 0);
    return self;
}
}   // namespace f4m_142588640

// @f4 0x142588670
namespace f4m_142588670 {
// src: PC_PDB_2019 0x142588670
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class FileChunk;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<FileChunk>, HttpResponseInfo> FileChunkCallback;
typedef CallbackBind<FileChunkCallback, BSPlatform::BSModsManager> FileChunkCallbackBind;

template UniquePtr<FileChunkCallback> UniquePtr<FileChunkCallbackBind>::StaticCast<FileChunkCallback, FileChunkCallbackBind>(
    UniquePtr<FileChunkCallbackBind>&& ptr,
    void (*newDeleter)(FileChunkCallback*));

} // namespace bnet
}   // namespace f4m_142588670

// @f4 0x1425886a0
namespace f4m_1425886a0 {
extern const char DAT_1425875b0[];
void FUN_142588670(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425886a0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142588670(self, input, DAT_1425875b0, key, 0);
    return self;
}
}   // namespace f4m_1425886a0

// @f4 0x1425886d0
namespace f4m_1425886d0 {
// src: PC_PDB_2019 0x1425886d0
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcChunkUploadResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo> UgcChunkUploadCallback;
typedef CallbackBind<UgcChunkUploadCallback, BSPlatform::BSModsManager> UgcChunkUploadCallbackBind;

template UniquePtr<UgcChunkUploadCallback> UniquePtr<UgcChunkUploadCallbackBind>::StaticCast<UgcChunkUploadCallback, UgcChunkUploadCallbackBind>(
    UniquePtr<UgcChunkUploadCallbackBind>&& ptr,
    void (*newDeleter)(UgcChunkUploadCallback*));

} // namespace bnet
}   // namespace f4m_1425886d0

// @f4 0x142588700
namespace f4m_142588700 {
struct Request142588700;
// The completion callback.
void FUN_1425875e0(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1425886d0(Request142588700* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142588700 {
    Request142588700* FUN_142588700(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425875e0 as its callback.
Request142588700* Request142588700::FUN_142588700(void* name, void* unused, void* context)
{
    FUN_1425886d0(this, name, FUN_1425875e0, context, 0);
    return this;
}
}   // namespace f4m_142588700

// @f4 0x142588730
namespace f4m_142588730 {
// src: PC_PDB_2019 0x142588730
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcContent;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcContent>, HttpResponseInfo> UgcContentCallback;
typedef CallbackBind<UgcContentCallback, BSPlatform::BSModsManager> UgcContentCallbackBind;

template UniquePtr<UgcContentCallback> UniquePtr<UgcContentCallbackBind>::StaticCast<UgcContentCallback, UgcContentCallbackBind>(
    UniquePtr<UgcContentCallbackBind>&& ptr,
    void (*newDeleter)(UgcContentCallback*));

} // namespace bnet
}   // namespace f4m_142588730

// @f4 0x142588760
namespace f4m_142588760 {
extern const char DAT_142587610[];
void FUN_142588730(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142588760(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142588730(self, input, DAT_142587610, key, 0);
    return self;
}
}   // namespace f4m_142588760

// @f4 0x142588790
namespace f4m_142588790 {
// src: PC_PDB_2019 0x142588790
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcCreationResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> UgcCreationCallback;
typedef CallbackBind<UgcCreationCallback, BSPlatform::BSModsManager> UgcCreationCallbackBind;

template UniquePtr<UgcCreationCallback> UniquePtr<UgcCreationCallbackBind>::StaticCast<UgcCreationCallback, UgcCreationCallbackBind>(
    UniquePtr<UgcCreationCallbackBind>&& ptr,
    void (*newDeleter)(UgcCreationCallback*));

} // namespace bnet
}   // namespace f4m_142588790

// @f4 0x1425887c0
namespace f4m_1425887c0 {
extern const char DAT_142587640[];
void FUN_142588790(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425887c0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142588790(self, input, DAT_142587640, key, 0);
    return self;
}
}   // namespace f4m_1425887c0

// @f4 0x1425887f0
namespace f4m_1425887f0 {
// src: PC_PDB_2019 0x1425887f0
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcListCategoriesResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcListCategoriesResult>, HttpResponseInfo> UgcListCategoriesCallback;
typedef CallbackBind<UgcListCategoriesCallback, BSPlatform::BSModsManager> UgcListCategoriesCallbackBind;

template UniquePtr<UgcListCategoriesCallback> UniquePtr<UgcListCategoriesCallbackBind>::StaticCast<UgcListCategoriesCallback, UgcListCategoriesCallbackBind>(
    UniquePtr<UgcListCategoriesCallbackBind>&& ptr,
    void (*newDeleter)(UgcListCategoriesCallback*));

} // namespace bnet
}   // namespace f4m_1425887f0

// @f4 0x142588820
namespace f4m_142588820 {
extern const char DAT_142587670[];
void FUN_1425887f0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142588820(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425887f0(self, input, DAT_142587670, key, 0);
    return self;
}
}   // namespace f4m_142588820

// @f4 0x142588850
namespace f4m_142588850 {
// src: PC_PDB_2019 0x142588850
namespace BSPlatform {
class BSModsManager;
}

namespace bnet {

class UgcPagedContentListResult;
class HttpResponseInfo;

template <class Result, class Status>
class Callback {
public:
    virtual ~Callback();
};

template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    virtual ~CallbackBind();
};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

protected:
    template <class To, class From>
    static UniquePtr<To> StaticCast(UniquePtr<From>&& ptr, void (*newDeleter)(To*)) {
        UniquePtr<To> tmp(static_cast<To*>(ptr.Release()), newDeleter);
        UniquePtr<To> result;
        result.Swap(tmp);
        return result;
    }

private:
    T* m_ptr;
    Deleter m_deleter;
};

typedef Callback<UniquePtr<UgcPagedContentListResult>, HttpResponseInfo> UgcPagedContentListCallback;
typedef CallbackBind<UgcPagedContentListCallback, BSPlatform::BSModsManager> UgcPagedContentListCallbackBind;

template UniquePtr<UgcPagedContentListCallback> UniquePtr<UgcPagedContentListCallbackBind>::StaticCast<UgcPagedContentListCallback, UgcPagedContentListCallbackBind>(
    UniquePtr<UgcPagedContentListCallbackBind>&& ptr,
    void (*newDeleter)(UgcPagedContentListCallback*));

} // namespace bnet
}   // namespace f4m_142588850

// @f4 0x142588880
namespace f4m_142588880 {
struct Request142588880;
// The completion callback.
void FUN_1425876a0(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142588850(Request142588880* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142588880 {
    Request142588880* FUN_142588880(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425876a0 as its callback.
Request142588880* Request142588880::FUN_142588880(void* name, void* unused, void* context)
{
    FUN_142588850(this, name, FUN_1425876a0, context, 0);
    return this;
}
}   // namespace f4m_142588880

// @f4 0x1425888d0
namespace f4m_1425888d0 {
// FUN_1425888d0: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425888d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425888d0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425888d0* FUN_1425888d0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425888d0) < a_count ||
               (block = HeapAllocate_1425888d0(a_count * sizeof(Item_1425888d0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425888d0*>(block);
}
}   // namespace f4m_1425888d0

// @f4 0x142588940
namespace f4m_142588940 {
// FUN_142588940: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142588940 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142588940(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142588940* FUN_142588940(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142588940) < a_count ||
               (block = HeapAllocate_142588940(a_count * sizeof(Item_142588940))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142588940*>(block);
}
}   // namespace f4m_142588940

// @f4 0x1425889b0
namespace f4m_1425889b0 {
// FUN_1425889b0: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1425889b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1425889b0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_1425889b0* FUN_1425889b0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1425889b0) < a_count ||
               (block = HeapAllocate_1425889b0(a_count * sizeof(Item_1425889b0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1425889b0*>(block);
}
}   // namespace f4m_1425889b0

// @f4 0x142588a20
namespace f4m_142588a20 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// The engine's replacement for the global allocation function.
inline void* AllocateMemory(size_t size)
{
    return FUN_141b0efd0(GetMemoryManager(), size, 0, false);
}

// A 0x38-byte element.
struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// The standard library's allocation step for `count` elements: null for none, and a bad-allocation error when the
// byte count would overflow or the heap has no room.
Element* FUN_142588a20(size_t count)
{
    void* block = 0;
    if (count <= 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Element) < count
               || (block = AllocateMemory(count * sizeof(Element))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element*>(block);
}
}   // namespace f4m_142588a20

// @f4 0x142588a90
namespace f4m_142588a90 {
// FUN_142588a90: allocates room for a_count 64-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142588a90 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142588a90(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142588a90* FUN_142588a90(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142588a90) < a_count ||
               (block = HeapAllocate_142588a90(a_count * sizeof(Item_142588a90))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142588a90*>(block);
}
}   // namespace f4m_142588a90

// @f4 0x142588b00
namespace f4m_142588b00 {
// FUN_142588b00: allocates room for a_count 72-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142588b00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142588b00(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142588b00* FUN_142588b00(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142588b00) < a_count ||
               (block = HeapAllocate_142588b00(a_count * sizeof(Item_142588b00))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142588b00*>(block);
}
}   // namespace f4m_142588b00

// @f4 0x142588b90
namespace f4m_142588b90 {
typedef void* (*Handler_142588b90)(void* context, uint32_t id, void* object, void* argument, void* extraB, void* extraA);

struct Callback_142588b90
{
    Handler_142588b90 handler;  // 0x00
    void* extraA;               // 0x08
    void* extraB;               // 0x10
    char pad18[0x18];
    void* context;              // 0x30
};

// Invokes the stored handler with its context, the dereferenced id and object, and the stored extras.
void* FUN_142588b90(Callback_142588b90* callback, const uint32_t* id, void** object, void* argument)
{
    return callback->handler(callback->context, *id, *object, argument, callback->extraB, callback->extraA);
}
}   // namespace f4m_142588b90

// @f4 0x142588bc0
namespace f4m_142588bc0 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void FUN_142588bc0(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_142588bc0

// @f4 0x142588bf0
namespace f4m_142588bf0 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void FUN_142588bf0(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_142588bf0

// @f4 0x142588c20
namespace f4m_142588c20 {
struct Object {
    void (*unknown000)(void* target, uint32_t value, void* source, void* context, uint64_t extra);
    uint64_t unknown008;
    uint8_t unknown010[0x18];
    void* unknown028;
};

void FUN_142588c20(Object* object, const uint32_t& value, void* const& source, void* const& context)
{
    object->unknown000(object->unknown028, value, source, context, object->unknown008);
}
}   // namespace f4m_142588c20

// @f4 0x142588c50
namespace f4m_142588c50 {
// Call thunk of a bound free function: forwards three call arguments together with the three bound values.

typedef void (*BoundFunction)(void* a_target, uint32_t a_code, void* a_first, void* a_second, void* a_extra1,
                              void* a_extra2);

struct BoundCall
{
	void FUN_142588c50(uint32_t& a_code, void*& a_first, void*& a_second);

	BoundFunction function;  // 00
	void* extra2;            // 08
	void* extra1;            // 10
	uint64_t unk18;          // 18
	uint64_t unk20;          // 20
	uint64_t unk28;          // 28
	void* target;            // 30
};

void BoundCall::FUN_142588c50(uint32_t& a_code, void*& a_first, void*& a_second)
{
	function(target, a_code, a_first, a_second, extra1, extra2);
}
}   // namespace f4m_142588c50

// @f4 0x142588ca0
namespace f4m_142588ca0 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Element_142588ca0 {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" void FUN_142588ca0(Element_142588ca0* begin, Element_142588ca0* end)
{
    if (begin == end) {
        return;
    }

    Element_142588ca0* it = begin;
    do {
        if (it != nullptr && it->ptr != nullptr) {
            reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(it);
            reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(it->ptr);
            it->ptr = nullptr;
            it->unk08 = 0;
            it->unk10 = 0;
        }
        ++it;
    } while (it != end);
}
}   // namespace f4m_142588ca0

// @f4 0x142588d10
namespace f4m_142588d10 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Element_142588ca0 {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" void FUN_142588d10(Element_142588ca0* begin, Element_142588ca0* end)
{
    if (begin == end) {
        return;
    }

    Element_142588ca0* it = begin;
    do {
        if (it != nullptr && it->ptr != nullptr) {
            reinterpret_cast<void(*)(void*)>(DAT_142c176f8)(it);
            reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(it->ptr);
            it->ptr = nullptr;
            it->unk08 = 0;
            it->unk10 = 0;
        }
        ++it;
    } while (it != end);
}
}   // namespace f4m_142588d10

// @f4 0x142588d80
namespace f4m_142588d80 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

// Free function of the library's allocator.
extern void (*DAT_1465a34c0)(void* block);

// std::vector-style array whose storage comes from the library allocator.
struct LibraryAllocVector : std::_Container_base0 {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    ~LibraryAllocVector()
    {
        if (first) {
            _Orphan_all();
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

// Element of the destroyed range: a vector followed by plain data.
struct LibraryAllocVectorRecord {
    LibraryAllocVector values;
    uint8_t data[0x28];
};

// src: reasoned name; std::_Destroy_range over records, destroying each record's vector.
void DestroyLibraryAllocVectorRecords(LibraryAllocVectorRecord* first, LibraryAllocVectorRecord* last)
{
    for (; first != last; ++first) {
        if (first) {
            first->~LibraryAllocVectorRecord();
        }
    }
}
}   // namespace f4m_142588d80

// @f4 0x142588df0
namespace f4m_142588df0 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}

// Free function of the library's allocator.
extern void (*DAT_1465a34c0)(void* block);

// std::vector-style array whose storage comes from the library allocator.
struct LibraryAllocVector : std::_Container_base0 {
    uint32_t* first;
    uint32_t* last;
    uint32_t* end;

    ~LibraryAllocVector()
    {
        if (first) {
            _Orphan_all();
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

// Element of the destroyed range: a vector followed by plain data.
struct LibraryAllocVectorRecord {
    LibraryAllocVector values;
    uint8_t data[0x28];
};

// src: reasoned name; std::_Destroy_range over records, destroying each record's vector.
void DestroyLibraryAllocVectorRecords_142588df0(LibraryAllocVectorRecord* first, LibraryAllocVectorRecord* last)
{
    for (; first != last; ++first) {
        if (first) {
            first->~LibraryAllocVectorRecord();
        }
    }
}
}   // namespace f4m_142588df0

// @f4 0x142588e60
namespace f4m_142588e60 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_142588e60 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x48];
};

extern "C" void FUN_142588e60(Cls_142588e60* self, Cls_142588e60* end)
{
    if (self == end) {
        return;
    }
    do {
        if (self != nullptr && self->unk00 != nullptr) {
            reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(self);
            reinterpret_cast<void(__fastcall*)(void*)>(DAT_1465a34c0)(self->unk00);
            self->unk00 = nullptr;
            self->unk08 = nullptr;
            self->unk10 = nullptr;
        }
        self = reinterpret_cast<Cls_142588e60*>(reinterpret_cast<uint8_t*>(self) + 0x60);
    } while (self != end);
}
}   // namespace f4m_142588e60

// @f4 0x142588ed0
namespace f4m_142588ed0 {
extern "C" void* DAT_142c176f8;
extern "C" void* DAT_1465a34c0;

struct Cls_142588e60 {
    void* unk00;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x48];
};

extern "C" void FUN_142588ed0(Cls_142588e60* self, Cls_142588e60* end)
{
    if (self == end) {
        return;
    }
    do {
        if (self != nullptr && self->unk00 != nullptr) {
            reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c176f8)(self);
            reinterpret_cast<void(__fastcall*)(void*)>(DAT_1465a34c0)(self->unk00);
            self->unk00 = nullptr;
            self->unk08 = nullptr;
            self->unk10 = nullptr;
        }
        self = reinterpret_cast<Cls_142588e60*>(reinterpret_cast<uint8_t*>(self) + 0x60);
    } while (self != end);
}
}   // namespace f4m_142588ed0

// @f4 0x142588f40
namespace f4m_142588f40 {
extern "C" {
    extern void (*DAT_142c176f8)(void* p);
    extern void (*DAT_1465a34c0)(void* p);
}

struct Elem_142588f40 {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x88];

    void Destroy() {
        if (buf) {
            DAT_142c176f8(this);
            DAT_1465a34c0(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange_142588f40(Elem_142588f40* cur, Elem_142588f40* end);


// Destroys and frees element buffers across [cur, end) with stride 0xa0.
void DestroyRange_142588f40(Elem_142588f40* cur, Elem_142588f40* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace f4m_142588f40

// @f4 0x142588fb0
namespace f4m_142588fb0 {
extern "C" {
    extern void (*DAT_142c176f8)(void* p);
    extern void (*DAT_1465a34c0)(void* p);
}

struct Elem_142588fb0 {
    void* buf;
    void* last;
    void* end;
    uint8_t pad18[0x88];

    void Destroy() {
        if (buf) {
            DAT_142c176f8(this);
            DAT_1465a34c0(buf);
            buf = NULL;
            last = NULL;
            end = NULL;
        }
    }
};


// src: reasoned name
void DestroyRange_142588fb0(Elem_142588fb0* cur, Elem_142588fb0* end);


// Destroys and frees element buffers across [cur, end) with stride 0xa0.
void DestroyRange_142588fb0(Elem_142588fb0* cur, Elem_142588fb0* end)
{
    for (; cur != end; ++cur) {
        if (cur) {
            cur->Destroy();
        }
    }
}
}   // namespace f4m_142588fb0
