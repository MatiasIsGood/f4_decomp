// src/f4staging/f4blk_142690000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <type_traits>
#include <new>
#include <cstdint>
#include <utility>
#include <stdint.h>

// @f4 0x142695000
namespace f4m_142695000 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142695070(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142695000(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142695070);
}
}   // namespace f4m_142695000

// @f4 0x142695040
namespace f4m_142695040 {
extern void* DAT_1465a34c0;

void FUN_142695950(void* apArg1);

void FUN_142695040(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_142695950(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142695040

// @f4 0x142695070
namespace f4m_142695070 {
struct TaskResource;

extern void (*DAT_1465a34c0)(TaskResource* resource);
void FUN_142695950(TaskResource* resource);

void FUN_142695070(TaskResource* resource)
{
    if (resource)
    {
        FUN_142695950(resource);
        DAT_1465a34c0(resource);
    }
}
}   // namespace f4m_142695070

// @f4 0x1426950b0
namespace f4m_1426950b0 {
extern void* (*DAT_1465a34b8)(size_t size);
struct Block_1426950b0 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x300];
};

// Clears the block's first four pointers.
inline Block_1426950b0* InitBlock_1426950b0(Block_1426950b0* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x320-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_1426950b0* FUN_1426950b0()
{
    void* memory = DAT_1465a34b8(0x320);
    return memory ? InitBlock_1426950b0(static_cast<Block_1426950b0*>(memory)) : 0;
}
}   // namespace f4m_1426950b0

// @f4 0x1426950f0
namespace f4m_1426950f0 {
extern void (*DAT_1465a34c0)(void* allocation);

struct BufferRange {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void Release()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct BufferWorkspace {
    BufferRange primary;
    std::aligned_storage<0x48, 8>::type workspaceState;
    BufferRange scratch;
};

void FUN_1426950f0(BufferWorkspace* workspace)
{
    if (workspace) {
        workspace->scratch.Release();
        workspace->primary.Release();
    }
}
}   // namespace f4m_1426950f0

// @f4 0x142695150
namespace f4m_142695150 {
namespace bnet { namespace Status { struct ExtServerStatusResult { class StatusEntry {
public:
    StatusEntry(const StatusEntry&);
}; }; } }
typedef bnet::Status::ExtServerStatusResult::StatusEntry Entry;
Entry* FUN_142695150(Entry* dest, const Entry* src)
{
    return new (dest) Entry(*src);
}
}   // namespace f4m_142695150

// @f4 0x142695180
namespace f4m_142695180 {
// A value owned together with the routine that releases it.
struct OwnedValue {
    void Swap(OwnedValue& other)
    {
        void (*savedRelease)(void*) = release;
        release = other.release;
        other.release = savedRelease;
        void* savedValue = value;
        value = other.value;
        other.value = savedValue;
    }

    void Reset()
    {
        if (release) {
            release(value);
        }
        value = 0;
    }

    void* value;
    void (*release)(void* value);
};

struct ValueSlot {
    void FUN_142695180(OwnedValue& incoming);

    uint64_t unk00;
    uint64_t unk08;
    bool filled;
    OwnedValue held;
};

// Takes over the incoming value: the slot is marked filled, the two change places, and what the slot held before
// is released.
void ValueSlot::FUN_142695180(OwnedValue& incoming)
{
    filled = true;
    held.Swap(incoming);
    incoming.Reset();
}
}   // namespace f4m_142695180

// @f4 0x1426951d0
namespace f4m_1426951d0 {
namespace bnet {

class BaseTarget_1426951d0 {};
class DerivedSource_1426951d0 : public BaseTarget_1426951d0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426951d0> FUN_1426951d0(
    bnet::UniquePtr<bnet::DerivedSource_1426951d0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426951d0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426951d0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426951d0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426951d0>(static_cast<bnet::BaseTarget_1426951d0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426951d0

// @f4 0x142695200
namespace f4m_142695200 {
struct Request142695200;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426951d0(Request142695200* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142695200 {
    Request142695200* FUN_142695200(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request142695200* Request142695200::FUN_142695200(void* name, void* unused, void* context)
{
    FUN_1426951d0(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_142695200

// @f4 0x142695240
namespace f4m_142695240 {
struct _Vec_142695240 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_142695240 {
    _Vec_142695240 a;
    uint8_t pad18[0x48];
    _Vec_142695240 b;
    uint8_t pad_tail[0x48];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_142695240(_Vec_142695240* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_142695240(_Elem_142695240* e) {
    if (e) {
        ClearVec_142695240(&e->b);
        ClearVec_142695240(&e->a);
    }
}

// Destroys vector pairs across [0x60] stride 0xc0.
// src: reasoned name
void DestroyRange_142695240(_Elem_142695240* first, _Elem_142695240* last) {
    for (; first != last; ++first) {
        DestroyElem_142695240(first);
    }
}
}   // namespace f4m_142695240

// @f4 0x1426952e0
namespace f4m_1426952e0 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_1426952e0 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_1426952e0 {
    _Vec_1426952e0 a;
    uint8_t pad18[0x48];
    _Vec_1426952e0 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_1426952e0(void* unused1, void* unused2, _Pair_1426952e0* p) {
    if (p) {
        if (p->b.ptr) {
            DAT_1465a34c0(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            DAT_1465a34c0(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace f4m_1426952e0

// @f4 0x142695340
namespace f4m_142695340 {
namespace bnet {
namespace Status {

class ExtServerStatusResult
{
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& a_rhs);
    };
};

}  // namespace Status
}  // namespace bnet

// The allocator of a container of status entries (stateless, without a construct member of its own).
struct StatusEntryAllocator_142695340
{
};

// std::_Alloc_construct's default path for an allocator without construct: copy-constructs a_value into the
// memory at a_where (nothing when a_where is null). The tag and the allocator are not used.
void FUN_142695340(std::_Wrap_int, StatusEntryAllocator_142695340&, bnet::Status::ExtServerStatusResult::StatusEntry* a_where, const bnet::Status::ExtServerStatusResult::StatusEntry& a_value)
{
    ::new (static_cast<void*>(a_where)) bnet::Status::ExtServerStatusResult::StatusEntry(a_value);
}
}   // namespace f4m_142695340

// @f4 0x142695380
namespace f4m_142695380 {
struct Tag
{
};
void FUN_1426953c0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_142695380(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426953c0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142695380

// @f4 0x1426953c0
namespace f4m_1426953c0 {
// src: PDB 1.10.155

namespace bnet {
namespace Status {
struct ExtServerStatusResult {
    class StatusEntry {
    public:
        uint8_t unk00[0xc0];
        StatusEntry(const StatusEntry&);
        ~StatusEntry();
    };
};
}
}

struct Alloc_1426953c0 {
    // src: rollback invokes the allocator with the element slot.
    void destroy_FUN_1426954d0(bnet::Status::ExtServerStatusResult::StatusEntry* p);
};

bnet::Status::ExtServerStatusResult::StatusEntry* UninitMove_1426953c0(
    bnet::Status::ExtServerStatusResult::StatusEntry* _First,
    bnet::Status::ExtServerStatusResult::StatusEntry* _Last,
    bnet::Status::ExtServerStatusResult::StatusEntry* _Dest,
    Alloc_1426953c0& _Al)
{
    bnet::Status::ExtServerStatusResult::StatusEntry* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) bnet::Status::ExtServerStatusResult::StatusEntry(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy_FUN_1426954d0(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1426953c0

// @f4 0x142695430
namespace f4m_142695430 {
// FUN_142695430: passes its four arguments on to FUN_1426953c0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142695430 {
};

void FUN_1426953c0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142695430 a_tag);

void FUN_142695430(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142695430 tag;
    FUN_1426953c0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142695430

// @f4 0x142695470
namespace f4m_142695470 {
namespace bnet {
namespace Status {

class ExtServerStatusResult
{
public:
    class StatusEntry
    {
    public:
        StatusEntry(const StatusEntry& a_rhs);
    };
};

}  // namespace Status
}  // namespace bnet

// The allocator of a container of status entries (it holds no state).
struct StatusEntryAllocator_142695470 {
    void FUN_142695470(bnet::Status::ExtServerStatusResult::StatusEntry* a_where, const bnet::Status::ExtServerStatusResult::StatusEntry& a_value);
};

// Copy-constructs a_value into the memory at a_where (nothing when a_where is null).
void StatusEntryAllocator_142695470::FUN_142695470(bnet::Status::ExtServerStatusResult::StatusEntry* a_where, const bnet::Status::ExtServerStatusResult::StatusEntry& a_value)
{
    ::new (static_cast<void*>(a_where)) bnet::Status::ExtServerStatusResult::StatusEntry(a_value);
}
}   // namespace f4m_142695470

// @f4 0x1426954a0
namespace f4m_1426954a0 {
// src: placeholder name FUN_1426954a0 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_1425dc7b0(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_1425dc7b0(this, &other); }
};

void FUN_1426954a0(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426954a0

// @f4 0x1426954d0
namespace f4m_1426954d0 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_1426954d0 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_1426954d0 {
    _Vec_1426954d0 a;
    uint8_t pad18[0x48];
    _Vec_1426954d0 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_1426954d0(void* unused, _Pair_1426954d0* p) {
    if (p) {
        if (p->b.ptr) {
            DAT_1465a34c0(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            DAT_1465a34c0(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace f4m_1426954d0

// @f4 0x142695530
namespace f4m_142695530 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_142695530 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_142695530 {
    _Vec_142695530 a;
    uint8_t pad18[0x48];
    _Vec_142695530 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_142695530(void* unused, _Pair_142695530* p) {
    if (p) {
        if (p->b.ptr) {
            DAT_1465a34c0(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            DAT_1465a34c0(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace f4m_142695530

// @f4 0x142695620
namespace f4m_142695620 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142695620;
void FUN_14260e0f0(SmallVec_142695620* self, size_t cap);
void FUN_142610640(SmallVec_142695620* self, const char* const* val);

struct SmallVec_142695620 {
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

struct CbSlot_142695620 {
    uint8_t unk00[0x18];
    ~CbSlot_142695620();
};

struct CbBase_142695620 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142695620 Clone() const;
};

struct Member215d8_142695620;
void FUN_142674c80(Member215d8_142695620* self);
struct Member215d8_142695620 {
    uint8_t unk00[0x1070];
    Member215d8_142695620() { FUN_142674c80(this); }
    ~Member215d8_142695620();
};

struct HttpRequestBase_142695620;
void FUN_14267e320(HttpRequestBase_142695620* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142695620 {
    virtual ~HttpRequestBase_142695620();
    uint8_t unk08[0x1158];
    SmallVec_142695620 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142695620(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142695cb0 { void AddUserAgentHeader(const void* globalInfo); };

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
namespace Status { class ExtServerStatusResult; }
template <class Cb>
class HttpRequest : public HttpRequestBase_142695620 {
public:
    Member215d8_142695620 m_215d8;
    CbSlot_142695620 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142695620& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::Status::ExtServerStatusResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142695620& cb, bool a7)
    : HttpRequestBase_142695620(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142695cb0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142695620

// @f4 0x1426958f0
namespace f4m_1426958f0 {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*DAT_1465a34c0)(void*);

// Releases the owned block and clears the three pointers.
void FUN_1426958f0(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1426958f0

// @f4 0x142695920
namespace f4m_142695920 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142695920(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142695920

// @f4 0x142695950
namespace f4m_142695950 {
// Placeholder element type used by the range destructor in this translation unit.
struct _Elem_142696860;

// Shared range-destructor helper: destroys two arrays inside each 0xC0-byte element.
void DestroyRange_142696860(void* owner, _Elem_142696860* first, _Elem_142696860* last);

// Frees the inline element arrays held by every bucket of the owning object.
void FUN_142696090(void* owner);

// Global deallocation function pointer used by the engine's containers.
extern void (*DAT_1465a34c0)(void*);

// Container: a range of 0xC0-byte elements plus a bucket count.
struct ElementContainer {
    _Elem_142696860* first;      // +0x00
    _Elem_142696860* last;       // +0x08
    _Elem_142696860* storageEnd; // +0x10
    uint64_t bucketCount;        // +0x18
};

// src: reasoned name from the container layout; the target itself stays anonymous.
void FUN_142695950(ElementContainer* owner)
{
    try {
        if (owner->first == owner->last) {
            FUN_142696090(owner);
        } else {
            DestroyRange_142696860(owner, owner->first, owner->last);
            owner->last = owner->first;
        }
        owner->bucketCount = 0;
        if (owner->first) {
            DestroyRange_142696860(owner, owner->first, owner->last);
            DAT_1465a34c0(owner->first);
            owner->first = nullptr;
            owner->last = nullptr;
            owner->storageEnd = nullptr;
        }
    } catch (...) {
        FUN_142696090(owner);
    }
}
}   // namespace f4m_142695950

// @f4 0x1426959d0
namespace f4m_1426959d0 {
extern "C" {
    extern void* DAT_14306a698;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426959d0 {
    ~Member_1426959d0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426959d0 {
    void* vftable;
    ~Base_1426959d0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426959d0 : public Base_1426959d0 {
    char unk08[0x215d0];
    Member_1426959d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426959d0();
};

// src: PDB 1.10.155
HttpRequest_1426959d0::~HttpRequest_1426959d0() {
    vftable = &DAT_14306a698;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426959d0

// @f4 0x142695a30
namespace f4m_142695a30 {
extern void (*DAT_1465a34c0)(void* apMemory);
void FUN_142696860(void* apThis, void* apFirst, void* apLast);

void FUN_142695a30(void** apThis)
{
	if (apThis[0])
	{
		FUN_142696860(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_142695a30

// @f4 0x142695a80
namespace f4m_142695a80 {
extern "C" {
    extern void* DAT_14306a698;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142695a80 {
    ~Member_142695a80() {
        FUN_14260c2a0(this);
    }
};

struct Base_142695a80 {
    void* vftable;
    ~Base_142695a80() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142695a80 : public Base_142695a80 {
    char unk08[0x215d0];
    Member_142695a80 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142695a80();
};

// src: PDB 1.10.155
HttpRequest_142695a80::~HttpRequest_142695a80() {
    vftable = &DAT_14306a698;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142695a80

// @f4 0x142695b10
namespace f4m_142695b10 {
extern "C" {
    extern void* DAT_14306a698;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142695b10 {
    ~Member_142695b10() {
        FUN_14260c2a0(this);
    }
};

struct Base_142695b10 {
    void* vftable;
    ~Base_142695b10() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142695b10 : public Base_142695b10 {
    char unk08[0x215d0];
    Member_142695b10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142695b10() {
        vftable = &DAT_14306a698;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142695b10(HttpRequest_142695b10* p, unsigned int flags) {
    p->~HttpRequest_142695b10();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142695b10

// @f4 0x142695b90
namespace f4m_142695b90 {
void FUN_142695950(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142695b90(void* apArg1, int apArg2)
{
    FUN_142695950(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142695b90

// @f4 0x142695bc0
namespace f4m_142695bc0 {
extern "C" {
    extern void* DAT_14306a698;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142695bc0 {
    ~Member_142695bc0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142695bc0 {
    void* vftable;
    ~Base_142695bc0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142695bc0 : public Base_142695bc0 {
    char unk08[0x215d0];
    Member_142695bc0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142695bc0() {
        vftable = &DAT_14306a698;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* FUN_142695bc0(HttpRequest_142695bc0* p, unsigned int flags) {
    p->~HttpRequest_142695bc0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142695bc0

// @f4 0x142695c40
namespace f4m_142695c40 {
uint64_t FUN_140003110(uint64_t);
extern uint64_t (*DAT_1465a34c0)(uint64_t);

uint64_t FUN_142695c40(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    if (!(value181 == 0)) {
        DAT_1465a34c0(value181);
        *reinterpret_cast<uint64_t*>(arg1 + 0x60) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
    }
    const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value491 == 0)) {
        DAT_1465a34c0(value491);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        FUN_140003110(arg1);
    }
    return arg1;
}
}   // namespace f4m_142695c40
