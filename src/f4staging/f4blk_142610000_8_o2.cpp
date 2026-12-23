// src/f4staging/f4blk_142610000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdarg.h>
#include <cstdarg>
#include <memory>
#include <stdint.h>

// @f4 0x142618040
namespace f4m_142618040 {
extern void *(*DAT_1465a34b8)(size_t);

// Every type below is a private stand-in whose layout is read off the listing (offsets and vtable slots the function
// touches), in the shape of the matched bnet flows (submitted 0x142615090) and the parked sibling tried/0x1426177a0.
namespace bnet_std {
struct void_t {};
}
namespace bnet {
// 64-bit: the listing stores the error register whole (mov qword) into two u64 fields
enum BNetError : unsigned long long { BNetErrorNone };

struct FixedString512 {
    size_t capacity, length;
    char text[512];
    void assign(const FixedString512 &source);
};
class HttpResponseInfo {
public:
    int status;
    int serverCode;
    FixedString512 headers;
    FixedString512 message;
    HttpResponseInfo &operator=(const HttpResponseInfo &other) {
        status = other.status;
        serverCode = other.serverCode;
        headers.assign(other.headers);
        message.assign(other.message);
        return *this;
    }
};

// an owning pointer with its deleter, as the bnet jobs and callbacks are passed around
template <class T> struct Owned {
    T *p;
    void (*destroy)(void *);
    void Reset() {
        if (destroy)
            destroy(p);
        p = 0;
    }
    Owned &operator=(Owned &&other) {
        void (*d)(void *) = destroy;
        destroy = other.destroy;
        other.destroy = d;
        T *q = p;
        p = other.p;
        other.p = q;
        other.Reset();
        return *this;
    }
    ~Owned() { Reset(); }
};

struct Job;
struct UploadCallback {
    virtual ~UploadCallback();
    long long id;
    bool started;
    Owned<Job> job;
    BNetError error;
    HttpResponseInfo info;
    void Start(Owned<Job> &&pending) {
        started = true;
        job = static_cast<Owned<Job> &&>(pending);
    }
};
struct CallbackFactory {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual Owned<UploadCallback> Create();
};
struct Runnable {
    virtual ~Runnable();
    virtual void Run();
};
struct Dispatcher {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void Post(const Owned<Runnable> &task);
};
struct Lock {
    char lockState[0x10];
};
struct LockedOwner {
    void *vtable;
    long refs;
    char pad0c[4];
    Lock lock;  // +0x10
};
struct Link {
    void *back;
};
// the cancel request the flow hands to its job wrapper
struct CancelRequest {
    void *first;
    int kind;
    void *second;
    unsigned long long chunkSize;
    LockedOwner *owner;
    CancelRequest(unsigned long long size, LockedOwner *o) : first(0), kind(2), second(0), chunkSize(size), owner(o) {
        _InterlockedExchangeAdd(&o->refs, 1);
    }
};

} // namespace bnet

extern void FUN_1425ddfd0(bnet::Lock *);
extern void FUN_1425ddfe0(bnet::Lock *);
extern bnet::Owned<bnet::Job> FUN_1426155d0(bnet::CancelRequest *);
extern bnet::Owned<bnet::Runnable> FUN_142616070(const bnet::Owned<bnet::UploadCallback> &);
extern void FUN_1425fc510(bnet::FixedString512 *, const char *, size_t);

namespace bnet {

struct Guard {
    LockedOwner *held;
    Guard(LockedOwner *o) : held(o) {
        if (held)
            FUN_1425ddfd0(&held->lock);
    }
    ~Guard() {
        if (held)
            FUN_1425ddfe0(&held->lock);
    }
};

class ChunkedUploadFlow {
public:
    char flowState[0x288];
    unsigned long long chunkSize;   // +0x288
    char pad290[0x2d0 - 0x290];
    Dispatcher *dispatcher;         // +0x2d0
    char pad2d8[0x340 - 0x2d8];
    CallbackFactory *factory;       // +0x340
    char pad348[8];
    Link *link;                     // +0x350
    LockedOwner *owner;             // +0x358
    bool cancelled;                 // +0x360
    bool finished;                  // +0x361
    BNetError lastError;            // +0x368
private:
    void Dispatch(const Owned<Runnable> &task) {
        if (dispatcher)
            dispatcher->Post(task);
        else
            task.p->Run();
    }
    void OnCurrentUploadCancelled(unsigned long long, bnet_std::void_t &&, BNetError, const HttpResponseInfo &);
};

inline void FixedString512::assign(const FixedString512 &source) {
    length = 0;
    text[0] = 0;
    FUN_1425fc510(this, source.text, source.length);
}

// src: PC_PDB_2019 0x142618040 (bnet::ChunkedUploadFlow::OnCurrentUploadCancelled)
void ChunkedUploadFlow::OnCurrentUploadCancelled(unsigned long long, bnet_std::void_t &&, BNetError aError,
                                                 const HttpResponseInfo &info) {
    lastError = aError;
    Owned<UploadCallback> callback = factory->Create();
    callback.p->info = info;
    callback.p->error = aError;
    {
        Guard guard(owner);
        if (link) {
            link->back = 0;
            link = 0;
        }
    }
    callback.p->Start(FUN_1426155d0(new (DAT_1465a34b8(sizeof(CancelRequest))) CancelRequest(chunkSize, owner)));
    Dispatch(FUN_142616070(callback));
    finished = true;
}
} // namespace bnet
}   // namespace f4m_142618040

