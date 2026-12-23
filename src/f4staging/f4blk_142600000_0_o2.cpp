// src/f4staging/f4blk_142600000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <type_traits>

// @f4 0x142600090
namespace f4m_142600090 {
struct Obj {
    char m_pad_0x0[0xa40];
    void* m_value;
};

void* FUN_142600090(Obj* self) { return self->m_value; }
}   // namespace f4m_142600090

// @f4 0x1426000a0
namespace f4m_1426000a0 {
// Answers the block's secondary link.
void* FUN_1426000a0(void** block)
{
    return block[1];
}
}   // namespace f4m_1426000a0

// @f4 0x1426000b0
namespace f4m_1426000b0 {
extern "C" float DAT_142c5bf74;
extern "C" float DAT_142c48d60;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" float FUN_1426000b0(TargetStruct* self)
{
    float val = self->unk40;
    float threshold = DAT_142c5bf74;

    if (val > threshold)
    {
        return DAT_142c48d60;
    }

    return val;
}
}   // namespace f4m_1426000b0

// @f4 0x1426000d0
namespace f4m_1426000d0 {
void* FUN_1426000d0(void* value)
{
    return value;
}
}   // namespace f4m_1426000d0

// @f4 0x1426000e0
namespace f4m_1426000e0 {
// Returns its argument unchanged.
void* FUN_1426000e0(void* object)
{
    return object;
}
}   // namespace f4m_1426000e0

// @f4 0x1426000f0
namespace f4m_1426000f0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1426000f0(Obj* self) { return (Obj*)((char*)self + 0xa48); }
}   // namespace f4m_1426000f0

// @f4 0x142600100
namespace f4m_142600100 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int FUN_142600100(UnkObject* self) {
    return self->unk04;
}
}   // namespace f4m_142600100

// @f4 0x142600210
namespace f4m_142600210 {
// FUN_142600210: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142600210 {
    Result_142600210();
    Result_142600210(const Result_142600210& a_other);

    uint64_t unk00;  // 00
};

class Object_142600210 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142600210 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142600210 FUN_142600210(void* a_arg1, void* a_arg2);
};

