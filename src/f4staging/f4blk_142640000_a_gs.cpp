// src/f4staging/f4blk_142640000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <chrono>
#include <memory>
#include <new>
#include <utility>
#include <vector>
#include <algorithm>
#include <assert.h>
#include <string.h>

// @f4 0x14264a3a0
namespace f4m_14264a3a0 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

// Text with inline storage for N chars: the heap vector, the length and the characters in place.
template <unsigned N>
class FixedString {
public:
    FixedString() : uiLength(0)
    {
        acBuffer[0] = 0;
        Clear();
    }
    void Clear()
    {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }

    std::vector<char, StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// Text with inline storage only.
template <unsigned N>
class InlineString {
public:
    InlineString() : uiLength(0) { acBuffer[0] = 0; }
    void FUN_1425f35b0(const void* apText);   // assigns another string's text

    unsigned __int64 uiReserved;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

}  // namespace _impl

// An error code with its message.
struct BNetErrorInfo {
    explicit BNetErrorInfo(unsigned __int64 auiCode) : uiCode(auiCode) {}

    unsigned __int64 uiCode;
    _impl::InlineString<0x100> kMessage;
};

// The result of a session authentication: the session token and two values that come with it.
struct SessionAuthResult {
    SessionAuthResult() : pValue0(0), pValue1(0) {}

    _impl::FixedString<0x7d0> kToken;
    const void* pValue0;
    const void* pValue1;
};

// What a request reports back (only the text read here).
struct HttpResponseInfo {
    unsigned char acReserved[0x18];
    unsigned char acText[1];   // 0x18
};

}  // namespace bnet

// The listener told about the session refresh.
class SessionListener_14264a3a0 {
public:
    void FUN_142649e40(const bnet::SessionAuthResult& arResult);   // takes the refreshed session
};

// The user processor (only the members used here).
class UserProcessor_14264a3a0 {
public:
    std::shared_ptr<SessionListener_14264a3a0> FUN_1425fcae0();   // the session listener

    unsigned char acReserved[0x1a8];
    unsigned char acObservers[8];           // 0x1a8: who is told about errors
    unsigned int uiFlags;                   // 0x1b0: bit 0 while a refresh runs
};

// The session (only the member used here).
struct Session_14264a3a0 {
    void UpdateRefreshTime() { kLastRefresh = std::chrono::system_clock::now(); }

    unsigned char acReserved[0x1628];
    std::chrono::system_clock::time_point kLastRefresh;   // 0x1628
};

// The session processor (only the member used here).
struct SessionProcessor_14264a3a0 {
    __int64 iDue;   // when the next refresh is due
};

// The library's global state (only the member read here).
struct Core_14264a3a0 {
    unsigned char acReserved[0x1a5cc];
    std::atomic<int> kShuttingDown;   // 0x1a5cc
};

extern Core_14264a3a0* DAT_1466a3978;

void FUN_142645d70(void* apObservers, const bnet::BNetErrorInfo& arError);   // tells the observers about an error

// What the refresh callback captures.
struct RefreshClosure_14264a3a0 {
    SessionProcessor_14264a3a0* pProcessor;
    UserProcessor_14264a3a0* pUser;
    Session_14264a3a0* pSession;
};

// src: reasoned name 0x14264a3a0: the session refresh's completion, called with the result, the error and the reply.
void FUN_14264a3a0(const RefreshClosure_14264a3a0* apThis, void* apOperation, const bnet::SessionAuthResult& arResult,
    unsigned __int64 auiError, const bnet::HttpResponseInfo& arInfo)
{
    if (DAT_1466a3978->kShuttingDown.fetch_or(0) == 0) {
        if (auiError) {
            const void* pMessage = arInfo.acText;
            bnet::BNetErrorInfo kError(auiError);
            kError.kMessage.FUN_1425f35b0(pMessage);
            FUN_142645d70(apThis->pUser->acObservers, kError);
            std::shared_ptr<SessionListener_14264a3a0> spListener = apThis->pUser->FUN_1425fcae0();
            if (spListener)
                spListener->FUN_142649e40(bnet::SessionAuthResult());
        } else {
            std::shared_ptr<SessionListener_14264a3a0> spListener = apThis->pUser->FUN_1425fcae0();
            if (spListener)
                spListener->FUN_142649e40(arResult);
        }
        apThis->pProcessor->iDue = 0;
        apThis->pSession->UpdateRefreshTime();
    }
    apThis->pUser->uiFlags &= ~1u;
}
}   // namespace f4m_14264a3a0

