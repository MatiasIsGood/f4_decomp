// src/f4staging/f4blk_142610000_f_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x14261fce0
namespace f4m_14261fce0 {
// src: reasoned names for the WinHTTP request arguments.
typedef void* HttpHandle;
typedef void (__stdcall *HttpStatusCallback)(HttpHandle, uintptr_t, unsigned long, void*, unsigned long);

extern "C" {
__declspec(dllimport) HttpHandle __stdcall WinHttpOpenRequest(
    HttpHandle connection, const wchar_t* verb, const wchar_t* objectName,
    const wchar_t* version, const wchar_t* referrer, const wchar_t** acceptTypes,
    unsigned long flags);
__declspec(dllimport) HttpStatusCallback __stdcall WinHttpSetStatusCallback(
    HttpHandle request, HttpStatusCallback callback, unsigned long notifications, uintptr_t reserved);
__declspec(dllimport) int __stdcall WinHttpSetTimeouts(
    HttpHandle request, int resolveTimeout, int connectTimeout, int sendTimeout, int receiveTimeout);
__declspec(dllimport) int __stdcall WinHttpSetOption(
    HttpHandle request, unsigned long option, void* value, unsigned long size);
__declspec(dllimport) int __stdcall WinHttpSendRequest(
    HttpHandle request, const wchar_t* headers, unsigned long headersLength, void* data,
    unsigned long dataLength, unsigned long totalLength, uintptr_t context);

void __stdcall DAT_142620900(HttpHandle, uintptr_t, unsigned long, void*, unsigned long);
size_t FUN_14259b760(const wchar_t* text);
int FUN_14259b790(const char* text, const char* prefix, size_t prefixLength);
void FUN_14261f040(int level, const wchar_t* format, ...);
struct DownloadError { int64_t code; }; // src: reasoned
DownloadError FUN_142643170();
bool FUN_14264bd50(bool* settings);
}

extern void (*DAT_1465a34c0)(void*);
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const char* DAT_1438b8f90;
extern int DAT_143057c98;
extern const char DAT_142c4bb83[];
extern const wchar_t DAT_143052638[];
extern const wchar_t DAT_143052670[];

// src: reasoned names for string storage and its inline character buffer.
template <class Char, size_t Capacity>
struct DownloadStringBuffer {
    Char* allocated;
    Char* writePosition;
    Char* end;
    size_t length;
    Char characters[Capacity];

    void Release() {
        if (allocated) {
            DAT_1465a34c0(allocated);
            allocated = 0;
            writePosition = 0;
            end = 0;
        }
    }

    const Char* GetText() const {
        return static_cast<size_t>(end - allocated) > 0 ? allocated : characters;
    }
};

template <class Char, size_t Capacity>
struct DownloadString : DownloadStringBuffer<Char, Capacity> {
    ~DownloadString() {
        this->Release();
    }
};

struct FixedString_142620720 : DownloadStringBuffer<char, 256> {
    explicit FixedString_142620720(const wchar_t* text) {
        allocated = 0;
        end = 0;
        length = 0;
        characters[0] = 0;
        writePosition = allocated;
        AssignWChar_142620720(text, FUN_14259b760(text) + 1);
    }

    ~FixedString_142620720() {
        Release();
    }

    void AssignWChar_142620720(const wchar_t* text, size_t count);
};

namespace bnet {

struct DownloadEndpoint;
extern "C" void FUN_142644180(DownloadEndpoint* endpoint);
extern "C" void FUN_1426458d0(const char* url, unsigned short port, const char* defaultPath,
                             DownloadEndpoint* endpoint);

// src: reasoned names for the parsed URL and connection parameters.
struct DownloadEndpoint {
    DownloadStringBuffer<wchar_t, 128> host;
    DownloadStringBuffer<wchar_t, 128> authority;
    unsigned short port;
    bool secure;
    unsigned int flags;
    DownloadStringBuffer<char, 2048> resource;
    size_t resourceLength;

    DownloadEndpoint() {
        FUN_142644180(this);
    }

