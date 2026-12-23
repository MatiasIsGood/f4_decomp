// src/f4staging/f4blk_1426b0000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdexcept>

// @f4 0x1426b8120
namespace f4m_1426b8120 {
extern void (*DAT_1465a34c0)(void *);
template<class T> struct StringStorage {
    T *begin, *current, *limit;
    StringStorage() : begin(0), current(0), limit(0) {}
    ~StringStorage() {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            current = 0;
            limit = 0;
        }
    }
};
template<class T, unsigned N> struct FixedString : StringStorage<T> {
    size_t length;
    T buffer[N];
    FixedString() { clear(); }
    void clear() {
        length = 0;
        buffer[0] = 0;
        current = begin;
    }
    T *data() { return limit - begin ? begin : buffer; }
    operator const T *() const {
        const ptrdiff_t available = limit - begin;
        return available ? begin : buffer;
    }
};
struct ConvertedUrl : FixedString<char,128> { ConvertedUrl(const wchar_t *); };
typedef FixedString<char,160> ErrorMessage;
typedef FixedString<wchar_t,128> RequestUrl;

struct ResponseError {
    unsigned long long category;
    unsigned code;
};
struct RequestService {
    RequestUrl FUN_14267f740();
    struct Methods {
        void (*operations[6])();
        void (*report)(RequestService *, const char *);
    } *methods;
};
struct RequestState {
    char requestData[0x40];
    unsigned requestId;
    RequestService *service;
    char transferState[0x38];
    volatile long retrying;
    unsigned char retryState[4];
    unsigned errorCode;
};
extern void FUN_1426b6f30(RequestState *);
extern void *FUN_14267f880(RequestService *, unsigned);
extern void *DAT_1465a22c8;
extern int DAT_1438b09d4, DAT_1438b09d8;
extern void FUN_1425ee650(int, const char *);
extern void FUN_1426b8630(RequestState *);
extern size_t FUN_14259b760(const wchar_t *);
extern void FUN_1426b8440(ConvertedUrl *, const wchar_t *, size_t);
extern void FUN_1426b9090(ErrorMessage *, const char *, ...);
inline ConvertedUrl::ConvertedUrl(const wchar_t *text) {
    FUN_1426b8440(this, text, FUN_14259b760(text) + 1);
}
static inline bool retryable(unsigned code) {
    switch (code) {
    case 12004:
    case 12015:
    case 12029:
    case 12030:
    case 12032: return true;
    default: return false;
    }
}
void FUN_1426b8120(RequestState *request, const ResponseError& error) {
    if (!_InterlockedOr(&request->retrying, 0) && error.category == 5 && retryable(error.code)) {
        FUN_1426b6f30(request);
        if (!FUN_14267f880(request->service, request->requestId)) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 1 && DAT_1438b09d8 >= 1)
                FUN_1425ee650(1, "Failure in request, attempting retry");
            _InterlockedExchange(&request->retrying, 1);
            FUN_1426b8630(request);
        }
        return;
    }
    ErrorMessage message;
    FUN_1426b9090(&message, "Request failure to %s",
                  ConvertedUrl(request->service->FUN_14267f740()).data());
    RequestService *service = request->service;
    service->methods->report(service, message.data());
    unsigned code = error.code;
    if (!request->errorCode && code) {
        request->errorCode = code;
        FUN_1426b6f30(request);
    }
}
}   // namespace f4m_1426b8120

// @f4 0x1426b8440
namespace f4m_1426b8440 {
extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
void FUN_142645050(void* self, const wchar_t* src, size_t len) throw(...);
size_t FUN_14259bae0(char* dst, size_t dstCap, const wchar_t* src, size_t srcLen) throw(...);
void FUN_1426b9350(void* self, size_t newLen) throw(...);
void FUN_142577820(int level, const char* fmt, ...);
}

struct FixedWStringTmp_1426b8440 {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[128];

    FixedWStringTmp_1426b8440(const wchar_t* s, size_t n) {
        heap = 0;
        cap = 0;
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        FUN_142645050(this, s, n);
    }
    ~FixedWStringTmp_1426b8440() {
        if (heap) {
            DAT_1465a34c0(heap);
        }
    }
    const wchar_t* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedString_1426b8440 {
    char* heap;
    char* end;
    char* cap;
    size_t len;
    char inlineBuf[1];

    char* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignWChar_1426b8440(const wchar_t* src, size_t srcLen);
};

// Converts a wide-character string to UTF-8 and assigns it into this fixed-buffer string.
// src: reasoned name
void FixedString_1426b8440::AssignWChar_1426b8440(const wchar_t* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedWStringTmp_1426b8440 tmp(src, srcLen);
    size_t req = FUN_14259bae0(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 5) {
            if (DAT_1438b09d8 >= 1) {
                FUN_142577820(5, "FixedString Error: StringUtil::WCharToChar() failed: Dump: %ls", tmp.CStr());
            } else {
                FUN_142577820(5, "FixedString Error: StringUtil::WCharToChar() count failed");
            }
        }
    } else {
        FUN_1426b9350(this, req);
        if (FUN_14259bae0(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 5) {
                if (DAT_1438b09d8 >= 1) {
                    FUN_142577820(5, "FixedString Error: StringUtil::WCharToChar() failed: Dump: %ls", tmp.CStr());
                } else {
                    FUN_142577820(5, "FixedString Error: StringUtil::WCharToChar() failed");
                }
            }
        }
    }
}
}   // namespace f4m_1426b8440