// @f4 0x142618230
namespace f4m_142618230 {
// src: PDB 1.10.155
// bnet::ta::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>::OnError(Job*, ErrorPropagation)
//
// Reads the job's 64-bit state word twice under a full barrier: the first read decides whether the
// error has to be reported at all, the second hands the observed value to the sequence's error handler.
// Reproducing the two hand-written barrier loops (an interlocked OR with an empty mask) is what keeps
// the compare-exchange shape and the handler call's vtable slot.

namespace bnet
{
namespace ta
{

struct NonThreadSafe { };
struct ErrorPropagation { };

class Job
{
public:
    long long pad0;
    volatile __int64 state;     // 0x08
};

class Sequence
{
public:
    virtual void OnJobStarted();
    virtual void OnJobFinished();
    virtual void OnJobCancelled();
    virtual void OnJobSucceeded();
    virtual void OnErrorReported(__int64 state);
};

} // namespace ta
} // namespace bnet

void FUN_142618230(bnet::ta::Sequence* self, bnet::ta::Job* job, bnet::ta::ErrorPropagation propagation)
{
    const __int64 state = _InterlockedOr64(&job->state, 0);
    if (state != 0)
    {
        const __int64 flags = _InterlockedOr64(&job->state, 0);
        self->OnErrorReported(flags);
    }
}
}   // namespace f4m_142618230

// @f4 0x142618280
namespace f4m_142618280 {
// src: PDB 1.10.155 - bnet::ChunkedUploadFlow::OnFileCompleted

extern void* (*DAT_1465a34b8)(size_t size);

struct Watched_142618280 {
    void* unk00;
    long refCount;
    uint32_t reserved;
    uint8_t unk10[8];
};

struct StateNode_142618280 {
    void* unk00;
    void* unk08;
    uint8_t active;
    uint8_t unk11[7];
    void* item;
    void (*pendingRelease)(void*);
};

struct ObjectGuard_142618280 {
    void* object;
    void (*destroy)(void*);
    ~ObjectGuard_142618280() { if (destroy) destroy(object); }
};

struct Pending_142618280 {
    void* item;
    void (*release)(void*);
};

struct Change_142618280 {
    Change_142618280() { }
    void* target;
    uint32_t unk08;
    void* unk10;
    void* unk18;
    Watched_142618280* watched;
};

struct Provider_142618280 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual ObjectGuard_142618280 getObject();
};

struct Handler_142618280 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void handle(void* result);
};

struct ResultObject_142618280 {
    virtual void unk00();
    virtual void unk08();
};

void FUN_142617400(void* context, void* arg4, void* arg5);
void FUN_142618980(void* object, void* arg5);
void FUN_1425ddfd0(void* data);
void FUN_1425ddfe0(void* data);
void* FUN_1426155d0(ObjectGuard_142618280* guard, void* object);
ObjectGuard_142618280 FUN_142616070(void** object);

struct Context_142618280 {
    uint8_t unk000[0x1a0];
    void* unk1a0;
    uint8_t unk1a8[0xd8];
    void* unk280;
    void* unk288;
    uint8_t unk290[0x40];
    Handler_142618280* handler;
    uint8_t unk2d8[0x68];
    Provider_142618280* provider;
    uint8_t unk348[8];
    Change_142618280* change;
    Watched_142618280* watched;
    uint8_t unk360;
    uint8_t flag361;
};