Result_142600210 Object_142600210::FUN_142600210(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142600210

// @f4 0x142600230
namespace f4m_142600230 {
class CallbackWrapper_142600230;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_142600230Ptr
{
public:
    ~CallbackWrapper_142600230Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_142600230* m_ptr;
    void (*m_deleter)(CallbackWrapper_142600230*);
};

CallbackWrapper_142600230Ptr FUN_1425fd340(CallbackWrapper_142600230& source);
FUN_142590ef0 FUN_1425fdd40(CallbackWrapper_142600230Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x142600230.
class CallbackWrapper_142600230
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x142600230
FUN_142590ef0 CallbackWrapper_142600230::MakePtr()
{
    return FUN_1425fdd40(FUN_1425fd340(*this));
}
}   // namespace f4m_142600230

// @f4 0x142600290
namespace f4m_142600290 {
class CallbackWrapper_142600290;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_142600290Ptr
{
public:
    ~CallbackWrapper_142600290Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_142600290* m_ptr;
    void (*m_deleter)(CallbackWrapper_142600290*);
};

CallbackWrapper_142600290Ptr FUN_1425fd4d0(CallbackWrapper_142600290& source);
FUN_142590ef0 FUN_1425fdda0(CallbackWrapper_142600290Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x142600290.
class CallbackWrapper_142600290
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x142600290
FUN_142590ef0 CallbackWrapper_142600290::MakePtr()
{
    return FUN_1425fdda0(FUN_1425fd4d0(*this));
}
}   // namespace f4m_142600290

// @f4 0x1426002f0
namespace f4m_1426002f0 {
class CallbackWrapper_1426002f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_1426002f0Ptr
{
public:
    ~CallbackWrapper_1426002f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_1426002f0* m_ptr;
    void (*m_deleter)(CallbackWrapper_1426002f0*);
};

CallbackWrapper_1426002f0Ptr FUN_1425fd610(CallbackWrapper_1426002f0& source);
FUN_1425fee70 FUN_1425fde00(CallbackWrapper_1426002f0Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x1426002f0.
class CallbackWrapper_1426002f0
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x1426002f0
FUN_1425fee70 CallbackWrapper_1426002f0::MakePtr()
{
    return FUN_1425fde00(FUN_1425fd610(*this));
}
}   // namespace f4m_1426002f0

// @f4 0x142600350
namespace f4m_142600350 {
extern "C" {
    void FUN_1425fd700(void* self);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
    uint64_t unk_field_18;
};

void* FUN_142600350(TargetObject* self) {
    if (self->flag_10 == 0) {
        FUN_1425fd700(self);
        return (void*)((uint8_t*)self + 0x18);
    }
    return (void*)((uint8_t*)self + 0x18);
}
}   // namespace f4m_142600350

// @f4 0x1426005f0
namespace f4m_1426005f0 {
// The copied block: {meta-ish f00, f08 zeroed, f10 byte zeroed} (0x18 bytes).
struct Sub1426005f0 {
    uint64_t f00;
    uint64_t f08;
    uint8_t f10;
};

// Source side: two blocks with a qword meta just before each.
struct Src1426005f0 {
    uint32_t f00;           // +0x00
    uint32_t f04;           // +0x04
    char pad1[8];           // Q4 debt
    uint64_t f10;           // +0x10 meta1
    Sub1426005f0 f18;       // +0x18 block1
    char pad2[0x1F0];       // Q4 debt (0x30..0x21F)
    uint64_t f220;          // +0x220 meta2
    Sub1426005f0 f228;      // +0x228 block2
};

// Destination stand-in (Q5 flagged).
class Cls1426005f0 {
public:
    char pad1[0x20];        // Q4 debt
    uint32_t f20;           // +0x20
    uint32_t f24;           // +0x24
    Sub1426005f0 f28;       // +0x28
    char pad2[0x1F8];       // Q4 debt (0x40..0x237)
    Sub1426005f0 f238;      // +0x238

    void FUN_1426005f0(Src1426005f0* p2);
};

extern void FUN_1425fc510(Sub1426005f0*, Sub1426005f0*, uint64_t);

void Cls1426005f0::FUN_1426005f0(Src1426005f0* p2)
{
    f20 = p2->f00;
    uint32_t v24 = p2->f04;
    Sub1426005f0* d = &f28;
    *((int*)d - 1) = v24;
    d->f08 = 0;
    d->f10 = 0;
    FUN_1425fc510(d, &p2->f18, p2->f10);
    Sub1426005f0* d2 = &f238;
    Sub1426005f0* s2 = &p2->f228;
    d2->f08 = 0;
    d2->f10 = 0;
    FUN_1425fc510(d2, s2, p2->f220);
}
}   // namespace f4m_1426005f0

// @f4 0x1426006a0
namespace f4m_1426006a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426006a0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426006a0

// @f4 0x1426006e0
namespace f4m_1426006e0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426006e0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426006e0

// @f4 0x142600720
namespace f4m_142600720 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142600720(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142600720

// @f4 0x142600760
namespace f4m_142600760 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142600760(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142600760

// @f4 0x1426007c0
namespace f4m_1426007c0 {
extern "C" {
    extern void* const DAT_1465a34b8;
}

namespace FUN_14264c850 {
struct Obj {
    Obj(void*, void*, int, void*);
};
}

// src: reasoned -- placement-new factory, same allocator/placement-new pattern
// as the siblings in f4blk_1425e0000_o2.cpp (0x1425e15e0, 0x1425e1dd0).
// The third argument is dereferenced as a 32-bit value for the constructor.
FUN_14264c850::Obj* FUN_1426007c0(void* a, void* b, int const* c, void* d)
{
    return new (((void* (*)(size_t))DAT_1465a34b8)(0x22668)) FUN_14264c850::Obj(a, b, *c, d);
}
}   // namespace f4m_1426007c0

// @f4 0x142600840
namespace f4m_142600840 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_14264e5f0 { public: _FUN_14264e5f0(void*,void*,unsigned int,bool,void*,void*); };
_FUN_14264e5f0* FUN_142600840(void* first,void* second,const unsigned int& third,const bool& fourth,void* fifth,void* sixth) {
 return new(DAT_1465a34b8(0x178)) _FUN_14264e5f0(first,second,third,fourth,fifth,sixth);
}
}   // namespace f4m_142600840

// @f4 0x1426008e0
namespace f4m_1426008e0 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_14264ea90 { public: _FUN_14264ea90(void*,void*,unsigned int,unsigned int,bool,void*,void*); };
_FUN_14264ea90* FUN_1426008e0(void* first,void* second,const unsigned int& third,const unsigned int& fourth,const bool& fifth,void* sixth,void* seventh) {
 return new(DAT_1465a34b8(0x178)) _FUN_14264ea90(first,second,third,fourth,fifth,sixth,seventh);
}
}   // namespace f4m_1426008e0

// @f4 0x142600990
namespace f4m_142600990 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_14264e830 { public: _FUN_14264e830(void*,void*,unsigned int,void*,unsigned int,bool,void*,void*); };
_FUN_14264e830* FUN_142600990(void* first,void* second,const unsigned int& third,void* fourth,const unsigned int& fifth,const bool& sixth,void* seventh,void* eighth) {
 return new(DAT_1465a34b8(0x178)) _FUN_14264e830(first,second,third,fourth,fifth,sixth,seventh,eighth);
}
}   // namespace f4m_142600990

// @f4 0x142600a40
namespace f4m_142600a40 {
extern void* (*DAT_1465a34b8)(size_t);

class Object_FUN_14264df10
{
public:
    Object_FUN_14264df10(void* a, uint32_t b, uint8_t c, void* d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x178];
};

Object_FUN_14264df10* FUN_142600a40(void* a, uint32_t* b, uint8_t* c, void* d, void* e)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_14264df10))) Object_FUN_14264df10(a, *b, *c, d, e);
}
}   // namespace f4m_142600a40

