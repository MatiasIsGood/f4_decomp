// src/f4staging/f4blk_1426c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <stdint.h>
#include <new>

// @f4 0x1426c13b0
namespace f4m_1426c13b0 {
extern "C" void FUN_1426bf970(void* p, void* arg, void* stackArg);

// src: reasoned from the byte pattern; mgr->m_node is an intrusive list head.
struct ListNode {
    void* m_prev;
    void* m_next;
};

struct OtherNode {
    char pad[0x10];
    void* m_a;
    void* m_b;
};

struct Mgr {
    char pad0[0x18];
    OtherNode* m_node;
    char pad1[8];
    void* m_flags;
    char pad2[0x288 - 0x30];
    int m_state;
};

struct Self {
    char pad0[0x148];
    Mgr* m_mgr;
    char pad1[0x174 - 0x150];
    float m_f174;
    float m_f178;
};

__forceinline void swapPtr(void** a, void** b) { void* t = *a; *a = *b; *b = t; }

// src: unknown symbol, FUN_1426c13b0 (flagged Q9)
void FUN_1426c13b0(Self* self, void*, ListNode* list, void* arg, void* stackArg) {
    Mgr* mgr = self->m_mgr;
    int* state = &mgr->m_state;
    if (!arg) {
        self->m_mgr->m_flags = (void*)0x4000000000001ULL;
        OtherNode* node = self->m_mgr->m_node;
        void** pa = &node->m_b;
        void** pb = &list->m_next;
        void** pc = &node->m_a;
        void** pd = &list->m_prev;
        void* tmp = *pa;
        *pa = *pb;
        void* t3 = *pd;
        *pb = tmp;
        void* t4 = *pc;
        *pc = t3;
        void* t5 = *pb;
        *pd = t4;
        if (t5) ((void (*)())t5)();
        list->m_prev = 0;
    } else {
        FUN_1426bf970(state, arg, stackArg);
        *state = 1;
        self->m_mgr->m_flags = arg;
    }
    self->m_f174 = self->m_f178 + self->m_f174;
}
}   // namespace f4m_1426c13b0

// @f4 0x1426c1480
namespace f4m_1426c1480 {
// FUN_1426c1480: 151 bytes.
// Read it with `python3 f4check.py --disasm 0x1426c1480` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`



class DynFixedString_1425ab850;
void FUN_1425ab850(DynFixedString_1425ab850* apThis, const char* apText, size_t auiLength);   // Append

// src: reasoned name, after its Append (FUN_1425ab850): text kept in a 40-byte buffer that moves to a heap vector
// once it outgrows it
class DynFixedString_1425ab850
{
public:
    DynFixedString_1425ab850& operator=(const DynFixedString_1425ab850& arRhs)
    {
        uiLength = 0;
        cBuffer[0] = 0;
        kHeap.clear();
        size_t uiRhsLength = arRhs.uiLength;
        FUN_1425ab850(this, arRhs.GetString(), uiRhsLength);
        return *this;
    }

    const char* GetString() const { return kHeap.capacity() != 0 ? &kHeap[0] : cBuffer; }

    std::vector<char> kHeap;  // +00
    size_t uiLength;          // +18
    char cBuffer[40];         // +20
};

// Reasoned names: the result record a bnet request fills in, held through a unique pointer.
struct RequestResult_1426c1480
{
    char cHeader[0x15e0];
    DynFixedString_1425ab850 kBody;   // +15E0
};

struct ResultHolder_1426c1480
{
    RequestResult_1426c1480* pResult;
};

class RequestState_1426c1480
{
public:
    virtual ~RequestState_1426c1480();
    virtual void Unk01();
    virtual void Unk02();
    virtual void* GetError();         // slot 3

    char cUnk08[0x18 - 0x08];
    ResultHolder_1426c1480** ppHolder; // +18
    char cUnk20[0x28 - 0x20];
    void* pError;                      // +28
};

class RequestTask_1426c1480
{
public:
    // reasoned name: stores the response body, or the error if none is recorded yet, then advances the timer
    void FUN_1426c1480(void* apUnused, const DynFixedString_1425ab850& arBody, void* apError);

    char cUnk000[0x148];
    RequestState_1426c1480* pState;   // +148
    char cUnk150[0x174 - 0x150];
    float fElapsed;                   // +174
    float fStep;                      // +178
};

// reasoned purpose: response handler of a bnet request task
void RequestTask_1426c1480::FUN_1426c1480(void* apUnused, const DynFixedString_1425ab850& arBody, void* apError)
{
    if (!apError)
    {
        (*pState->ppHolder)->pResult->kBody = arBody;
    }
    else if (!pState->GetError())
    {
        pState->pError = apError;
    }
    fElapsed += fStep;
}
}   // namespace f4m_1426c1480