static inline void dispatchResult(Context_142618280* context, const ObjectGuard_142618280& res)
{
    if (context->handler)
        context->handler->handle((void*)&res);
    else
    {
        ResultObject_142618280* resultObject = (ResultObject_142618280*)res.object;
        resultObject->unk08();
    }
}

void FUN_142618280(Context_142618280* context, void* arg2, void* arg3, void* arg4, void* arg5)
{
    if (arg4)
    {
        FUN_142617400(context, arg4, arg5);
    }
    else
    {
        ObjectGuard_142618280 state = context->provider->getObject();
        FUN_142618980(state.object, arg5);

        struct WRef { Watched_142618280* p; };
        WRef w = { context->watched };
        if (w.p)
            FUN_1425ddfd0(w.p->unk10);

        Change_142618280* previous = context->change;
        if (previous)
        {
            previous->target = 0;
            context->change = 0;
        }

        if (w.p)
            FUN_1425ddfe0(w.p->unk10);

        void* mem = DAT_1465a34b8(0x28);
        Change_142618280* change = mem ? new (mem) Change_142618280() : 0;
        if (change)
        {
            void* t = &context->unk1a0;
            Watched_142618280* wp = context->watched;
            void* b = context->unk288;
            void* a = context->unk280;
            change->target = t;
            change->unk08 = 0;
            change->unk10 = a;
            change->unk18 = b;
            change->watched = wp;
            _InterlockedExchangeAdd(&wp->refCount, 1);
        }
        context->change = change;

        {
            ObjectGuard_142618280 pendingGuard;
            Pending_142618280* pending = (Pending_142618280*)FUN_1426155d0(&pendingGuard, change);
            StateNode_142618280* node = (StateNode_142618280*)state.object;
            node->active = 1;

            void (*oldRelease)(void*) = node->pendingRelease;
            node->pendingRelease = pending->release;
            pending->release = oldRelease;

            void* oldItem = node->item;
            node->item = pending->item;
            pending->item = oldItem;

            void (*release)(void*) = pending->release;
            if (release)
                release(oldItem);
            pending->item = 0;
        }

        dispatchResult(context, FUN_142616070(&state.object));
    }

    context->flag361 = 1;
}
}   // namespace f4m_142618280

// @f4 0x142618440
namespace f4m_142618440 {
struct Request_142618440;

struct Primary_142618440
{
    virtual void v0();
};

struct Flow_142618440
{
    void FUN_142618440(Request_142618440* req);

    char pad[0x1b0];
    Request_142618440* pending;     // 0x1b0
    char pad2[0x1c1 - 0x1b8];
    bool done;                      // 0x1c1
};

void Flow_142618440::FUN_142618440(Request_142618440* req)
{
    if (pending && req == pending && !done)
    {
        Primary_142618440* p = (Primary_142618440*)((char*)this - 0x28);
        p->v0();
    }
    pending = 0;
}
}   // namespace f4m_142618440

// @f4 0x142618980
namespace f4m_142618980 {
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

    void FUN_142618980(const EntryInfo* source);
};

// Copies the entry in.
void EntryHolder::FUN_142618980(const EntryInfo* source)
{
    info.first = source->first;
    info.second = source->second;
    info.name.InitFrom(source->name);
    info.value.InitFrom(source->value);
}
}   // namespace f4m_142618980

// @f4 0x142618a10
namespace f4m_142618a10 {
namespace bnet
{
// src: reasoned layout view beginning at the secondary IUgcUploader vtable
struct ChunkedUploadView
{
    const void* uploaderVtable;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;

    // src: reasoned from the upload range and requested chunk size
    uint64_t chunkOffset;
    uint64_t chunkSize;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t uploadSize;
    uint64_t uploadedBytes;

    void FUN_142618a10(uint64_t uploadOffset, uint64_t maxChunkSize);
};

// src: RTTI
struct ChunkedUploadFlow
{
    const void* jobVtable;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t unknown0B8;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t unknown0E0;
    uint64_t unknown0E8;
    uint64_t unknown0F0;
    uint64_t unknown0F8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    ChunkedUploadView uploader;