// @f4 0x14264a550
namespace f4m_14264a550 {
struct Report_14264a550
{
    uint64_t flags;
    uint64_t text;
    uint64_t unk10;
    uint8_t unk18;
};

struct Reporter_14264a550
{
    uint8_t unk00;
};

struct Manager_14264a550
{
    uint8_t pad00[0x1a8];
    Reporter_14264a550 reporter;
};

struct Flags_14264a550
{
    uint64_t value;
    uint8_t expired;
};

struct Context_14264a550
{
    Flags_14264a550* flags;
    Manager_14264a550* manager;
};

extern "C" const char DAT_143058d48[];

extern "C" uint64_t FUN_14259b740(const char* text);
extern "C" void FUN_142645d70(Reporter_14264a550* reporter, Report_14264a550* report);
extern "C" void FUN_14257a330(void* fixedString, const char* text, uint64_t value);

// src: PC_PDB_2019 0x14264a550
void FUN_14264a550(Context_14264a550* context, int64_t threshold, int64_t value)
{
    char storage[0x120];

    if (value < threshold)
    {
        Report_14264a550* report = (Report_14264a550*)storage;
        report->flags = 0x2000000000004ULL;
        report->unk10 = 0;
        report->unk18 = 0;

        uint64_t result = FUN_14259b740(DAT_143058d48);
        FUN_14257a330((uint8_t*)report + 8, DAT_143058d48, result);
        FUN_142645d70((Reporter_14264a550*)((uint8_t*)context->manager + 0x1a8), report);
        context->flags->expired = 1;
    }
    else
    {
        context->flags->value = (uint64_t)value;
    }
}
}   // namespace f4m_14264a550

// @f4 0x14264a9e0
namespace f4m_14264a9e0 {
uint64_t FUN_14259b740(const char* apText); // bnet::_impl::StringUtil::CodePointLength(const char*)

namespace bnet
{

enum BNetError
{
};

namespace _impl
{

class AsyncOperation
{
};

class SharedMutex;

template <class TOperation, class TError>
class Observable;

template <class TObservable>
class Observer
{
public:
    ~Observer() { Release(); }
    void Release();

private:
    TObservable*   m_observable;
    BNetError      m_terminationState;
    SharedMutex*   m_mutex;
};

template <class TChar>
class StdAllocator
{
};

namespace _detail
{

template <class TChar, int Capacity, int UnknownA, int UnknownB, class TAllocator>
class FixedString
{
public:
    class FakeVector
    {
    };

    FixedString() : m_length(0) { m_buffer[0] = '\0'; }
    void append(const char* apText) { Append(apText, FUN_14259b740(apText)); }

private:
    void Append(const char* apText, uint64_t auLength);

public:
    FakeVector m_dynamicBuffer;
    uint64_t   m_length;
    char       m_buffer[Capacity];
};

} // namespace _detail
} // namespace _impl

typedef _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > AsyncOperationProxy;

class SessionAuthResult
{
public:
    ~SessionAuthResult() { FUN_1425ff040(); }
    void FUN_1425ff040(); // bnet::SessionAuthResult::~SessionAuthResult

    uint8_t unknown000[0xa28];
};

class HttpResponseInfo
{
public:
    uint8_t unknown000[0x430];
};

class BaseCallback
{
public:
    virtual ~BaseCallback() {}

    uint8_t unknown008[0x10];
};

template <class TResult, class TInfo>
class Callback : public BaseCallback
{
public:
    ~Callback() {}

    TResult m_result;
    TInfo   m_responseInfo;
};

template <class TCallback, class TLambda>
class CallbackWrapper : public TCallback
{
public:
    TLambda m_lambda;
};

class BNetErrorResult
{
public:
    uint64_t m_errorCode;
    _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > m_message;
};

class OnInternalError
{
public:
    void FUN_142645d70(const BNetErrorResult& arResult) const; // bnet::OnInternalError::operator()(const bnet::BNetErrorResult&) const

    void* unknown000;
};

class InternalUser
{
public:
    uint8_t unknown000[0x590];
    uint64_t m_sessionId;
    uint8_t unknown598[0x7d8];
    std::chrono::time_point<std::chrono::system_clock> m_expiryTime;
};

class UserProcessor
{
public:
    class SessionProcessor
    {
    public:
        void OnPump(UserProcessor& arUserProcessor, InternalUser& arInternalUser, std::chrono::time_point<std::chrono::system_clock> aNow);

        std::chrono::time_point<std::chrono::system_clock> m_nextRefreshTime;
        bool m_errorReported;
    };