// @f4 0x1426c1520
namespace f4m_1426c1520 {
extern "C" void* FUN_14264bc40(void* self);

struct Vtbl_1426c1520 {
    virtual bool Query(int type);
};

struct Cls_1426c1520 {
    Vtbl_1426c1520* vtbl;
};

extern "C" float FUN_1426c1520(void* arg, Vtbl_1426c1520* vtbl)
{
    int count = 1;
    for (int i = 0; i < 5; ++i) {
        int type;
        switch (i) {
        case 0: type = 1; break;
        case 1: type = 2; break;
        case 2: type = 8; break;
        case 3: type = 5; break;
        case 4: type = 0xa; break;
        default: type = 0x14; break;
        }
        if (vtbl->Query(type)) {
            ++count;
        }
    }
    if (vtbl->Query(1)) {
        uint8_t* p = static_cast<uint8_t*>(FUN_14264bc40(arg));
        if (p[0x588] == 0) {
            --count;
        }
    }
    if (vtbl->Query(8)) {
        ++count;
    }
    return 1.0f / static_cast<float>(count);
}
}   // namespace f4m_1426c1520

// @f4 0x1426c1610
namespace f4m_1426c1610 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xea8];
    unsigned char mea8;
};

struct Object2
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
};

struct Object3
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    unsigned char m20;
};

void FUN_1425926e0(Object2*, Object3*);
void FUN_1426bf740(Object2*, void*, void*);

void* FUN_1426c1610(Object* apArg1, Object3* apArg2)
{
    Object2* sub = (Object2*)&apArg1->mea8;
    sub->m18 = 0;
    (&sub->m20)[0] = 0;
    sub->m8 = sub->m0;
    void* __restrict rax = apArg2->m10;
    void* rbx = apArg2->m0;
    if (rax != rbx)
    {
        FUN_1425926e0(sub, apArg2);
        sub->m18 = apArg2->m18;
    }
    else
    {
        FUN_1426bf740(sub, &apArg2->m20, apArg2->m18);
    }
    apArg2->m18 = 0;
    (&apArg2->m20)[0] = 0;
    apArg2->m8 = apArg2->m0;
    return apArg2->m0;
}
}   // namespace f4m_1426c1610

