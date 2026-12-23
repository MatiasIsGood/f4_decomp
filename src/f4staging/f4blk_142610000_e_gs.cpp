// src/f4staging/f4blk_142610000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x14261e1c0
namespace f4m_14261e1c0 {
extern void* (*DAT_1465a34b8)(size_t size);

namespace bnet_std {
struct void_t {};
}

namespace bnet {

// Length-prefixed string with inline storage.
template <int N>
struct FixedString {
    uint64_t length;                     // +0x00
    char text[N];                        // +0x08
    FixedString() : length(0) { text[0] = 0; }
};

// Status of an HTTP exchange handed to callbacks and error reports.
class HttpResponseInfo {
public:
    int32_t status;                      // +0x00
    int32_t error;                       // +0x04
    uint64_t unk08;                      // +0x08 not identified yet
    FixedString<0x208> message;          // +0x10
    FixedString<0x200> detail;           // +0x220
    HttpResponseInfo() : status(-1), error(-1) {}
};

// Reference-count block shared by the strong and weak pointers.
class RefCount {
public:
    virtual void Destroy();
    virtual void DeleteThis();
    long uses;                           // +0x08
    long weaks;                          // +0x0C
    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&weaks, -1) - 1 == 0)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&uses, -1) - 1 == 0)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

template <class T>
class SharedPtr {
public:
    T* object;                           // +0x00
    RefCount* count;                     // +0x08
    ~SharedPtr()
    {
        if (count)
            count->Release();
    }
};

template <class T>
class WeakPtr {
public:
    T* object;                           // +0x00
    RefCount* count;                     // +0x08
    SharedPtr<T> FUN_14264c040() const;  // lock
};

// Type-erased owner: an object and the function that destroys it.
struct OwnedRequest {
    void* object;                        // +0x00
    void (*destroy)(void*);              // +0x08
    ~OwnedRequest()
    {
        if (destroy)
            destroy(object);
    }
};

struct OwnedJob {
    void* object;                        // +0x00
    void (*destroy)(void*);              // +0x08
    ~OwnedJob()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
};

struct JobHandle {
    void* object;                        // +0x00
    void* owner;                         // +0x08
    JobHandle() {}
};

template <class R, class A>
class Callback {
public:
    int64_t id;                          // +0x08
    bool done;                           // +0x10
    uint64_t unk18;                      // +0x18 not identified yet
    A info;                              // +0x20
    Callback() : id(-1), done(false), unk18(0) {}
    virtual ~Callback() {}
    virtual void Invoke(const A& info) = 0;
};

template <class C, class T>
class CallbackBind : public C {
public:
    typedef void (T::*Method)(const HttpResponseInfo&);
    T* target;                           // +0x448
    Method method;                       // +0x450
    CallbackBind(T* t, Method m) : target(t), method(m) {}
    virtual void Invoke(const HttpResponseInfo& info) { (target->*method)(info); }
};

class Session;
class RequestContext;

}

// HTTP request job. The shared symbol map binds its constructor with integer
// parameters: session, request context, host, path, method, callback.
class C_1426249a0 {
public:
    C_1426249a0(int64_t session, int64_t context, int64_t host, int64_t path, int method,
                int64_t callback);
    uint8_t unk00[0x22668];              // not identified yet
};

namespace bnet {


OwnedRequest FUN_1425e0700(C_1426249a0* request);
struct JobOwner {
    void* object;                        // +0x00
    JobOwner() : object(0) {}
};
OwnedJob FUN_142647d80(const OwnedRequest& request, JobOwner owner);
JobHandle FUN_1425eede0(const OwnedJob& job);

class Job {
public:
    virtual void JobUnk0();
    uint64_t unk08[2];                   // +0x08 not identified yet
};

class IJobCollection {
public:
    virtual void Add(const JobHandle& job);
    void Queue(const JobHandle& job) { Add(job); }
    uint64_t unk08[0x31];                // +0x08 not identified yet
};

class RequestContext {
public:
    uint64_t unk00[4];                   // not identified yet
};

class DownloadFlow : public Job, public IJobCollection {
public:
    RequestContext context;              // +0x1A8
    WeakPtr<Session> session;            // +0x1C8
    const char* hostBegin;               // +0x1D8
    uint64_t unk1E0;                     // +0x1E0 not identified yet
    const char* hostEnd;                 // +0x1E8
    uint64_t unk1F0;                     // +0x1F0 not identified yet
    char hostEmpty[8];                   // +0x1F8