    uint8_t unknown000[0x1a8];
    OnInternalError m_onInternalError;
    union
    {
        uint32_t m_flags;
        struct
        {
            uint8_t m_refreshInProgress;
            uint8_t unknown001[3];
        } m_refreshBits;
    };
};

} // namespace bnet

extern const char DAT_143058d48[]; // "Session was expired before it could refresh"

class lambda_588386b9a62f46a0d077492bf9f69e10
{
public:
    lambda_588386b9a62f46a0d077492bf9f69e10(bnet::UserProcessor::SessionProcessor* aSessionProcessor, bnet::UserProcessor* aUserProcessor, bnet::InternalUser* aInternalUser) : sessionProcessor(aSessionProcessor), userProcessor(aUserProcessor), internalUser(aInternalUser) {}

    bnet::UserProcessor::SessionProcessor* sessionProcessor;
    bnet::UserProcessor*                   userProcessor;
    bnet::InternalUser*                    internalUser;
};

bnet::CallbackWrapper<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, lambda_588386b9a62f46a0d077492bf9f69e10> FUN_142649d60(const lambda_588386b9a62f46a0d077492bf9f69e10& arLambda); // bnet::MakeCallback<...>(const lambda&)

bnet::AsyncOperationProxy FUN_14264c430(const bnet::InternalUser& arInternalUser, const bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>& arCallback); // bnet::Session::Refresh(const bnet::InternalUser&, const bnet::Callback<...>&)

// src: PDB 1.10.155 0x14264a9e0
void bnet::UserProcessor::SessionProcessor::OnPump(UserProcessor& arUserProcessor, InternalUser& arInternalUser, std::chrono::time_point<std::chrono::system_clock> aNow)
{
    if (arInternalUser.m_sessionId <= 0)
        return;
    if (m_errorReported)
        return;
    if (m_nextRefreshTime == std::chrono::time_point<std::chrono::system_clock>())
    {
        if (arInternalUser.m_expiryTime < aNow)
        {
            BNetErrorResult errorResult = { 0x2000000000004ULL };
            errorResult.m_message.append(DAT_143058d48);
            arUserProcessor.m_onInternalError.FUN_142645d70(errorResult);
            m_errorReported = true;
        }
        else
        {
            m_nextRefreshTime = arInternalUser.m_expiryTime;
        }
    }
    if (m_errorReported)
        return;
    if ((arUserProcessor.m_refreshBits.m_refreshInProgress & 1) != 0)
        return;
    if (aNow < m_nextRefreshTime)
        return;
    arUserProcessor.m_flags |= 1;
    FUN_14264c430(arInternalUser, FUN_142649d60(lambda_588386b9a62f46a0d077492bf9f69e10(this, &arUserProcessor, &arInternalUser)));
}
}   // namespace f4m_14264a9e0

// @f4 0x14264ad50
namespace f4m_14264ad50 {
// No symbol or RTTI names this function or its callees: the types below are reasoned from the code, and their names
// and field names are guesses.

extern "C" void (*DAT_1465a34c0)(void* apMemory);   // frees memory

// A string with inline storage (FUN_1426b9870 returns pInline while the string is empty); returned by value from
// FUN_1426b96e0 and freed when its data is set.
struct String_1426b96e0
{
    ~String_1426b96e0() throw()
    {
        if (pData)
            DAT_1465a34c0(pData);
    }

    void* pData;          // +00
    void* pLast;          // +08
    void* pEnd;           // +10
    uint64_t uiField18;   // +18 meaning unknown
    char pInline[0x30];   // +20 inline storage
};

String_1426b96e0 FUN_1426b96e0();
void* FUN_1426b9870(const String_1426b96e0& arString);

// Three pointers of a growable array: first, last and end of storage.
struct Array_14264ad50
{
    Array_14264ad50() : pFirst(0), pLast(0), pEnd(0) {}
    ~Array_14264ad50();   // frees the storage; runs if FUN_1425ab7e0 throws

    void* pFirst;   // +00
    void* pLast;    // +08
    void* pEnd;     // +10
};

struct Result_14264ad50;
void FUN_1425ab7e0(Result_14264ad50* apResult, void* apData);

struct Result_14264ad50
{
    Result_14264ad50(void* apData) : uiField18(0), bField20(false)
    {
        kArray.pLast = kArray.pFirst;
        FUN_1425ab7e0(this, apData);
    }

    Array_14264ad50 kArray;   // +00
    uint64_t uiField18;       // +18 meaning unknown
    bool bField20;            // +20 meaning unknown
};

Result_14264ad50 FUN_14264ad50()
{
    return Result_14264ad50(FUN_1426b9870(FUN_1426b96e0()));
}
}   // namespace f4m_14264ad50