// @f4 0x1426c1760
namespace f4m_1426c1760 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426c1760(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c1760

// @f4 0x1426c17a0
namespace f4m_1426c17a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426c17a0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c17a0

// @f4 0x1426c17e0
namespace f4m_1426c17e0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426c17e0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c17e0

// @f4 0x1426c1820
namespace f4m_1426c1820 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426c1820(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c1820

// @f4 0x1426c1860
namespace f4m_1426c1860 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426c1860(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c1860

// @f4 0x1426c18a0
namespace f4m_1426c18a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426c18a0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c18a0

// @f4 0x1426c18e0
namespace f4m_1426c18e0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426c18e0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c18e0

// @f4 0x1426c1920
namespace f4m_1426c1920 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426c1920(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426c1920

// @f4 0x1426c19a0
namespace f4m_1426c19a0 {
struct MovePair_1426c19a0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_1426c19a0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_1426c19a0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_1426c19a0 pair;

    void FUN_1426c19a0(MovePair_1426c19a0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_1426c19a0::FUN_1426c19a0(MovePair_1426c19a0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_1426c19a0

// @f4 0x1426c19f0
namespace f4m_1426c19f0 {
// src: PDB 1.10.155
namespace bnet {
class BaseCallback {};
class BeamUserData;
class HttpResponseInfo;
template <class Data, class Info>
class Callback : public BaseCallback {};

template <class T>
class UniquePtr {
public:
    T* ptr;
    void (*deleter)(T*);

    UniquePtr(T* value, void (*destroy)(T*)) : ptr(value), deleter(destroy) {}

    UniquePtr(UniquePtr&& other) : ptr(other.ptr), deleter(other.deleter) {
        other.ptr = nullptr;
    }

    ~UniquePtr();

protected:
    template <class Base, class Derived>
    static UniquePtr<Base> StaticCast(UniquePtr<Derived>&& src, void (*destroy)(Base*));
};

typedef Callback<UniquePtr<BeamUserData>, HttpResponseInfo> BeamCallback;
template <>
UniquePtr<BeamCallback>::~UniquePtr() {
    if (ptr)
        deleter(ptr);
}

// src: PDB 1.10.155
template <>
template <>
UniquePtr<BaseCallback> UniquePtr<BeamCallback>::StaticCast<BaseCallback, BeamCallback>(
    UniquePtr<BeamCallback>&& src, void (*destroy)(BaseCallback*)) {
    UniquePtr<BeamCallback> owner(static_cast<UniquePtr<BeamCallback>&&>(src));
    BaseCallback* callback = owner.ptr;
    owner.ptr = nullptr;
    return UniquePtr<BaseCallback>(callback, destroy);
}
}
}   // namespace f4m_1426c19f0

// @f4 0x1426c1a20
namespace f4m_1426c1a20 {
extern const char DAT_1425fbb30[];
void FUN_1426c19f0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1426c1a20(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1426c19f0(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_1426c1a20

// @f4 0x1426c1a50
namespace f4m_1426c1a50 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_1426c1a50;
void FUN_14260e0f0(SmallVec_1426c1a50* self, size_t cap);
void FUN_142610640(SmallVec_1426c1a50* self, const char* const* val);

struct SmallVec_1426c1a50 {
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

struct CbSlot_1426c1a50 {
    uint8_t unk00[0x18];
    ~CbSlot_1426c1a50();
};

struct CbBase_1426c1a50 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426c1a50 Clone() const;
};

struct Member215d8_1426c1a50;
void FUN_142674c80(Member215d8_1426c1a50* self);
struct Member215d8_1426c1a50 {
    uint8_t unk00[0x1070];
    Member215d8_1426c1a50() { FUN_142674c80(this); }
    ~Member215d8_1426c1a50();
};

struct HttpRequestBase_1426c1a50;
void FUN_14267e320(HttpRequestBase_1426c1a50* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426c1a50 {
    virtual ~HttpRequestBase_1426c1a50();
    uint8_t unk08[0x1158];
    SmallVec_1426c1a50 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426c1a50(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426c1fd0 { void AddUserAgentHeader(const void* globalInfo); };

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
class BeamUserData;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426c1a50 {
public:
    Member215d8_1426c1a50 m_215d8;
    CbSlot_1426c1a50 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426c1a50& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::BeamUserData>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426c1a50& cb, bool a7)
    : HttpRequestBase_1426c1a50(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426c1fd0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_1426c1a50

// @f4 0x1426c1df0
namespace f4m_1426c1df0 {
extern "C" {
    extern void* DAT_143070388;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c1df0 {
    ~Member_1426c1df0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c1df0 {
    void* vftable;
    ~Base_1426c1df0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c1df0 : public Base_1426c1df0 {
    char unk08[0x215d0];
    Member_1426c1df0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c1df0();
};

// src: PDB 1.10.155
HttpRequest_1426c1df0::~HttpRequest_1426c1df0() {
    vftable = &DAT_143070388;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c1df0

// @f4 0x1426c1e50
namespace f4m_1426c1e50 {
extern "C" {
    extern void* DAT_143070388;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426c1e50 {
    ~Member_1426c1e50() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c1e50 {
    void* vftable;
    ~Base_1426c1e50() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c1e50 : public Base_1426c1e50 {
    char unk08[0x215d0];
    Member_1426c1e50 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c1e50();
};

// src: PDB 1.10.155
HttpRequest_1426c1e50::~HttpRequest_1426c1e50() {
    vftable = &DAT_143070388;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426c1e50

// @f4 0x1426c1ed0
namespace f4m_1426c1ed0 {
extern "C" {
    extern void* DAT_143070388;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c1ed0 {
    ~Member_1426c1ed0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c1ed0 {
    void* vftable;
    ~Base_1426c1ed0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c1ed0 : public Base_1426c1ed0 {
    char unk08[0x215d0];
    Member_1426c1ed0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c1ed0() {
        vftable = &DAT_143070388;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c1ed0(HttpRequest_1426c1ed0* p, unsigned int flags) {
    p->~HttpRequest_1426c1ed0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c1ed0

// @f4 0x1426c1f50
namespace f4m_1426c1f50 {
extern "C" {
    extern void* DAT_143070388;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426c1f50 {
    ~Member_1426c1f50() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426c1f50 {
    void* vftable;
    ~Base_1426c1f50() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426c1f50 : public Base_1426c1f50 {
    char unk08[0x215d0];
    Member_1426c1f50 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426c1f50() {
        vftable = &DAT_143070388;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426c1f50(HttpRequest_1426c1f50* p, unsigned int flags) {
    p->~HttpRequest_1426c1f50();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426c1f50