    void FUN_1426177a0();
};

// src: RTTI (uploader virtual function)
void ChunkedUploadView::FUN_142618a10(uint64_t uploadOffset, uint64_t maxChunkSize)
{
    chunkOffset = uploadOffset;
    ChunkedUploadFlow* flow = reinterpret_cast<ChunkedUploadFlow*>(
        reinterpret_cast<char*>(this) - offsetof(ChunkedUploadFlow, uploader));
    const uint64_t remainingBytes = flow->uploader.uploadSize - flow->uploader.uploadedBytes;
    const uint64_t chunkLimit = maxChunkSize;
    const uint64_t* selectedSize;
    if (remainingBytes < chunkLimit)
        selectedSize = &remainingBytes;
    else
        selectedSize = &chunkLimit;
    chunkSize = *selectedSize;
    return flow->FUN_1426177a0();
}
}
}   // namespace f4m_142618a10

// @f4 0x142618a60
namespace f4m_142618a60 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142618a60(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142618a60

// @f4 0x142618a70
namespace f4m_142618a70 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142618a70(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142618a70

// @f4 0x142618a80
namespace f4m_142618a80 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_142618a80(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_142618a80

// @f4 0x142618a90
namespace f4m_142618a90 {
void FUN_142618c40(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_142618a90(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_142618c40(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_142618a90

// @f4 0x142618ac0
namespace f4m_142618ac0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_142683cf0 {
    char* first;
    char* last;
    char* end;
};
void FUN_142577820(int level, const char* file, const char* message);
void FUN_142598ad0(Bytes_142683cf0* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x41.
void FUN_142618ac0(Bytes_142683cf0* bytes, size_t count)
{
    if (count > 0x41) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, DAT_14303b180);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_142598ad0(bytes, count);
        }
    }
}
}   // namespace f4m_142618ac0

// @f4 0x142618b50
namespace f4m_142618b50 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142618b50(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142618b50

// @f4 0x142618b90
namespace f4m_142618b90 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142618b90(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142618b90

// @f4 0x142618bd0
namespace f4m_142618bd0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142618bd0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142618bd0

// @f4 0x142618c40
namespace f4m_142618c40 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_142618c40 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x41];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x40);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_142618ac0(DynFixedString_142618c40* self, size_t needed);

int DynFixedString_142618c40::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_142618ac0(this, neededSize + 1);
        }
        int written = FUN_14259bb30(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_142618c40

// @f4 0x142618df0
namespace f4m_142618df0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426193b0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142618df0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426193b0);
}
}   // namespace f4m_142618df0

// @f4 0x142618e20
namespace f4m_142618e20 {
extern void* (*DAT_1465a34b8)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class DownloadFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return DAT_1465a34b8(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, DownloadFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle_142618e20
{
    ~CallbackHandle_142618e20();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle_142618e20 FUN_142618df0(bnet::HttpResponseCallback* callback);

// Copies a bound DownloadFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle_142618e20 FUN_142618e20(const bnet::ChunkedUploadCallback& callback)
{
    return FUN_142618df0(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace f4m_142618e20

// @f4 0x142618ee0
namespace f4m_142618ee0 {
void* FUN_142619580(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142618df0(void* self, void* value);

void* FUN_142618ee0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142619580(input, input, settings, extra, 0);
    FUN_142618df0(self, value);
    return self;
}
}   // namespace f4m_142618ee0

// @f4 0x142618f10
namespace f4m_142618f10 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426193e0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142618f10(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426193e0);
}
}   // namespace f4m_142618f10

// @f4 0x142618f40
namespace f4m_142618f40 {
void* FUN_142619630(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142618f10(void* self, void* value);

void* FUN_142618f40(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142619630(input, input, settings, extra, 0);
    FUN_142618f10(self, value);
    return self;
}
}   // namespace f4m_142618f40

// @f4 0x142618f70
namespace f4m_142618f70 {
void* FUN_1426196e0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142618f10(void* self, void* value);

void* FUN_142618f70(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426196e0(input, input, settings, extra, 0);
    FUN_142618f10(self, value);
    return self;
}
}   // namespace f4m_142618f70

// @f4 0x142618fa0
namespace f4m_142618fa0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142619410(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142618fa0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142619410);
}
}   // namespace f4m_142618fa0

// @f4 0x142618fd0
namespace f4m_142618fd0 {
void* FUN_1426197a0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142618fa0(void* self, void* value);

void* FUN_142618fd0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426197a0(input, input, settings, extra, 0);
    FUN_142618fa0(self, value);
    return self;
}
}   // namespace f4m_142618fd0