    ~DownloadEndpoint() {
        resource.Release();
        authority.Release();
        host.Release();
    }
};

// src: reasoned names for the WinHTTP handles and request state.
struct DownloadConnection {
    HttpHandle session;
    HttpHandle connection;
    bool secure;
    HttpHandle request;
    HttpHandle previousRequest;
    bool started;
    long completed;
    long sent;
    long stopped;
    uintptr_t statusContext;
};

extern "C" DownloadError FUN_14267d280(DownloadConnection* connection, DownloadEndpoint* endpoint,
                                 uintptr_t* statusContext);

class FileDownloader;
extern "C" void FUN_142642880(FileDownloader* downloader);
extern "C" void FUN_14261f5a0(FileDownloader* downloader);

// src: RTTI
class FileDownloader {
public:
    virtual ~FileDownloader();
    virtual void FUN_14261fce0();
    virtual void Pause(); // src: reasoned
    virtual void Cancel(); // src: reasoned
    virtual void ReportError(int64_t error); // src: reasoned

private:
    // src: reasoned names for the downloader's job and URL state.
    std::aligned_storage<0x160, 8>::type jobState;
    DownloadString<wchar_t, 256> url;
    std::aligned_storage<0x18, 8>::type urlState;
    void* server;
    std::aligned_storage<0x18, 8>::type serverState;
    long state;
    DownloadConnection http;
};

// Starts the request for the download URL. The original name is unknown.
void FileDownloader::FUN_14261fce0() {
    FUN_142642880(this);
    http.started = true;

    const long currentState = _InterlockedOr(&state, 0);
    if (currentState == 2) {
        return;
    }
    if (!server) {
        _InterlockedExchange(&http.stopped, 1);
        return;
    }

    DownloadEndpoint endpoint;
    int port = 80;
    const wchar_t* urlText = url.GetText();
    FixedString_142620720 requestUrl(urlText);
    if (FUN_14259b790(requestUrl.GetText(), DAT_1438b8f90, DAT_143057c98) == 0) {
        port = 443;
    }
    FUN_1426458d0(requestUrl.GetText(), static_cast<unsigned short>(port), DAT_142c4bb83, &endpoint);

    DownloadError error = FUN_14267d280(&http, &endpoint, &http.statusContext);
    if (error.code) {
        ReportError(error.code);
        return;
    }

    size_t objectOffset = endpoint.host.length + 1;
    const size_t prefixLength = endpoint.secure ? 8 : 7; // "https://" or "http://"
    objectOffset += prefixLength;
    unsigned long requestFlags = 0;
    if (http.secure) {
        requestFlags = 0x800000;
    }
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 2 && DAT_1438b09d8 >= 1) {
        FUN_14261f040(2, DAT_143052638, url.GetText());
    }

    http.request = WinHttpOpenRequest(http.connection, DAT_143052670, url.GetText() + objectOffset,
                                     0, 0, 0, requestFlags);
    if (!http.request) {
        ReportError(FUN_142643170().code);
        return;
    }
    if (WinHttpSetStatusCallback(http.request, DAT_142620900, 0xffffffff, 0) ==
        reinterpret_cast<HttpStatusCallback>(static_cast<intptr_t>(-1))) {
        ReportError(FUN_142643170().code);
        FUN_14261f5a0(this);
        return;
    }
    if (!WinHttpSetTimeouts(http.request, -1, -1, -1, -1)) {
        ReportError(FUN_142643170().code);
        return;
    }

    bool settings;
    if (FUN_14264bd50(&settings)) {
        unsigned long securityFlags = 0x3300;
        WinHttpSetOption(http.request, 31, &securityFlags, sizeof(securityFlags));
    }
    unsigned long secureProtocols = 0xa80;
    WinHttpSetOption(http.request, 84, &secureProtocols, sizeof(secureProtocols));

    if (!WinHttpSendRequest(http.request, 0, 0, 0, 0, 0, reinterpret_cast<uintptr_t>(this))) {
        ReportError(FUN_142643170().code);
        return;
    }
    if (http.request) {
        _InterlockedExchange(&http.sent, 1);
    }
}

} // namespace bnet
}   // namespace f4m_14261fce0
