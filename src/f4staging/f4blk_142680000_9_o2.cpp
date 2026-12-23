// src/f4staging/f4blk_142680000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <cstring>
#include <stdint.h>
#include <vector>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <xutility>

// @f4 0x142689090
namespace f4m_142689090 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetUgcMtxPurchaseFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetUgcMtxPurchaseFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_142689090

// @f4 0x142689130
namespace f4m_142689130 {
extern void (*DAT_1465a34c0)(void* memory);   // free routine
void FreeDefaultAlignedAllocation(void* p);

struct Buffer_142689130
{
    Buffer_142689130() : data(0), size(0), capacity(0) {}
    ~Buffer_142689130()
    {
        if (data)
        {
            DAT_1465a34c0(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
    static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }

    void* FUN_142689130(uint32_t flags);

    void* data;
    uint64_t size;
    uint64_t capacity;
};

void* Buffer_142689130::FUN_142689130(uint32_t flags)
{
    this->~Buffer_142689130();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142689130

// @f4 0x142689180
namespace f4m_142689180 {
void FUN_142688dc0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142689180(void* apArg1, int apArg2)
{
    FUN_142688dc0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142689180

// @f4 0x1426891b0
namespace f4m_1426891b0 {
struct LogChannel;
struct Logger;
struct StringBuilder;

extern Logger* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern LogChannel DAT_1430383c0;

void FUN_142577820(int level, LogChannel* channel, const char* message);
size_t FUN_14259b740(const char* text);
void FUN_142689220(StringBuilder* builder, const char* text, size_t length);

// Appends a C string; a null string is reported as a warning instead.
void FUN_1426891b0(StringBuilder* builder, const char* text)
{
    if (!text)
    {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
            FUN_142577820(4, &DAT_1430383c0, "Appending FixedString with nullptr");
        return;
    }
    FUN_142689220(builder, text, FUN_14259b740(text));
}
}   // namespace f4m_1426891b0

// @f4 0x142689220
namespace f4m_142689220 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void FUN_142577820(int32_t level, const char* tag, const char* msg);

struct DynFixedString_142689220 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x20];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x1f);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void FUN_14259b0e0(DynFixedString_142689220* self, size_t needed);

void DynFixedString_142689220::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            FUN_14259b0e0(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_142689220

// @f4 0x1426893a0
namespace f4m_1426893a0 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void FUN_1426893a0(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace f4m_1426893a0

// @f4 0x1426893e0
namespace f4m_1426893e0 {
// FUN_1426893e0: virtual slot 1 of CallbackBind<Callback<UniquePtr<PurchaseResult>, HttpResponseInfo>, UgcMtxPurchaseFlow>.
// // src: RTTI (owner string in pack.json)

namespace bnet {
struct Slots { void* arg; void* out; };
typedef void (__cdecl *Fn0)(void*) throw(...);
typedef void (__cdecl *Fn1)(void*, void*, void*, void*, void*) throw(...);
struct FnGuard {
    void* arg;
    Fn0 fn;
    ~FnGuard() throw(...) { if (fn) fn(0); }
};
class CallbackBind {
public:
    void*       m_ptr8;
    char        m_flag;
    char        m_pad11[0x7];
    void*       m_arg;
    Fn0         m_fn;
    void*       m_ptr28;
    char        m_out30;
    char        m_pad31[0x427];
    void*       m_table458;
    Fn1         m_vfn460;
    int         m_idx468;
    virtual void Invoke();
};
void CallbackBind::Invoke()
{
    void* ptr28 = m_ptr28;
    if (!m_flag)
    {
        FnGuard g;
        Fn0 fn = m_fn;
        m_fn = 0;
        g.fn = fn;
        void* arg = m_arg;
        m_arg = 0;
        g.arg = arg;
        if (g.fn) g.fn(g.arg);
    }
    void* target = (char*)m_table458 + (int64_t)(int)m_idx468;
    void* p8 = m_ptr8;
    Slots s = { &m_arg, &m_out30 };
    m_vfn460(target, p8, s.arg, ptr28, s.out);
}
}
}   // namespace f4m_1426893e0

// @f4 0x142689470
namespace f4m_142689470 {
// src: REASONED sets the field to the observed constant.
void SetByteAt1B8To1(uint8_t* fields) {
    fields[440] = 0x1;
}
}   // namespace f4m_142689470

// @f4 0x142689480
namespace f4m_142689480 {
// Does nothing (an empty override or callback).
void FUN_142689480()
{
}
}   // namespace f4m_142689480

// @f4 0x142689490
namespace f4m_142689490 {
extern void (*DAT_1465a34c0)(void* memory);   // free routine

struct Buffer_142689490
{
    void* data;                 // 0x00
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10
    char pad[0x28];             // 0x18
};

struct Owner_142689490
{
    char pad[0x18];
    uint64_t count;             // 0x18
    Buffer_142689490 buffers[1];// 0x20

    void FUN_142689490();
};

void Owner_142689490::FUN_142689490()
{
    for (uint64_t i = 0; i < count; ++i)
    {
        Buffer_142689490& b = buffers[i];
        if (b.data)
        {
            DAT_1465a34c0(b.data);
            b.data = 0;
            b.size = 0;
            b.capacity = 0;
        }
    }
}
}   // namespace f4m_142689490

// @f4 0x1426894f0
namespace f4m_1426894f0 {
class CallbackBind_1426894f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426894f0Ptr
{
public:
    ~CallbackBind_1426894f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426894f0* m_ptr;
    void (*m_deleter)(CallbackBind_1426894f0*);
};

CallbackBind_1426894f0Ptr FUN_142686b00(const CallbackBind_1426894f0& source);
FUN_142590ef0 FUN_142687270(CallbackBind_1426894f0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x1426894f0.
class CallbackBind_1426894f0
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x1426894f0
FUN_142590ef0 CallbackBind_1426894f0::Clone() const
{
    return FUN_142687270(FUN_142686b00(*this));
}
}   // namespace f4m_1426894f0

// @f4 0x142689550
namespace f4m_142689550 {
class CallbackBind_142689550;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425d3b30
{
public:
    ~FUN_1425d3b30();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142689550Ptr
{
public:
    ~CallbackBind_142689550Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142689550* m_ptr;
    void (*m_deleter)(CallbackBind_142689550*);
};

CallbackBind_142689550Ptr FUN_142686c20(const CallbackBind_142689550& source);
FUN_1425d3b30 FUN_1426872d0(CallbackBind_142689550Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142689550.
class CallbackBind_142689550
{
public:
    virtual FUN_1425d3b30 Clone() const;
};

// src: PDB 1.10.155 0x142689550
FUN_1425d3b30 CallbackBind_142689550::Clone() const
{
    return FUN_1426872d0(FUN_142686c20(*this));
}
}   // namespace f4m_142689550

// @f4 0x1426895b0
namespace f4m_1426895b0 {
struct _1426895b0_Holder {
    uint64_t* myfirst;
    uint64_t* mylast;
    uint64_t* myend;
    size_t count;
    uint64_t items[1];

    // src: reasoned name
    void ReserveAndCopy(size_t cap);
};


extern "C" void __fastcall FUN_142689e30(_1426895b0_Holder* self, size_t n);
extern "C" void __fastcall FUN_142689ec0(_1426895b0_Holder* self, size_t n);

// Reserves vector capacity and appends each stored item into the buffer.
void _1426895b0_Holder::ReserveAndCopy(size_t cap) {
    if ((size_t)(myend - myfirst) < cap) {
        if (cap > 0x1fffffffffffffffULL) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142689e30(this, cap);
    }
    for (size_t i = 0; i < count; ++i) {
        const uint64_t* ptr = &items[i];
        uint64_t* last = mylast;
        if (ptr < last && myfirst <= ptr) {
            size_t off = ptr - myfirst;
            if (last == myend) {
                FUN_142689ec0(this, 1);
            }
            if (mylast) {
                *mylast = myfirst[off];
            }
        } else {
            if (last == myend) {
                FUN_142689ec0(this, 1);
            }
            if (mylast) {
                *mylast = *ptr;
            }
        }
        ++mylast;
    }
}
}   // namespace f4m_1426895b0

// @f4 0x1426896a0
namespace f4m_1426896a0 {
struct Object_1426896a0 {
    char pad00[0x2d8];
    bool loaded;  // 2D8
};
void FUN_1426427e0(Object_1426896a0* object);
void FUN_1425fc720(Object_1426896a0* object);

// Runs FUN_1426427e0 when loaded, then FUN_1425fc720.
void FUN_1426896a0(Object_1426896a0* object)
{
    if (object->loaded) {
        FUN_1426427e0(object);
    }
    FUN_1425fc720(object);
}
}   // namespace f4m_1426896a0

// @f4 0x1426896d0
namespace f4m_1426896d0 {
extern float DAT_142c48d60;
class Base_1426896d0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsFull();  // slot 5
};

// 1 when the owning object (0x120 before this part) reports full (slot 5), else the value at +0x1bc.
float FUN_1426896d0(char* part)
{
    Base_1426896d0* owner = reinterpret_cast<Base_1426896d0*>(part - 0x120);
    if (owner->IsFull()) {
        return DAT_142c48d60;
    }
    return *reinterpret_cast<float*>(part + 0x1bc);
}
}   // namespace f4m_1426896d0

// @f4 0x142689790
namespace f4m_142689790 {
class CallbackBind_142689790;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142689790Ptr
{
public:
    ~CallbackBind_142689790Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142689790* m_ptr;
    void (*m_deleter)(CallbackBind_142689790*);
};

CallbackBind_142689790Ptr FUN_142686bc0(CallbackBind_142689790& source);
FUN_142590ef0 FUN_142687270(CallbackBind_142689790Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142689790.
class CallbackBind_142689790
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x142689790
FUN_142590ef0 CallbackBind_142689790::MakePtr()
{
    return FUN_142687270(FUN_142686bc0(*this));
}
}   // namespace f4m_142689790

// @f4 0x1426897f0
namespace f4m_1426897f0 {
class CallbackBind_1426897f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425d3b30
{
public:
    ~FUN_1425d3b30();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_1426897f0Ptr
{
public:
    ~CallbackBind_1426897f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_1426897f0* m_ptr;
    void (*m_deleter)(CallbackBind_1426897f0*);
};

CallbackBind_1426897f0Ptr FUN_142686c50(CallbackBind_1426897f0& source);
FUN_1425d3b30 FUN_1426872d0(CallbackBind_1426897f0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x1426897f0.
class CallbackBind_1426897f0
{
public:
    virtual FUN_1425d3b30 MakePtr();
};

// src: PDB 1.10.155 0x1426897f0
FUN_1425d3b30 CallbackBind_1426897f0::MakePtr()
{
    return FUN_1426872d0(FUN_142686c50(*this));
}
}   // namespace f4m_1426897f0

// @f4 0x142689850
namespace f4m_142689850 {
struct VObj {
    virtual void v0();
    virtual void v1();
};

struct CG {
    VObj* pObj;
    void (*pFn)(VObj*);
    ~CG()
    {
        if (pFn != 0)
            pFn(pObj);
    }
};

struct Owner {
    virtual void o0();
    virtual void o1();
    virtual void o2();
    virtual void o3(CG* arg);
};

extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern void* DAT_1465a22c8;

void FUN_1425ee650(int32_t level, const char* text);
CG FUN_142685d60(void* extra);

// The callback goes to the owner, or is told off directly when there is none.
static __forceinline void Dispatch(__int64 a0, const CG& cb)
{
    Owner* owner = *(Owner**)((uint8_t*)a0 + 0x148);
    if (owner != 0) {
        owner->o3(const_cast<CG*>(&cb));
    } else {
        cb.pObj->v1();
    }
}

void FUN_142689850(__int64 a0)
{
    void* cbptr = *(void**)((uint8_t*)a0 + 0x150);
    if (cbptr == 0) {
        if (DAT_1465a22c8 != cbptr && DAT_1438b09d4 <= 5 && DAT_1438b09d8 >= 0) {
            FUN_1425ee650((int)((uintptr_t)cbptr + 5),
                "Call to OnCompletion with m_callback null, likely caused by concurrent callback from multiple threads\n");
        }
        return;
    }
    if (*(uint8_t*)((uint8_t*)a0 + 0x2d8) != 0) {
        *(uint64_t*)((uint8_t*)cbptr + 0x28) = 0x3000000000008ULL;
    }
    Dispatch(a0, FUN_142685d60((void*)((uint8_t*)a0 + 0x150)));
}
}   // namespace f4m_142689850

// @f4 0x142689b80
namespace f4m_142689b80 {
struct FixedStr {
    void* vt; unsigned __int64 length; char buf[0x200];
    void FUN_1425fc510(const char* s, unsigned __int64 n);
    void Assign(const FixedStr& o) { length = 0; buf[0] = 0; FUN_1425fc510(o.buf, o.length); }
};
struct Params { unsigned int a, b; FixedStr name; FixedStr path; };
struct State { char pad[0x28]; void* user; unsigned int a, b; FixedStr name; FixedStr path; };
struct Loader {
    char pad[0x150]; State* state;
    void FUN_142689850();
    void FUN_142689b80(void* x, void* y, void* user, const Params& p);
};
void Loader::FUN_142689b80(void* x, void* y, void* user, const Params& p) {
    state->user = user;
    State* s = state;
    s->a = p.a;
    s->b = p.b;
    s->name.Assign(p.name);
    s->path.Assign(p.path);
    FUN_142689850();
}
}   // namespace f4m_142689b80

// @f4 0x142689c30
namespace f4m_142689c30 {
// A string in a fixed buffer: its length, then the characters.  src: reasoned name
struct FixedString;

// Replaces the string's contents with the given characters.  src: reasoned name
void FUN_1425fc510(FixedString* string, const char* text, size_t length);

// src: reasoned name
struct FixedString {
    void InitFrom(const FixedString& other)
    {
        length = 0;
        text[0] = 0;
        FUN_1425fc510(this, other.text, other.length);
    }

    char unknown000[8];
    size_t length;
    char text[0x200];
};


// A pair of ids with two strings.  src: reasoned name
struct EntryInfo {
    uint32_t first;
    uint32_t second;
    FixedString name;
    FixedString value;
};

// An object holding a copy of an entry.  src: reasoned name
struct EntryHolder {
    char unknown000[0x30];
    EntryInfo info;

    void FUN_142689c30(const EntryInfo* source);
};

// Copies the entry in.
void EntryHolder::FUN_142689c30(const EntryInfo* source)
{
    info.first = source->first;
    info.second = source->second;
    info.name.InitFrom(source->name);
    info.value.InitFrom(source->value);
}
}   // namespace f4m_142689c30

// @f4 0x142689ce0
namespace f4m_142689ce0 {
extern "C" void (__fastcall* DAT_1465a34c0)(void* p);

struct _142689ce0_Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x28];
};

// src: reasoned name
void __fastcall DestroyRange_142689ce0(_142689ce0_Item* unused, _142689ce0_Item* first, _142689ce0_Item* last) {
    for (_142689ce0_Item* it = first; it != last; ++it) {
        if (it && it->a) {
            DAT_1465a34c0(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace f4m_142689ce0

// @f4 0x142689e30
namespace f4m_142689e30 {
// Reallocates a vector of pointers to hold exactly the requested capacity, moving the existing elements into the
// new block through the module's allocation hooks (std::vector::_Reallocate shape).

extern "C" void* (*DAT_1465a34b8)(size_t byteCount); // allocation hook
extern "C" void (*DAT_1465a34c0)(void* block);       // free hook

struct PointerAllocator
{
    void** allocate(size_t count) { return (void**)DAT_1465a34b8(count * sizeof(void*)); }
    void deallocate(void** block, size_t) { DAT_1465a34c0(block); }
};

struct MoveIteratorTag
{
};

inline MoveIteratorTag PointerCategory(void**, void**)
{
    return MoveIteratorTag();
}

// Uninitialized move of [first, last) into dest; returns the end of the destination range.
void** FUN_142687af0(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void FUN_142689e30(size_t newCapacity);
};

void PointerVector::FUN_142689e30(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        FUN_142687af0(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
    }
    catch (...)
    {
        allocator.deallocate(newBlock, newCapacity);
        throw;
    }
    size_t oldSize = last - first;
    if (first != 0)
        allocator.deallocate(first, end - first);
    end = newBlock + newCapacity;
    last = newBlock + oldSize;
    first = newBlock;
}
}   // namespace f4m_142689e30

// @f4 0x142689ec0
namespace f4m_142689ec0 {
struct PointerVector
{
    void** first;
    void** last;
    void** limit;

    size_t Size() const { return last - first; }
    size_t Capacity() const { return limit - first; }
    size_t UnusedCapacity() const { return limit - last; }
    size_t MaxSize() const { return SIZE_MAX / sizeof(void*); }

    size_t GrowthCapacity(size_t required) const
    {
        size_t capacity = Capacity();
        capacity = MaxSize() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
        if (capacity < required)
            capacity = required;
        return capacity;
    }

    void FUN_142689e30(size_t capacity);
    void FUN_142689ec0(size_t additional);
};

void PointerVector::FUN_142689ec0(size_t additional)
{
    if (UnusedCapacity() < additional)
    {
        if (MaxSize() - Size() < additional)
            std::_Xlength_error("vector<T> too long");

        return FUN_142689e30(GrowthCapacity(Size() + additional));
    }
}
}   // namespace f4m_142689ec0

// @f4 0x142689f50
namespace f4m_142689f50 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142689f50(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142689f50

// @f4 0x142689f80
namespace f4m_142689f80 {
extern "C" void* DAT_1465a34c0;

struct Cls_142689f80 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* unk10;
};

extern "C" void FUN_142689f80(Cls_142689f80* self)
{
    uint8_t* rbx = self->begin;
    if (rbx != nullptr) {
        uint8_t* rsi = self->end;
        if (rbx != rsi) {
            do {
                if (rbx != nullptr) {
                    void* rcx = *reinterpret_cast<void**>(rbx);
                    if (rcx != nullptr) {
                        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(rcx);
                        *reinterpret_cast<void**>(rbx) = nullptr;
                        *reinterpret_cast<void**>(rbx + 8) = nullptr;
                        *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
                    }
                }
                rbx += 0x40;
            } while (rbx != rsi);
        }
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = nullptr;
    }
}
}   // namespace f4m_142689f80