// @f4 0x1426b8630
namespace f4m_1426b8630 {
typedef void *HINTERNET;
typedef unsigned long DWORD;
typedef size_t DWORD_PTR;
typedef void (*WINHTTP_STATUS_CALLBACK)(HINTERNET, DWORD_PTR, DWORD, void *,
                                        DWORD);
extern "C" {
__declspec(dllimport) DWORD GetCurrentThreadId();
__declspec(dllimport) HINTERNET WinHttpOpenRequest(HINTERNET, const wchar_t *,
                                                   const wchar_t *,
                                                   const wchar_t *,
                                                   const wchar_t *,
                                                   const wchar_t **, DWORD);
__declspec(dllimport) WINHTTP_STATUS_CALLBACK WinHttpSetStatusCallback(
    HINTERNET, WINHTTP_STATUS_CALLBACK, DWORD, DWORD_PTR);
__declspec(dllimport) int WinHttpSetTimeouts(HINTERNET, int, int, int, int);
__declspec(dllimport) int WinHttpSetOption(HINTERNET, DWORD, void *, DWORD);
__declspec(dllimport) int WinHttpSendRequest(HINTERNET, const wchar_t *, DWORD,
                                             void *, DWORD, DWORD, DWORD_PTR);
}
enum {
  WINHTTP_FLAG_SECURE = 0x800000,
  WINHTTP_OPTION_SECURITY_FLAGS = 31,
  WINHTTP_OPTION_SECURE_PROTOCOLS = 84
};
const DWORD WINHTTP_CALLBACK_FLAG_ALL_NOTIFICATIONS = 0xffffffff;

typedef const wchar_t *MediaType;
extern void (*DAT_1465a34c0)(void *);
struct BnetPtrVector {
  MediaType *first;
  MediaType *last;
  MediaType *limit;
  BnetPtrVector() : first(0), last(0), limit(0) {}
};
extern BnetPtrVector &BnetPtrVector_Assign(BnetPtrVector *,
                                           const BnetPtrVector &);
extern void FUN_14260f680(BnetPtrVector *, size_t);
struct AcceptTypes : BnetPtrVector {
  size_t count;
  unsigned char storage[sizeof(MediaType) * 3];
  MediaType *fixed() { return reinterpret_cast<MediaType *>(storage); }
  const MediaType *fixed() const {
    return reinterpret_cast<const MediaType *>(storage);
  }
  void FUN_14260e0f0(size_t);