    const char* Host() const { return hostEnd == hostBegin ? hostEmpty : hostBegin; }
    void FUN_14261c780(uint64_t code, HttpResponseInfo* info);
    void FUN_14261db70(const HttpResponseInfo& info);
    void FUN_14261e1c0();
};

// Tells the server that the content was downloaded: posts
// /ugc-content/increment-downloads on the session and queues the request as a
// job of this flow; without a live session the flow fails with an error.
// src: FUN_14261e1c0 (class from RTTI bnet::DownloadFlow)
void DownloadFlow::FUN_14261e1c0()
{
    SharedPtr<Session> live = session.FUN_14264c040();
    Session* active = live.object;
    if (active)
    {
        void (DownloadFlow::*method)(const HttpResponseInfo&) = &DownloadFlow::FUN_14261db70;
        const char* host = Host();
        CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, DownloadFlow> callback(this, method);
        void* memory = DAT_1465a34b8(sizeof(C_1426249a0));
        Queue(FUN_1425eede0(FUN_142647d80(FUN_1425e0700(
            new (memory) C_1426249a0(
                reinterpret_cast<int64_t>(active), reinterpret_cast<int64_t>(&context),
                reinterpret_cast<int64_t>(host),
                reinterpret_cast<int64_t>("/ugc-content/increment-downloads"), 2,
                reinterpret_cast<int64_t>(&callback))), JobOwner())));
    }
    else
    {
        HttpResponseInfo info;
        FUN_14261c780(0x2000000000003ULL, &info);
    }
}

}
}   // namespace f4m_14261e1c0

// @f4 0x14261e470
namespace f4m_14261e470 {
// src: PC_PDB_2019 0x14261e470

extern "C" void (*DAT_1465a34c0)(void* data);

struct SSOString_14261e470
{
    uint8_t* data;         
    uint8_t* end;          
    uint64_t unk10;        
    uint64_t size;         
    uint8_t buffer[0x20];  

    ~SSOString_14261e470()
    {
        if (data != end)
            end = data;
        size = 0;
        if (data != 0)
            DAT_1465a34c0(data);
    }
};

struct State_14261e470
{
    SSOString_14261e470 first;   
    SSOString_14261e470 second;  
};

struct Owner_14261e470
{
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
    uint64_t unk0a0;  
    uint64_t unk0a8;  
    uint64_t unk0b0;  
    uint64_t unk0b8;  
    uint64_t unk0c0;  
    uint64_t unk0c8;  
    uint64_t unk0d0;  
    uint64_t unk0d8;  
    uint64_t unk0e0;  
    uint64_t unk0e8;  
    uint64_t unk0f0;  
    uint64_t unk0f8;  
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
    uint64_t unk1a0;  
    uint64_t unk1a8;  
    uint64_t unk1b0;  
    uint64_t unk1b8;  
    uint64_t unk1c0;  
    uint64_t unk1c8;  
    uint64_t unk1d0;  
    uint64_t unk1d8;  
    uint64_t unk1e0;  
    uint64_t unk1e8;  
    uint64_t unk1f0;  
    uint64_t unk1f8;  
    uint64_t unk200;  
    uint64_t unk208;  
    uint64_t unk210;  
    uint64_t unk218;  
    uint64_t unk220;  
    uint64_t unk228;  
    uint64_t unk230;  
    uint64_t unk238;  
    uint64_t unk240;  
    uint64_t unk248;  
    uint64_t unk250;  
    uint64_t unk258;  
    uint64_t unk260;  
    uint64_t unk268;  
    uint64_t unk270;  
    uint64_t unk278;  
    uint64_t unk280;  
    uint64_t unk288;  
    uint64_t unk290;  
    uint64_t unk298;  
    uint64_t unk2a0;  
    uint64_t unk2a8;  
    uint64_t unk2b0;  
    uint64_t unk2b8;  
    uint64_t unk2c0;  
    uint64_t unk2c8;  
    uint64_t unk2d0;  
    uint64_t unk2d8;  
    State_14261e470* state;  
    uint64_t unk2e8;         
    uint64_t output;         
    uint64_t unk2f8;         
};

void FUN_14261bda0(SSOString_14261e470* destination, SSOString_14261e470* source);
int FUN_142699520(const uint8_t* first, uint64_t firstSize, const uint8_t* second, void* result);

uint64_t FUN_14261e470(Owner_14261e470* owner)
{
    State_14261e470* state = owner->state;

    SSOString_14261e470 local;
    local.data = 0;
    local.end = 0;
    local.unk10 = 0;
    local.size = 0;

    SSOString_14261e470& source = state->second;
    FUN_14261bda0(&local, &source);

    if (source.data == source.end) {
        for (uint64_t i = 0; i < source.size; ++i) {
            uint8_t* destination = &local.buffer[0] + i;
            uint8_t* src = source.buffer;
            if (destination != 0)
                *destination = src[i];
        }
    }
    local.size = source.size;

    uint8_t* secondData = local.data != local.end ? local.data : local.buffer;

    SSOString_14261e470& first = owner->state->first;
    uint64_t firstSize = first.size;
    uint8_t* firstData = first.data != first.end ? first.data : first.buffer;
    uint64_t result = FUN_142699520(firstData, firstSize, secondData, &owner->output) != 0 ? 0x15000000000000ull : 0;

    return result;
}
}   // namespace f4m_14261e470