// @f4 0x14264af60
namespace f4m_14264af60 {
namespace CryptLibrary {
struct DeflateStream {
  void *nextIn;
  unsigned availIn, totalIn;
  void *nextOut;
  unsigned availOut;
};
struct CompressorStream {
  void *input;
  size_t inputSize;
  unsigned char *output;
  size_t outputSize;
  bool ownsOutput;
  int level, windowBits;
  DeflateStream *state;
};
enum ECompressorErrorCode {
  Success,
  InvalidInput,
  OutOfMemory = 3,
  CompressionFailed
};
class Compressor {
public:
  static ECompressorErrorCode Compress(CompressorStream &stream);
};
} // namespace CryptLibrary
namespace CryptLibrary {
namespace DAT_1425fb910 {
class Base {
public:
  void *data;
  size_t size;
  Base();
};
} // namespace DAT_1425fb910
namespace DAT_1425fb960 {
class Derived : public DAT_1425fb910::Base {
public:
  using DAT_1425fb910::Base::Base;
  ~Derived();
};
} // namespace DAT_1425fb960
typedef DAT_1425fb960::Derived ScopedBuffer;
} // namespace CryptLibrary
using namespace CryptLibrary;
extern ECompressorErrorCode FUN_14264b700(CompressorStream *);
extern int FUN_141b64ae0(DeflateStream *, int);
extern bool FUN_1425fb9a0(ScopedBuffer *, size_t);
extern void *FUN_1425fba00(ScopedBuffer *);
extern size_t FUN_1425fbae0(ScopedBuffer *);
extern void FUN_1426426e0(const char *, ...);
extern void *(*DAT_1466a3990)(size_t);
extern void (*DAT_1466a3998)(void *);
extern int DAT_1438b909c, DAT_1438b90a0, DAT_1438b90a4;
extern char DAT_143058f00[], DAT_143058ee0[], DAT_143058eb8[], DAT_143058fe0;
extern wchar_t DAT_143058f38[], DAT_143058f80[];
// src: PDB 1.10.155
ECompressorErrorCode Compressor::Compress(CompressorStream &stream) {
  if (!stream.input || !stream.inputSize)
    return InvalidInput;
  DeflateStream *state = stream.state;
  stream.level =
      stream.level == -1 ? -1 : std::max(0, std::min(9, stream.level));
  stream.windowBits =
      stream.windowBits == -1
          ? DAT_1438b90a4
          : std::max(DAT_1438b909c, std::min(DAT_1438b90a0, stream.windowBits));
  ECompressorErrorCode result = FUN_14264b700(&stream);
  if (result != Success)
    return result;
  const unsigned capacity = 32 * 1024 * 1024;
  state->nextIn = stream.input;
  state->availIn = static_cast<unsigned>(stream.inputSize);
  state->availOut = capacity;
  void *output = DAT_1466a3990(capacity);
  if (!output) {
    FUN_1426426e0(DAT_143058f00, DAT_143058ee0, 245, DAT_143058eb8, capacity);
    return OutOfMemory;
  }
  stream.outputSize = 0;
  ScopedBuffer chunks[10];
  unsigned count = 0;
  do {
    state->availOut = capacity;
    state->nextOut = output;
    unsigned int status = FUN_141b64ae0(state, 4);
    if (status != 0 && status != 1 && status != -5)
      return CompressionFailed;
    {
      auto t1 = state->availOut;
      unsigned size = capacity - t1;
      stream.outputSize += size;
      if (count >= 10) {
        _wassert(DAT_143058f80, DAT_143058f38, 269);
        return CompressionFailed;
      }
      if (!FUN_1425fb9a0(&chunks[count], size))
        return OutOfMemory;
      memcpy_s(FUN_1425fba00(&chunks[count]), size, output, size);
    }
    ++count;
  } while (!state->availOut);
  stream.output =
      static_cast<unsigned char *>(DAT_1466a3990(stream.outputSize));
  stream.ownsOutput = true;
  if (stream.output) {
    size_t offset = 0;
    for (size_t i = 0; i < count; i += 1) {
      ScopedBuffer &chunk = chunks[i];
      memcpy_s(stream.output + offset, FUN_1425fbae0(&chunk),
               FUN_1425fba00(&chunk), FUN_1425fbae0(&chunk));
      offset += FUN_1425fbae0(&chunk);
    }
    FUN_1426426e0((&DAT_143058fe0), stream.inputSize, offset,
                  (1.0f - static_cast<float>(offset) / stream.inputSize) *
                      100.0f);
    DAT_1466a3998(output);
  } else
    return OutOfMemory;
  return Success;
}
}   // namespace f4m_14264af60