  AcceptTypes(const AcceptTypes &other) : count(0) {
    BnetPtrVector_Assign(this, other);
    if (other.first == other.last) {
      for (size_t i = 0; i < other.count; ++i)
        new (fixed() + i) MediaType(other.fixed()[i]);
    }
    count = other.count;
  }
  ~AcceptTypes() {
    if (first != last)
      last = first;
    count = 0;
    if (first)
      DAT_1465a34c0(first);
  }
  size_t size() const { return last - first; }
  size_t capacity() const { return limit - first; }
  size_t grownCapacity(size_t needed) const {
    size_t next = capacity();
    next =
        size_t(-1) / sizeof(MediaType) - next / 2 < next ? 0 : next + next / 2;
    if (next < needed)
      next = needed;
    return next;
  }
  void grow(size_t addition) {
    if (size_t(limit - last) < addition) {
      if (size_t(-1) / sizeof(MediaType) - size() < addition)
        std::_Xlength_error("vector<T> too long");
      FUN_14260f680(this, grownCapacity(size() + addition));
    }
  }
  void appendDynamic(const MediaType &value) {
    if (&value < last && first <= &value) {
      size_t index = &value - first;
      if (last == limit)
        grow(1);
      const MediaType &existing = first[index];
      new (last) MediaType(existing);
      ++last;
    } else {
      if (last == limit)
        grow(1);
      new (last) MediaType(value);
      ++last;
    }
    count = size();
  }
  void push(const MediaType &value) {
    if (first != last) {
      appendDynamic(value);
    } else {
      size_t next = count + 1;
      if (next > 3) {
        FUN_14260e0f0(next);
        appendDynamic(value);
      } else {
        new (fixed() + (next - 1)) MediaType(value);
        ++count;
      }
    }
  }
};
struct HttpConnection {
  void *session;
  HINTERNET handle;
  bool secure;
};
struct RequestService {
  virtual void operation0() = 0;
  virtual void operation1() = 0;
  virtual void operation2() = 0;
  virtual void operation3() = 0;
  virtual void operation4() = 0;
  virtual void operation5() = 0;
  virtual void operation6() = 0;
  virtual void operation7() = 0;
  virtual void operation8() = 0;
  virtual void operation9() = 0;
  virtual size_t bodyLength() = 0;
  virtual const wchar_t *path() = 0;
  virtual bool useSecurityFlags() = 0;
  char serviceData[0x190 - 8];
  void *error;
  int methodIndex;
  char responseData[0x1160 - 0x19c];
  AcceptTypes accept;
  char options[0x215b8 - 0x1198];
  bool infiniteTimeout;
};
namespace bnet {
class WinHttpTransport;
}
typedef bnet::WinHttpTransport RequestState;
class bnet::WinHttpTransport {
  void StartRequest();

public:
  virtual void operation0() = 0;
  virtual void operation1() = 0;
  virtual void operation2() = 0;
  virtual void operation3() = 0;
  virtual void report(void *) = 0;
  char requestData[0x40 - 8];
  volatile unsigned threadId;
  bool started;
  RequestService *service;
  char connectionData[0x78 - 0x50];
  HINTERNET handle;
  volatile long completed;
  long transferState;
  volatile long retrying, sending;
};
struct Timeout {
  size_t duration;
  bool enabled;
};
extern HttpConnection *FUN_14267f5a0(RequestService *, unsigned);
extern void *FUN_142643170();
extern Timeout *FUN_1426b7cf0(RequestState *, Timeout *);
extern bool FUN_1426b7120(RequestState *);
extern void FUN_1426b6f30(RequestState *);
extern void FUN_1426d8d90(RequestState *, RequestService *);
extern const wchar_t *DAT_1438bb3d8[];
extern void FUN_1426b8c30(HINTERNET, DWORD_PTR, DWORD, void *, DWORD);

// src: PC_PDB_2019 0x1426b8630
void bnet::WinHttpTransport::StartRequest() {
  RequestState *request = this;
  _InterlockedExchange(&request->completed, 0);
  RequestService *service = request->service;
  unsigned id = GetCurrentThreadId();
  if (request->started)
    request->threadId = id;
  else {
    request->threadId = id;
    request->started = true;
  }
  HttpConnection *connection = FUN_14267f5a0(service, request->threadId);
  if (!connection) {
    request->report(service->error);
    return;
  }
  AcceptTypes accept(service->accept);
  accept.push(0);
  DWORD flags = 0;
  if (connection->secure)
    flags |= WINHTTP_FLAG_SECURE;
  const wchar_t **types =
      accept.first != accept.last ? accept.first : accept.fixed();
  const wchar_t *verb = DAT_1438bb3d8[service->methodIndex];
  HINTERNET handle = connection->handle;
  request->handle =
      WinHttpOpenRequest(handle, verb, service->path(), 0, 0, types, flags);
  if (!request->handle) {
    void *error = FUN_142643170();
    request->report(error);
    return;
  }
  if (WinHttpSetStatusCallback(request->handle, FUN_1426b8c30,
                               WINHTTP_CALLBACK_FLAG_ALL_NOTIFICATIONS, 0) ==
      reinterpret_cast<WINHTTP_STATUS_CALLBACK>(-1)) {
    void *error = FUN_142643170();
    request->report(error);
    FUN_1426b6f30(request);
    return;
  }
  Timeout selected, value;
  if (service->infiniteTimeout) {
    if (!WinHttpSetTimeouts(request->handle, -1, -1, -1, -1)) {
      void *error = FUN_142643170();
      request->report(error);
      return;
    }
  } else if (FUN_1426b7cf0(request, &selected)->enabled) {
    size_t duration = FUN_1426b7cf0(request, &value)->duration;
    if (!WinHttpSetTimeouts(request->handle, -1, int(duration), int(duration),
                            int(duration))) {
      void *error = FUN_142643170();
      request->report(error);
      return;
    }
  }
  if (service->useSecurityFlags()) {
    DWORD flags = 0x3300;
    WinHttpSetOption(request->handle, WINHTTP_OPTION_SECURITY_FLAGS, &flags,
                     sizeof(flags));
  }
  DWORD protocols = 0xa80;
  WinHttpSetOption(request->handle, WINHTTP_OPTION_SECURE_PROTOCOLS, &protocols,
                   sizeof(protocols));
  if (!FUN_1426b7120(request)) {
    void *error = FUN_142643170();
    request->report(error);
    FUN_1426b6f30(request);
    return;
  }
  size_t length = service->bodyLength();
  if (!_InterlockedOr(&request->retrying, 0))
    FUN_1426d8d90(request, service);
  if (!WinHttpSendRequest(request->handle, 0, 0, 0, 0, DWORD(length),
                          DWORD_PTR(request))) {
    void *error = FUN_142643170();
    request->report(error);
    return;
  }
  _InterlockedExchange(&request->sending, 1);
  if (!request->handle)
    _InterlockedExchange(&request->sending, 0);
}
}   // namespace f4m_1426b8630