// @f4 0x142600ad0
namespace f4m_142600ad0 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

// FUN_142600ad0: allocate a 0x178-byte object and construct it in place.
// src: reasoned
namespace FUN_14264e3b0 {
struct Obj {
    Obj(void* a, unsigned int b, unsigned int c, unsigned char d, void* e, void* f);
};
}

void* FUN_142600ad0(void* a, unsigned int* b, unsigned int* c, unsigned char* d, void* e, void* f)
{
    FUN_14264e3b0::Obj* o = new (DAT_1465a34b8(0x178))
        FUN_14264e3b0::Obj(a, *b, *c, *d, e, f);
    return o;
}
}   // namespace f4m_142600ad0

// @f4 0x142600b70
namespace f4m_142600b70 {
// Allocate a 0x178-byte object through the game's global allocator and
// construct it in place.  src: reasoned from the disassembly (EH home-slot
// prologue + placement-new allocation saves).

extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_14264e160 {
struct Obj {
    Obj(void* a, unsigned int b, void* c, unsigned int d,
        unsigned char e, void* f, void* g);
};
}

// FUN_142600b70: 162 bytes.
void* FUN_142600b70(void* p1, unsigned int* p2, void* p3,
                    unsigned int* p4, unsigned char* p5,
                    void* p6, void* p7)
{
    return new (DAT_1465a34b8(0x178)) FUN_14264e160::Obj(
        p1, *p2, p3, *p4, *p5, p6, p7);
}
}   // namespace f4m_142600b70

// @f4 0x142600c60
namespace f4m_142600c60 {
extern void* (*DAT_1465a34b8)(size_t);

void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t data[2];

    ~AsyncOperationProxy();
};
}

struct EmptyTag {
};

namespace FUN_14264c850 {
struct RequestObject {
    uint8_t storage[0x22668];

    void* operator new(size_t, void* memory) {
        return memory;
    }

    RequestObject(const void* requestData, const EmptyTag* tag, uint32_t flags, const void* callback);
};
}

namespace FUN_1425e0700 {
struct ScopedRequest {
    void* ptr;
    void (*deleter)(void*);

    ScopedRequest(FUN_14264c850::RequestObject* obj);

    ~ScopedRequest() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}


struct FlowManager {
    bnet::AsyncOperationProxy FUN_1425f5910(const FUN_1425e0700::ScopedRequest& request);
};

extern FlowManager* DAT_1466a3978;

bnet::AsyncOperationProxy FUN_142600c60(const void* requestData, uint32_t flags, const void* callback) {
    EmptyTag tag;
    return DAT_1466a3978->FUN_1425f5910(
        FUN_1425e0700::ScopedRequest(
            new (DAT_1465a34b8(sizeof(FUN_14264c850::RequestObject)))
                FUN_14264c850::RequestObject(requestData, &tag, flags, callback)));
}
}   // namespace f4m_142600c60

