// src/f4staging/f4blk_142630000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <new>

// @f4 0x142638030
namespace f4m_142638030 {
void FUN_142637c00();
void FUN_142638070(void* a1);

void FUN_142638030(void* a1)
{
    void* ptr1 = *(void**)((char*)a1 + 8);
    void* ptr2 = a1;
    if (*(void**)a1 == ptr1)
    {
        FUN_142637c00();
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
    else
    {
        FUN_142638070(ptr2);
        *(void**)((char*)ptr2 + 0x18) = nullptr;
    }
}
}   // namespace f4m_142638030

// @f4 0x142638070
namespace f4m_142638070 {
struct bnet_UgcAuthor {  // src: PDB 1.10.155
    void* field_00;
    void* field_08;
    void* field_10;
    char pad_18[0x30];
};

struct bnet_vector_UgcAuthor {  // src: PDB 1.10.155
    bnet_UgcAuthor* start;
    bnet_UgcAuthor* end;
};

typedef void (*FreeFn)(void*);
extern FreeFn DAT_1465a34c0;

void FUN_142638070(bnet_vector_UgcAuthor* pVector) {  // src: PDB 1.10.155 std::vector<bnet::UgcAuthor,...>::clear
    bnet_UgcAuthor* end = pVector->end;
    bnet_UgcAuthor* start = pVector->start;
    if (start != end) {
        do {
            if (start != NULL && start->field_00 != NULL) {
                DAT_1465a34c0(start->field_00);
                start->field_00 = NULL;
                start->field_08 = NULL;
                start->field_10 = NULL;
            }
            start++;
        } while (start != end);
        pVector->end = pVector->start;
    } else {
        pVector->end = start;
    }
}
}   // namespace f4m_142638070

// @f4 0x142638110
namespace f4m_142638110 {
extern void* DAT_1465a34c0;

void FUN_142638110(void* apArg1, void* apArg2)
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
}   // namespace f4m_142638110

// @f4 0x142638170
namespace f4m_142638170 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142638170(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142638170

// @f4 0x1426381b0
namespace f4m_1426381b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426381b0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426381b0

// @f4 0x142638220
namespace f4m_142638220 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142638290(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142638220(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142638290);
}
}   // namespace f4m_142638220

// @f4 0x142638260
namespace f4m_142638260 {
extern void* DAT_1465a34c0;

void FUN_142638850(void* apArg1);

void FUN_142638260(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_142638850(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142638260

// @f4 0x142638290
namespace f4m_142638290 {
extern void* DAT_1465a34c0;

void FUN_142638850(void* apArg1);

void FUN_142638290(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_142638850(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142638290

// @f4 0x1426382c0
namespace f4m_1426382c0 {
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

// Allocates a 0x2820-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* FUN_1426382c0()
{
    void* memory = DAT_1465a34b8(0x2820);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_1426382c0

// @f4 0x142638320
namespace f4m_142638320 {
struct MovePair_142638320 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142638320& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142638320 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142638320 pair;

    void FUN_142638320(MovePair_142638320* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142638320::FUN_142638320(MovePair_142638320* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142638320

// @f4 0x142638370
namespace f4m_142638370 {
namespace bnet {

class BaseTarget_142638370 {};
class DerivedSource_142638370 : public BaseTarget_142638370 {};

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
bnet::UniquePtr<bnet::BaseTarget_142638370> FUN_142638370(
    bnet::UniquePtr<bnet::DerivedSource_142638370>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142638370*))
{
    bnet::UniquePtr<bnet::DerivedSource_142638370> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142638370>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142638370>(static_cast<bnet::BaseTarget_142638370*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142638370

// @f4 0x1426383a0
namespace f4m_1426383a0 {
extern const char DAT_1425fbb30[];
void FUN_142638370(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1426383a0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142638370(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_1426383a0

// @f4 0x1426383d0
namespace f4m_1426383d0 {
typedef uint8_t SlotStorage200[0x200];
extern void FUN_142638a70(SlotStorage200*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride200(SlotStorage200* begin, SlotStorage200* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142638a70(begin);
        }
    }
}
}   // namespace f4m_1426383d0

// @f4 0x142638410
namespace f4m_142638410 {
typedef uint8_t SlotStorage200[0x200];
extern void FUN_142638a70(SlotStorage200*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride200_142638410(SlotStorage200* begin, SlotStorage200* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142638a70(begin);
        }
    }
}
}   // namespace f4m_142638410

// @f4 0x142638520
namespace f4m_142638520 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142638520;
void FUN_14260e0f0(SmallVec_142638520* self, size_t cap);
void FUN_142610640(SmallVec_142638520* self, const char* const* val);

struct SmallVec_142638520 {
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

struct CbSlot_142638520 {
    uint8_t unk00[0x18];
    ~CbSlot_142638520();
};

struct CbBase_142638520 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142638520 Clone() const;
};

struct Member215d8_142638520;
void FUN_142674c80(Member215d8_142638520* self);
struct Member215d8_142638520 {
    uint8_t unk00[0x1070];
    Member215d8_142638520() { FUN_142674c80(this); }
    ~Member215d8_142638520();
};

struct HttpRequestBase_142638520;
void FUN_14267e320(HttpRequestBase_142638520* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142638520 {
    virtual ~HttpRequestBase_142638520();
    uint8_t unk08[0x1158];
    SmallVec_142638520 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142638520(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142638d80 { void AddUserAgentHeader(const void* globalInfo); };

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
class UgcNotification;
template <class Cb>
class HttpRequest : public HttpRequestBase_142638520 {
public:
    Member215d8_142638520 m_215d8;
    CbSlot_142638520 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142638520& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcNotification, 20, 1, bnet::_impl::StdAllocator<bnet::UgcNotification> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142638520& cb, bool a7)
    : HttpRequestBase_142638520(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142638d80*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142638520

// @f4 0x142638790
namespace f4m_142638790 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142638790(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142638790

// @f4 0x1426387c0
namespace f4m_1426387c0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426387c0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426387c0

// @f4 0x1426387f0
namespace f4m_1426387f0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_1426387f0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1426387f0

// @f4 0x142638820
namespace f4m_142638820 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142638820(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142638820

// @f4 0x142638850
namespace f4m_142638850 {
void FUN_142638a70(void* entry);
void FUN_142639540(void* owner);

// One 512-byte entry.
struct Entry {
    ~Entry() { FUN_142638a70(this); }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
};

// The library's release hook for heap blocks.
extern void (*DAT_1465a34c0)(void* block);

// Destroys an object in place.
template <class T>
inline void DestroyObject(T* object)
{
    if (object) {
        object->~T();
    }
}

// Destroys the objects in [first, last).
template <class T>
inline void DestroyRange(T* first, T* last)
{
    for (; first != last; ++first) {
        DestroyObject(first);
    }
}

// Owns an array of entries.
class EntryList {
public:
    void Release();

    Entry* first;
    Entry* last;
    Entry* end;
};

// src: reasoned name (destroys every entry and frees the array)
// Releases the list and every entry in it.
void EntryList::Release()
{
    FUN_142639540(this);
    if (first) {
        DestroyRange(first, last);
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142638850

// @f4 0x1426388c0
namespace f4m_1426388c0 {
extern "C" {
    extern void* DAT_1430561a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426388c0 {
    ~Member_1426388c0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426388c0 {
    void* vftable;
    ~Base_1426388c0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426388c0 : public Base_1426388c0 {
    char unk08[0x215d0];
    Member_1426388c0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426388c0();
};

// src: PDB 1.10.155
HttpRequest_1426388c0::~HttpRequest_1426388c0() {
    vftable = &DAT_1430561a8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426388c0

// @f4 0x142638920
namespace f4m_142638920 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142638920(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142638920

// @f4 0x142638960
namespace f4m_142638960 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142638960(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142638960

// @f4 0x1426389a0
namespace f4m_1426389a0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426389a0 {
    uint64_t raw[0x200 / 8];
};

struct Vec_1426389a0 {
    Elem_1426389a0* first;
    Elem_1426389a0* last;
    Elem_1426389a0* end;

    void FUN_1426389a0();
};

void FUN_142638a70(Elem_1426389a0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426389a0::FUN_1426389a0() {
    Elem_1426389a0* p = first;
    if (p) {
        for (Elem_1426389a0* q = last; p != q; ++p) {
            if (p) {
                FUN_142638a70(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426389a0

// @f4 0x142638a10
namespace f4m_142638a10 {
extern "C" {
    extern void* DAT_1430561a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142638a10 {
    ~Member_142638a10() {
        FUN_14260c2a0(this);
    }
};

struct Base_142638a10 {
    void* vftable;
    ~Base_142638a10() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142638a10 : public Base_142638a10 {
    char unk08[0x215d0];
    Member_142638a10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142638a10();
};

// src: PDB 1.10.155
HttpRequest_142638a10::~HttpRequest_142638a10() {
    vftable = &DAT_1430561a8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142638a10

// @f4 0x142638a70
namespace f4m_142638a70 {
struct Block_142638a70 {
    void* data;
    void* end;
    void* capacity;
};

struct Holder_142638a70 {
    Block_142638a70 blockA;           // 0x00
    uint8_t unk18[0x18];
    Block_142638a70 blockB;           // 0x30
    uint8_t unk48[0x20];
    Block_142638a70 blockC;           // 0x68
    uint8_t unk80[0x108];
    Block_142638a70 blockD;           // 0x188
    uint8_t unk1A0[0x30];
    Block_142638a70 blockE;           // 0x1d0
};

extern void (*DAT_1465a34c0)(void*);

static inline void Release_142638a70(Block_142638a70* block)
{
    if (block->data != 0) {
        DAT_1465a34c0(block->data);
        block->data = 0;
        block->end = 0;
        block->capacity = 0;
    }
}

void FUN_142638a70(void* object)
{
    Holder_142638a70* holder = (Holder_142638a70*)object;
    Release_142638a70(&holder->blockE);
    Release_142638a70(&holder->blockD);
    Release_142638a70(&holder->blockC);
    Release_142638a70(&holder->blockB);
    Release_142638a70(&holder->blockA);
}
}   // namespace f4m_142638a70

// @f4 0x142638b30
namespace f4m_142638b30 {
struct BnetBuffer_142638b30;
void FUN_1425bf9a0(BnetBuffer_142638b30* self);
struct BnetBuffer_142638b30 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_142638b30& Reset();
};
BnetBuffer_142638b30& BnetBuffer_142638b30::Reset() { Clear(); FUN_1425bf9a0(this); return *this; }
}   // namespace f4m_142638b30

// @f4 0x142638b60
namespace f4m_142638b60 {
// Appends text to the object's fixed string after clearing its cached state.
void FUN_1425bf9a0(void* fixedString, const char* text);

struct AppendState {
    void* volatile value;
    void* volatile cachedValue;
    void* reserved10;
    void* tracker;
    bool volatile dirty;
};

AppendState* FUN_142638b60(AppendState* self, const char* text) {
    self->tracker = 0;
    self->dirty = false;
    self->cachedValue = self->value;
    FUN_1425bf9a0(self, text);
    return self;
}
}   // namespace f4m_142638b60

// @f4 0x142638b90
namespace f4m_142638b90 {
struct CallbackOwnedPointer142638b90 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142638b90* MoveCallbackOwnedPointer_142638b90(CallbackOwnedPointer142638b90* destination, CallbackOwnedPointer142638b90* source)
{
    const CallbackOwnedPointer142638b90::Release sourceRelease = source->release;
    const CallbackOwnedPointer142638b90::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142638b90::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142638b90

// @f4 0x142638c20
namespace f4m_142638c20 {
void FUN_142638850(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142638c20(void* apArg1, int apArg2)
{
    FUN_142638850(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142638c20

// @f4 0x142638c50
namespace f4m_142638c50 {
extern "C" {
    extern void* DAT_1430561a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142638c50 {
    ~Member_142638c50() {
        FUN_14260c2a0(this);
    }
};

struct Base_142638c50 {
    void* vftable;
    ~Base_142638c50() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142638c50 : public Base_142638c50 {
    char unk08[0x215d0];
    Member_142638c50 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142638c50() {
        vftable = &DAT_1430561a8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142638c50(HttpRequest_142638c50* p, unsigned int flags) {
    p->~HttpRequest_142638c50();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142638c50

// @f4 0x142638cd0
namespace f4m_142638cd0 {
extern "C" {
    extern void* DAT_1430561a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142638cd0 {
    ~Member_142638cd0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142638cd0 {
    void* vftable;
    ~Base_142638cd0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142638cd0 : public Base_142638cd0 {
    char unk08[0x215d0];
    Member_142638cd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142638cd0() {
        vftable = &DAT_1430561a8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142638cd0(HttpRequest_142638cd0* p, unsigned int flags) {
    p->~HttpRequest_142638cd0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142638cd0

// @f4 0x142638d50
namespace f4m_142638d50 {
void FUN_142638a70(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142638d50(void* apArg1, int apArg2)
{
    FUN_142638a70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142638d50
