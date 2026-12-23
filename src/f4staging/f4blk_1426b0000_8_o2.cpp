// src/f4staging/f4blk_1426b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1426b80d0
namespace f4m_1426b80d0 {
extern "C" __declspec(dllimport) int __stdcall WinHttpQueryDataAvailable(void* handle, uint32_t* available);
extern "C" __declspec(dllimport) uint32_t __stdcall GetLastError();
extern "C" void FUN_1426b6f30(void* self);

struct Cls_1426b80d0 {
    uint8_t unk00[0x78];
    void* handle;
    uint8_t unk80[0x10];
    uint32_t lastError;
};

extern "C" void FUN_1426b80d0(Cls_1426b80d0* self)
{
    if (WinHttpQueryDataAvailable(self->handle, nullptr) == 0) {
        uint32_t err = GetLastError();
        if (self->lastError == 0 && err != 0) {
            self->lastError = err;
            FUN_1426b6f30(self);
        }
    }
}
}   // namespace f4m_1426b80d0

// @f4 0x1426b8330
namespace f4m_1426b8330 {
extern "C" __declspec(dllimport) int __stdcall WinHttpReceiveResponse(void* request, void* reserved);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
struct Request_1426b8330 {
    char pad00[0x78];
    void* handle;     // 78
    char pad80[0x10];
    uint32_t error;   // 90
};
void FUN_1426b6f30(Request_1426b8330* request);

// Starts receiving the response; on a first failure records the error and reports it (FUN_1426b6f30).
void FUN_1426b8330(Request_1426b8330* request)
{
    if (!WinHttpReceiveResponse(request->handle, 0)) {
        unsigned long error = GetLastError();
        if (!request->error && error) {
            request->error = error;
            FUN_1426b6f30(request);
        }
    }
}
}   // namespace f4m_1426b8330

// @f4 0x1426b8390
namespace f4m_1426b8390 {
uint64_t FUN_1426d8cc0();

void FUN_1426b8390(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x60);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = FUN_1426d8cc0();
    reinterpret_cast<std::atomic<uint32_t>*>(callResult1 + 0x28)->exchange(0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x60) = 0;
    return;
}
}   // namespace f4m_1426b8390

// @f4 0x1426b8400
namespace f4m_1426b8400 {
uint64_t FUN_14259b760(void* source);
uint64_t FUN_1426b8440(void* object, void* source, uint64_t count);

uint64_t FUN_1426b8400(void* object, void* source)
{
    uint64_t count = FUN_14259b760(source);
    return FUN_1426b8440(object, source, count + 1);
}
}   // namespace f4m_1426b8400

// @f4 0x1426b8c30
namespace f4m_1426b8c30 {
struct Req {
    char pad_00[0x78];
    void* m_handle;
    volatile long m_lock;
    char pad_84[8];
    volatile long m_error;
    char pad_90[0x2f88];
    long long m_total;
    char pad_3020[8];
    long m_received;
};

extern "C" long long FUN_1426b7aa0(Req*, long long);
extern "C" void FUN_1426b7e40(Req*, unsigned int);
extern "C" void FUN_1426b7f00(Req*);
extern "C" void FUN_1426b80d0(Req*, unsigned int);
extern "C" void FUN_1426b8120(Req*, void*);
extern "C" void FUN_1426b8330(Req*);
extern "C" bool FUN_1426b8d60(Req*);

// WinHTTP status callback for an HTTP request: dispatches each status to its handler.
extern "C" void FUN_1426b8c30(void*, Req* request,
                               unsigned int status, void* info,
                               unsigned int infoLength)
{
    if (!request)
        return;

    if (_InterlockedOr(&request->m_lock, 0) != 0 && status != 0x800 && status != 0x200000)
        return;

    switch (status) {
    case 0x40000: FUN_1426b7e40(request, *(unsigned int*)info); return;
    case 0x20000: FUN_1426b7f00(request); return;
    case 0x800:
        if (*(void**)info == request->m_handle) {
            _InterlockedExchange(&request->m_error, 0);
            request->m_handle = 0;
        }
        return;
    case 0x80000: FUN_1426b80d0(request, infoLength); return;
    case 0x100000:
        request->m_total += FUN_1426b7aa0(request, request->m_received);
        if (!FUN_1426b8d60(request)) FUN_1426b8330(request);
        return;
    case 0x200000: FUN_1426b8120(request, info); return;
    case 0x400000:
        if (!FUN_1426b8d60(request)) FUN_1426b8330(request);
        return;
    default: return;
    }
}
}   // namespace f4m_1426b8c30