// @f4 0x142600ef0
namespace f4m_142600ef0 {
// The process-wide request allocator and the manager both requests are queued on.
extern void* (*DAT_1465a34b8)(size_t);
extern struct RequestManager* DAT_1466a3978;

// Registered Handle constructor parameter.
struct Source
{
    void* state;
};

// Registered constructor symbol.
class Handle
{
public:
    explicit Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

struct RequestOptions { RequestOptions() {} };
struct RequestContext {};

struct RequestContextRef
{
    RequestContext* context;
};

// The request object this entry point allocates before it is queued.
class Request_FUN_14264e3b0
{
public:
    Request_FUN_14264e3b0(const RequestOptions& options, unsigned int id, unsigned int flags, bool flag,
                          const RequestContextRef& context, void* callback);
    std::aligned_storage<0x120, 8>::type requestState;
    Source source;
    std::aligned_storage<0x50, 8>::type responseState;
};



struct PendingRequest
{
    explicit PendingRequest(Request_FUN_14264e3b0* request);
    PendingRequest(PendingRequest&& other);
    ~PendingRequest() {}

    Request_FUN_14264e3b0* request;
    void (*destroy)(Request_FUN_14264e3b0* request);

private:
    PendingRequest(const PendingRequest& other);
};

PendingRequest FUN_1425aed20(Request_FUN_14264e3b0* request);

class RequestQueue
{
public:
    virtual void Push(PendingRequest&& request);
};

struct RequestManager
{
    std::aligned_storage<0x10, 8>::type state;
    RequestQueue queue;
    std::aligned_storage<0x398, 8>::type serviceState;
    RequestContext context;
};

// src: PC_PDB_2019 0x142600ef0
Handle FUN_142600ef0(unsigned int uiId, unsigned int uiFlags, bool bFlag, void* pCallback)
{
    RequestContextRef context = { &DAT_1466a3978->context };
    Request_FUN_14264e3b0* request = new (DAT_1465a34b8(sizeof(Request_FUN_14264e3b0)))
        Request_FUN_14264e3b0(RequestOptions(), uiId, uiFlags, bFlag, context, pCallback);
    // Q14: Capture the manager before constructing the queue argument.
    RequestManager* manager = DAT_1466a3978;
    RequestQueue& queue = manager->queue;
    const auto submit = [&queue](PendingRequest&& pending)
    {
        queue.Push(static_cast<PendingRequest&&>(pending));
    };
    submit(FUN_1425aed20(request));
    return Handle(request != nullptr ? &request->source : nullptr);
}
}   // namespace f4m_142600ef0

// @f4 0x142600fe0
namespace f4m_142600fe0 {
// src: reasoned names from the request allocation and submission.
extern void* (*DAT_1465a34b8)(size_t);

// src: registered Handle constructor parameter.
struct Source
{
    void* state;
};

// src: registered constructor symbol.
class Handle
{
public:
    explicit Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

struct RequestOptions { RequestOptions() {} };
struct RequestContext {};

struct RequestContextRef
{
    RequestContext* context;
};

class Request_FUN_14264e5f0
{
public:
    Request_FUN_14264e5f0(const char* name, const RequestOptions& options, unsigned int id, bool flag,
                 const RequestContextRef& context, void* callback);

    std::aligned_storage<0x120, 8>::type requestState;
    Source source;
    std::aligned_storage<0x50, 8>::type responseState;
};

struct PendingRequest
{
    explicit PendingRequest(Request_FUN_14264e5f0* request);
    PendingRequest(PendingRequest&& other);
    ~PendingRequest() {}
    Request_FUN_14264e5f0* request;
    void (*destroy)(Request_FUN_14264e5f0* request);

private:
    PendingRequest(const PendingRequest& other);
};

PendingRequest FUN_1425aed20(Request_FUN_14264e5f0* request);

class RequestQueue
{
public:
    virtual void Push(PendingRequest&& request);
};

struct RequestManager
{
    std::aligned_storage<0x10, 8>::type state;
    RequestQueue queue;
    std::aligned_storage<0x398, 8>::type serviceState;
    RequestContext context;
};

extern RequestManager* DAT_1466a3978;

// src: reasoned request creation and submission.
Handle FUN_142600fe0(const char* name, unsigned int id, bool flag, void* callback)
{
    RequestContextRef context = { &DAT_1466a3978->context };
    Request_FUN_14264e5f0* request = new (DAT_1465a34b8(sizeof(Request_FUN_14264e5f0))) Request_FUN_14264e5f0(name, RequestOptions(), id, flag, context, callback);
    // Q14: Capture the manager before constructing the queue argument.
    RequestManager* manager = DAT_1466a3978;
    RequestQueue& queue = manager->queue;
    const auto submit = [&queue](PendingRequest&& pending) {
        queue.Push(static_cast<PendingRequest&&>(pending));
    };
    submit(FUN_1425aed20(request));
    return Handle(request ? &request->source : nullptr);
}
}   // namespace f4m_142600fe0
