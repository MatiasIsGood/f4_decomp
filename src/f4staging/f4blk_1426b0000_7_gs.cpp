// src/f4staging/f4blk_1426b0000_7_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <Windows.h>
#include <type_traits>

// @f4 0x1426b7590
namespace f4m_1426b7590 {
// src: reasoned from deallocation of the string's heap storage
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

// src: reasoned from the begin and end pointers and the inline storage
template <class T, size_t InlineCapacity>
struct FixedBuffer {
    T* begin;
    T* end;
    size_t heapCapacity;
    size_t count;
    T inlineBuffer[InlineCapacity];

    T* data()
    {
        return begin != end ? begin : inlineBuffer;
    }
};

// src: reasoned from the converted response headers
struct ResponseHeaders : FixedBuffer<char, 4000> {
    ResponseHeaders()
    {
        begin = 0;
        end = 0;
        heapCapacity = 0;
        inlineBuffer[0] = '\0';
        count = 1;
    }

    ~ResponseHeaders()
    {
        // Q14: preserve the logical end selection during cleanup.
        end = begin != end ? begin : end;
        count = 0;
        if (begin)
            DAT_1465a34c0(begin);
    }
};

// src: reasoned from the lock and the captured allocator state
struct TransportContext {
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    void* allocatorState;
    unsigned __int64 : 64;
    void* activeAllocatorState;
    long allocatorInUse;
};

struct ElementNode;

// src: constructor symbol and allocator context argument
template <class T>
class CustomArrayAllocator {
public:
    explicit CustomArrayAllocator(TransportContext* context) : context(context) {}

private:
    TransportContext* context;
};

class HttpResponse;
extern void FUN_1426b6c30(HttpResponse* response);

// src: constructor symbol and response object lifetime
class HttpResponse {
public:
    HttpResponse(char* headers, unsigned char* body, size_t bodySize,
                 CustomArrayAllocator<ElementNode>& allocator);
    ~HttpResponse() { FUN_1426b6c30(this); }

private:
    // The constructor and destructor own the response representation.
    std::aligned_storage<7744, 8>::type responseStorage;
};

// src: reasoned from a response body pointer and length passed together
struct ResponseBodyView {
    ResponseBodyView(size_t size, unsigned char* data) : data(data), size(size) {}

    unsigned char* data;
    size_t size;
};

// src: reasoned from the returned object and its matching cleanup callback
struct RequestContinuation {
    void* request;
    void (*destroy)(void*);

    ~RequestContinuation()
    {
        if (destroy)
            destroy(request);
    }
};

// src: reasoned from the virtual response and failure dispatch
class RequestHandler {
public:
    virtual void Destroy();
    virtual void Start();
    virtual void Cancel();
    virtual RequestContinuation OnResponse(HttpResponse& response);
    virtual RequestContinuation OnFailure(__int64 error);
};

// src: RTTI
class WinHttpTransport {
public:
    virtual void Destroy();
    virtual void StartRequest();
    virtual void FinishRequest();
    virtual void Cancel();
    virtual void OnError(const char* message);

private:
    __int64 requestError;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    RequestHandler* handler;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    bool ownsAllocator;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned int : 32;
    bool completed;
    long inProgress;
    long cancelled;
    unsigned long transportError;
    FixedBuffer<wchar_t, 2000> wideHeaders;
    FixedBuffer<unsigned char, 4096> body;
};

extern const char* FUN_142642c50(unsigned long error);
extern TransportContext* FUN_1426d8cc0();
extern bool FUN_1426d8d10(WinHttpTransport* transport);
extern void FUN_1426b9400(ResponseHeaders* headers, size_t size);
extern void FUN_1426b6f30(WinHttpTransport* transport);
extern void FUN_1426d94c0(WinHttpTransport* transport, HttpResponse& response, char* headers,
                          ResponseBodyView body);
extern void FUN_1426b7dc0(WinHttpTransport* transport, const RequestContinuation& continuation);

// src: reasoned from response dispatch and request completion
void WinHttpTransport::FinishRequest()
{
    if (_InterlockedOr(&cancelled, 0) != 0 || !FUN_1426d8d10(this))
        return;

    if (!ownsAllocator) {
        ownsAllocator = _InterlockedExchange(&FUN_1426d8cc0()->allocatorInUse, 1) == 0;
        if (ownsAllocator) {
            TransportContext* context = FUN_1426d8cc0();
            context->activeAllocatorState = context->allocatorState;
        }
        if (!ownsAllocator)
            return;
    }

    if (transportError) {
        const char* message = FUN_142642c50(transportError);
        OnError(message);
    }

    ResponseHeaders headers;
    if (wideHeaders.count) {
        const wchar_t* source = wideHeaders.data();
        if (source && *source) {
            int size = WideCharToMultiByte(CP_UTF8, 0, source, -1, 0, 0, 0, 0);
            if (size > 0) {
                FUN_1426b9400(&headers, static_cast<size_t>(size));
                char* destination = headers.data();
                if (destination && !WideCharToMultiByte(CP_UTF8, 0, source, -1, destination, size, 0, 0)) {
                    unsigned long error = GetLastError();
                    if (!transportError && error) {
                        transportError = error;
                        FUN_1426b6f30(this);
                    }
                }
            }
        }
    }

    CustomArrayAllocator<ElementNode> allocator(FUN_1426d8cc0());
    HttpResponse response(headers.data(), body.data(), body.count, allocator);
    // Q14: Capture the headers and body length before forming the body view.
    char* utf8Headers = headers.data();
    const size_t bodySize = body.count;
    FUN_1426d94c0(this, response, utf8Headers, ResponseBodyView(bodySize, body.data()));

    __int64 errorState = _InterlockedOr64(&requestError, 0);
    if (errorState == 0) {
        RequestHandler& requestHandler = *handler;
        FUN_1426b7dc0(this, requestHandler.OnResponse(response));
    } else {
        RequestHandler& requestHandler = *handler;
        const __int64 error = _InterlockedOr64(&requestError, 0);
        FUN_1426b7dc0(this, requestHandler.OnFailure(error));
    }

    if (ownsAllocator) {
        _InterlockedExchange(&FUN_1426d8cc0()->allocatorInUse, 0);
        ownsAllocator = false;
    }

    completed = true;
    _InterlockedExchange(&inProgress, 0);
}

}
}   // namespace f4m_1426b7590