// @f4 0x1426b8d60
namespace f4m_1426b8d60 {
typedef void* HINTERNET;
typedef unsigned long DWORD;

extern "C" __declspec(dllimport) int __stdcall WinHttpWriteData(HINTERNET hRequest, const void* lpBuffer, DWORD dwNumberOfBytesToWrite, DWORD* lpdwNumberOfBytesWritten);
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError(void);

// A request body: its bytes and their count, sent in chunks of 32 KB.
class RequestBody_1426b8d60 {
public:
    virtual ~RequestBody_1426b8d60();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual const unsigned char* GetData();     // 0x48
    const unsigned char* GetChunk(unsigned __int64 auiChunk) { return GetData() + (auiChunk << 15); }
    virtual unsigned __int64 GetSize();         // 0x50

    unsigned __int64 GetChunkCount() { return (GetSize() >> 15) + ((GetSize() & 0x7fff) > 0 ? 1 : 0); }
};

// The WinHTTP transport of a request.
class HttpTransport_1426b8d60 {
public:
    bool FUN_1426b8d60();   // writes the next chunk of the body
    void FUN_1426b6f30();   // reports the transport error

    unsigned char acHeader[0x48];
    RequestBody_1426b8d60* pBody;      // 0x48
    unsigned char acData050[0x28];
    HINTERNET hRequest;                // 0x78
    unsigned char acData080[0x10];
    DWORD dwError;                     // 0x90
    unsigned char acData094[0x3028 - 0x94];
    int iChunk;                        // 0x3028
};

// src: reasoned name 0x1426b8d60: sends the next 32 KB chunk of the request body; false when all are sent.
bool HttpTransport_1426b8d60::FUN_1426b8d60()
{
    ++iChunk;
    if (iChunk >= static_cast<int>(pBody->GetChunkCount()))
        return false;
    const unsigned __int64 uiChunk = iChunk;
    unsigned __int64 uiSize = 0;
    const unsigned __int64 uiCount = pBody->GetChunkCount();
    if (uiChunk < uiCount) {
        if (uiChunk == uiCount - 1) {
            uiSize = pBody->GetSize() & 0x7fff;
            uiSize = uiSize == 0 ? 0x8000 : uiSize;
        } else {
            uiSize = 0x8000;
        }
    }
    if (!WinHttpWriteData(hRequest, pBody->GetChunk(uiChunk), static_cast<DWORD>(uiSize), 0)) {
        const DWORD dwLastError = GetLastError();
        if (dwError == 0 && dwLastError != 0) {
            dwError = dwLastError;
            FUN_1426b6f30();
        }
    }
    return true;
}
}   // namespace f4m_1426b8d60

// @f4 0x1426b8ea0
namespace f4m_1426b8ea0 {
void FUN_14267eea0(void* apThis);

void* FUN_1426b8ea0(void* apThis)
{
	FUN_14267eea0(apThis);
	return apThis;
}
}   // namespace f4m_1426b8ea0

// @f4 0x1426b8ec0
namespace f4m_1426b8ec0 {
void FUN_14267ef10(void* apThis);

void* FUN_1426b8ec0(void* apThis)
{
	FUN_14267ef10(apThis);
	return apThis;
}
}   // namespace f4m_1426b8ec0
