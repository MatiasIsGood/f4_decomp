// src/f4staging/f4blk_1425b0000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1425b03d0
namespace f4m_1425b03d0 {
// src: reasoned from construction and forwarding of a request.
struct RequestContext
{
    ~RequestContext() { requestStorage[0] = '\0'; }

    uintptr_t requestKind;
    const void* requestData;
    const void* requestOptions;
    void* callback;
    void* callbackContext;
    uint64_t userData;
    char requestStorage[0x330];
};

RequestContext FUN_1425ae1f0(const void* request, const void* options, unsigned int flags, bool asynchronous);

// src: reasoned from the one-byte dispatch status.
struct RequestStatus
{
    bool completed;
};

// src: reasoned from dispatching the request.
class RequestDispatcher
{
public:
    void FUN_1425b03d0(int operation, void* result, const void* request, void* destination, void* completion,
                      const void* options, uint64_t userData, unsigned int flags, bool asynchronous);

private:
    void FUN_1425b0050(int operation, void* result, void* destination, void* completion, RequestContext* context,
                      bool* completed);
};

void RequestDispatcher::FUN_1425b03d0(int operation, void* result, const void* request, void* destination,
                                    void* completion, const void* options, uint64_t userData, unsigned int flags,
                                    bool asynchronous)
{
    RequestContext context = FUN_1425ae1f0(request, options, flags, asynchronous);
    context.userData = userData;
    RequestStatus status = RequestStatus();
    FUN_1425b0050(operation, result, destination, completion, &context, &status.completed);
}
}   // namespace f4m_1425b03d0

// @f4 0x1425b04a0
namespace f4m_1425b04a0 {
// src: reasoned from construction and forwarding of a request.
struct RequestContext
{
    ~RequestContext() { requestStorage[0] = '\0'; }

    uintptr_t requestKind;
    const void* requestData;
    const void* requestOptions;
    void* callback;
    void* callbackContext;
    uint64_t userData;
    char requestStorage[0x330];
};

RequestContext FUN_1425ae1f0(const void* request, const void* options, unsigned int flags, bool asynchronous);

// src: reasoned from the one-byte dispatch status.
struct RequestStatus
{
    bool completed;
};

// src: reasoned from dispatching the request.
class RequestDispatcher
{
public:
    void FUN_1425b03d0(int operation, void* result, const void* request, void* destination, void* completion,
                      const void* options, uint64_t userData, unsigned int flags, bool asynchronous);

private:
    void FUN_1425b0050(int operation, void* result, void* destination, void* completion, RequestContext* context,
                      bool* completed);
};

void RequestDispatcher::FUN_1425b03d0(int operation, void* result, const void* request, void* destination,
                                    void* completion, const void* options, uint64_t userData, unsigned int flags,
                                    bool asynchronous)
{
    RequestContext context = FUN_1425ae1f0(request, options, flags, asynchronous);
    context.userData = userData;
    RequestStatus status = RequestStatus();
    FUN_1425b0050(operation, result, destination, completion, &context, &status.completed);
}
}   // namespace f4m_1425b04a0

// @f4 0x1425b0570
namespace f4m_1425b0570 {
extern "C" {
    void* FUN_1425ad310(void* dst, const char* host, uint16_t port) throw(...);
    void* FUN_1425a7e60(void* dst, void* allocFn, void* freeFn);
    void FUN_1425ae1f0(void* dst, void* alloc, void* a3, uint32_t a4, uint8_t a5) throw(...);
    int FUN_1425b0050(void* a1, uint32_t a2, void* arr, void* cb, void* a5, void* opt, uint8_t* a7) throw(...);
    bool FUN_14259b490(void* a1, void* a2);
}

namespace bnet {
struct Sub8_1425b0570 {
    int64_t f8;
    uint8_t f10;
    uint8_t pad[15];

    Sub8_1425b0570() : f8(-1), f10(0) {}
};

struct BaseCallback_1425b0570 {
    virtual void v0() {}
    Sub8_1425b0570 s8;
    void* f20;
    int64_t f28;
    uint8_t pad30[8];
    void* f38;
    uint8_t f40;
    uint8_t pad41[0x207];
    void* f248;
    uint8_t f250;
    uint8_t pad251[0x1ff];

    BaseCallback_1425b0570() : s8() {
        for (int i = 0; i < 8; ++i) {
            reinterpret_cast<uint8_t*>(&f20)[i] = 0;
        }
        f28 = -1;
        f38 = 0;
        f40 = 0;
        f248 = 0;
        f250 = 0;
    }
    virtual ~BaseCallback_1425b0570() throw() {}
};

struct EmptyTerminationCB : public BaseCallback_1425b0570 {
    EmptyTerminationCB() : BaseCallback_1425b0570() {}
    virtual ~EmptyTerminationCB() throw() {}
};

struct ServerInfo {
    struct UrlPort {
        uint8_t data[0x230];
        ~UrlPort();
    };
};

struct ServerInfoWrap_1425b0570 {
    ServerInfo::UrlPort ports[0x14];
    uint8_t pad[0x10];
};

struct Allocator_1425b0570 {
    void* allocFn;
    void* freeFn;
};

struct BNetOption {
    uint8_t pad0[0x28];
    bool (*cb)(void*, void*);
    uint8_t pad30[0x8];
    uint64_t q38;
    uint8_t pad40[0x100];
    uint64_t q140;
    uint8_t pad148[0xb8];
    uint8_t b200;
    uint8_t pad201[0x15f];

    BNetOption(Allocator_1425b0570* alloc) {
        void* a = FUN_1425a7e60(alloc, (void*)&malloc, (void*)&free);
        FUN_1425ae1f0(this, a, 0, 4, 0);
    }
    BNetOption* setCb(bool (*fn)(void*, void*)) {
        cb = fn;
        return this;
    }
    ~BNetOption() {
        if (b200 && !b200) {
            q38 = 0;
        }
    }
};
}

static __forceinline int CallStart_1425b0570(void* a1, uint32_t a2, void* sv, void* cb, void* a5, bnet::BNetOption* opt) {
    uint8_t flag;
    memset(&flag, 0, sizeof(flag));
    return FUN_1425b0050(a1, a2, sv, cb, a5, opt, &flag);
}

// Initializes BNet termination callback, server list, and option block, then runs the request helper.
// src: reasoned name
int BNetInitHelper_1425b0570(void* a1, uint32_t a2, const char* host, uint16_t port) {
    bnet::EmptyTerminationCB cb;
    bnet::ServerInfoWrap_1425b0570 servers;
    void* sv = FUN_1425ad310(&servers, host, port);
    bnet::Allocator_1425b0570 alloc;
    return CallStart_1425b0570(a1, a2, sv, &cb, 0, bnet::BNetOption(&alloc).setCb(&FUN_14259b490));
}
}   // namespace f4m_1425b0570
