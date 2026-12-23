// src/f4staging/f4blk_1425b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"
#include <chrono>
#include <new>
#include <type_traits>

// @f4 0x1425b5190
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b5190 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_143045d28[];
extern void* DAT_14303b1e0[];
extern const char DAT_143045d98[];
}
extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_1425b6d20();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b5190;

struct AsyncOp_1425b5190 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b5190() {}
    AsyncOp_1425b5190(const AsyncOp_1425b5190& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425b5190() { FUN_142597100(this); }
};

struct CallbackSub_1425b5190 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425b5190() : m00(0), m08(0) {}
};

struct BaseCallback_1425b5190 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_1425b5190 s1;
    uint8_t pad40[0x200];
    CallbackSub_1425b5190 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_1425b5190()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_1425b5190() { vtbl = DAT_143038348; }
};

struct CallbackBind_1425b5190 : public BaseCallback_1425b5190 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b5190(void* obj, void (*handler)()) : BaseCallback_1425b5190() {
        vtbl = DAT_143045d28;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425b5190 {
    const char* pData;
    BSFixedString_1425b5190() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425b5190 {
    void* vtbl;
    AsyncOp_1425b5190 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b5190 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b5190(const AsyncOp_1425b5190& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b5190() {}
};

struct BSAsyncRequest_1425b5190 : public BSAsyncRequestBase_1425b5190 {
    Fn_1425b5190 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425b5190&& SetVtbl(Fn_1425b5190&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_1425b5190(const AsyncOp_1425b5190& arOp, Fn_1425b5190&& arCb)
        : BSAsyncRequestBase_1425b5190(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425b5190 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425b5190 CallbackBind_t;
typedef BSPlatform::Fn_1425b5190 Fn_t;
extern BSPlatform::AsyncOp_1425b5190 FUN_142603880(void* sess, const BSPlatform::BaseCallback_1425b5190& cb);

namespace BSPlatform {

struct BSBNetAccountManager {
    Platform_1425b5190* pPlatform;
    int32_t iEnv;
    uint32_t pad0c;
    void* pSession;
    uint64_t RequestCodeAsync(Fn_t aCallback);
};

// Submits RequestCodeAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425b5190
uint64_t BSBNetAccountManager::RequestCodeAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (FUN_1425b28d0(this, true)) {
        AsyncOp_1425b5190 op = FUN_142603880(pSession, CallbackBind_t(this, (void(*)())FUN_1425b6d20));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b5190* pReq = new BSAsyncRequest_1425b5190(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_143045d98);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b5190
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b5460
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b5460 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143045c38[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_143045db8[];
}

extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_1425b6df0();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_1425b5460;

struct AsyncOp_1425b5460 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b5460() {}
    AsyncOp_1425b5460(const AsyncOp_1425b5460& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425b5460() { FUN_142597100(this); }
};

struct CallbackSub_1425b5460 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425b5460() : m00(0), m08(0) {}
};

struct BaseCallback_1425b5460 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_1425b5460 s1;
    uint8_t pad40[0x200];
    CallbackSub_1425b5460 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_1425b5460()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_1425b5460() { vtbl = DAT_143038348; }
};

struct CallbackBind_1425b5460 : public BaseCallback_1425b5460 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b5460(void* obj, void (*handler)()) : BaseCallback_1425b5460() {
        vtbl = DAT_143045c38; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_1425b5460 {
    const char* pData;
    BSFixedString_1425b5460() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425b5460 {
    void* vtbl;
    AsyncOp_1425b5460 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b5460 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b5460(const AsyncOp_1425b5460& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b5460() {}
};

struct BSAsyncRequest_1425b5460 : public BSAsyncRequestBase_1425b5460 {
    Func_1425b5460 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_1425b5460&& SetVtbl(Func_1425b5460&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_1425b5460(const AsyncOp_1425b5460& arOp, Func_1425b5460&& arCb)
        : BSAsyncRequestBase_1425b5460(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Manager_1425b5460 {
    void* pPlatform;
    uint64_t pad08;
    void* pSession;
    uint64_t SubmitAsync(const char* apStr, Func_1425b5460 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_1425b5460 FUN_142605b30(void* session, const char* apStr, const BSPlatform::BaseCallback_1425b5460& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x1425b5460
uint64_t Manager_1425b5460::SubmitAsync(const char* apStr, Func_1425b5460 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (FUN_1425b28d0(this, true) && apStr && *apStr) {
        AsyncOp_1425b5460 op = FUN_142605b30(pSession, apStr, CallbackBind_1425b5460(this, FUN_1425b6df0));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b5460* pReq = new BSAsyncRequest_1425b5460(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_143045db8);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b5460
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b57b0
namespace f4m_1425b57b0 {
template <class T, class Allocator>
class BSTArray;

extern const char DAT_143045e50[];
extern const char DAT_142c4bb83;
extern void (*DAT_1465a34c0)(void*);
// src: import for std::_Container_base0::_Orphan_all
extern "C" __declspec(dllimport) void DAT_142c176f8(void* container);

size_t FUN_14259b740(const char* text);
unsigned FUN_1425ac5f0(const char* language);
unsigned FUN_1425acda0(const char* country);

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* c_str() const { return data ? data : &DAT_142c4bb83; }

    const char* data;
};

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void* Allocate(size_t size, unsigned alignment, bool aligned);
    void Deallocate(void* block, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* fence);
};

extern char DAT_1438cc980;
extern unsigned DAT_1438cce00;

inline MemoryManager* MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
}

namespace bnet {
class LegalDocument;
class User;
// src: RTTI
enum BNetError : int;
class AsyncOperationProxy;

void FUN_1425ada40(AsyncOperationProxy* target, AsyncOperationProxy& source);
void FUN_142597100(AsyncOperationProxy* proxy);

namespace _impl {
template <class T>
class StdAllocator;
template <class T, int Capacity, bool CanGrow, class Allocator>
class FixedVector;

namespace _detail {
// src: reasoned ownership of the fixed string character range
template <class T>
class StringStorage {
protected:
    StringStorage() : first(nullptr), last(nullptr), limit(nullptr) {}

    ~StringStorage()
    {
        if (first) {
            DAT_142c176f8(this);
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }

    T* first;
    T* last;
    T* limit;
};

// src: PC_PDB_2019 0x1425bc390
template <class T, int BlockSize, bool CanGrow, bool NullTerminate, class Allocator>
class FixedString : private StringStorage<T> {
public:
    explicit FixedString(const T* text) : allocation(nullptr)
    {
        inlineBuffer[0] = 0;
        DAT_142c176f8(this);
        this->last = this->first;
        Append(text, FUN_14259b740(text));
    }

private:
    void Append(const T* text, size_t length);

    T* allocation;
    T inlineBuffer[BlockSize];
};
}

typedef _detail::FixedString<char, 32, true, true, StdAllocator<char>> LegalDocumentFilter;

// src: reasoned temporary owner for a filter constructed in place
class LegalDocumentFilterStorage {
public:
    explicit LegalDocumentFilterStorage(const char* text)
    {
        ::new (&storage) LegalDocumentFilter(text);
    }

    ~LegalDocumentFilterStorage() { Get().~LegalDocumentFilter(); }

    operator const LegalDocumentFilter&() const
    {
        return *reinterpret_cast<const LegalDocumentFilter*>(&storage);
    }

private:
    LegalDocumentFilter& Get() { return *reinterpret_cast<LegalDocumentFilter*>(&storage); }

    std::aligned_storage<sizeof(LegalDocumentFilter),
                         std::alignment_of<LegalDocumentFilter>::value>::type storage;
};
}

// src: RTTI
template <class T>
class UniquePtr {
public:
    UniquePtr() : object(nullptr), destroy(nullptr) {}

    ~UniquePtr()
    {
        if (destroy)
            destroy(object);
        object = nullptr;
    }

private:
    T* object;
    void (*destroy)(T*);
};

typedef UniquePtr<_impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument>>>
    LegalDocuments;

// src: reasoned layout for the two inline HTTP text fields
struct HttpText {
    HttpText() : length(0) { text[0] = '\0'; }

    size_t capacity;
    size_t length;
    char text[512];
};

// src: RTTI
class HttpResponseInfo {
public:
    HttpResponseInfo() : response(nullptr), error(static_cast<BNetError>(-1)), status(-1) {}

private:
    const char* response;
    BNetError error;
    int status;
    HttpText headers;
    HttpText body;
};

// src: RTTI
class BaseCallback {
public:
    BaseCallback() : requestId(UINT64_MAX), ready(false) {}
    virtual ~BaseCallback() {}
    virtual void Call() = 0;
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;

protected:
    uint64_t requestId;
    bool ready;
};

// src: RTTI
template <class Data, class Response>
class Callback : public BaseCallback {
public:
    Callback() {}
    virtual ~Callback() {}
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual UniquePtr<Callback> Clone() const = 0;
    virtual UniquePtr<Callback> MakePtr() = 0;

private:
    Data data;
    Response response;
};

// src: RTTI
template <class CallbackType, class Owner>
class CallbackBind : public CallbackType {
public:
    typedef void (Owner::*Handler)(uint64_t, LegalDocuments&&, BNetError, const HttpResponseInfo&);

    CallbackBind(Owner* owner, Handler handler) : owner(owner), handler(handler) {}
    virtual void Call();
    virtual UniquePtr<CallbackType> Clone() const;
    virtual UniquePtr<CallbackType> MakePtr();

private:
    Owner* owner;
    Handler handler;
};

typedef Callback<LegalDocuments, HttpResponseInfo> LegalDocumentsCallback;
void FUN_142600e00(AsyncOperationProxy* proxy, unsigned country,
                   const _impl::LegalDocumentFilter& filter, unsigned language,
                   bool downloadContent, const LegalDocumentsCallback& callback);

// src: PC_PDB_2019 0x1425917c0
class AsyncOperationProxy {
public:
    AsyncOperationProxy(bool downloadContent, const char* country, const char* language,
                        const LegalDocumentsCallback& callback,
                        const _impl::LegalDocumentFilter& filter)
    {
        FUN_142600e00(this, FUN_1425acda0(country), filter,
                      FUN_1425ac5f0(language), downloadContent, callback);
    }

    AsyncOperationProxy(AsyncOperationProxy&& other) { FUN_1425ada40(this, other); }
    ~AsyncOperationProxy() { FUN_142597100(this); }

    uint64_t GetRequestID() const { return requestId; }

private:
    void* observable;
    void* observer;
    void* subscription;
    uint64_t requestId;
};
}

namespace BSPlatform {
enum BNetResult : int;
class BSLegalDocument;
class BSAsyncRequestBase;

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&)>
    LegalDocumentsCallback;

// src: PC_PDB_2019 0x142576fb0
class BSBethesdaPlatform {
public:
    virtual ~BSBethesdaPlatform();

private:
    friend class BSBNetAccountManager;

    bool AddRequest(uint64_t requestId, BSAsyncRequestBase* request);

    // src: reasoned partial layout of the platform state and locale fields
    bool initialized;
    bool suspended;
    bool online;
    unsigned productId;
    void* platformState;
    void* accountManager;
    void* sessionManager;
    void* modsManager;
    void* creationClubManager;
    void* loggingManager;
    void* requestMap;
    void* requestsToCancel;
    void* requestsToComplete;
    void* eventQueue;
    void* taskQueue;
    void* platformConfiguration;
    void* titleConfiguration;
    void* languageConfiguration;
    BSFixedString languageCode;
    BSFixedString defaultLanguageCode;
    BSFixedString countryCode;
};

// src: PC_PDB_2019 0x1425c31e0
class BSBNetLogger {
public:
    static void SubmitRequestForLogging(uint64_t requestId, const char* name);
};

// src: PC_PDB_2019 0x14258fb70
class BSAsyncRequestBase {
public:
    explicit BSAsyncRequestBase(bnet::AsyncOperationProxy&& proxy)
        : operation(std::move(proxy)), startTime(0), progress(0)
    {
        startTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::system_clock::now().time_since_epoch())
                        .count();
    }

    virtual ~BSAsyncRequestBase();

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }

    static void operator delete(void* block)
    {
        MemoryManager::GetSingleton()->Deallocate(block, false);
    }

private:
    bnet::AsyncOperationProxy operation;
    int64_t startTime;
    BSFixedString name;
    unsigned progress;
};

typedef std::_Func_class<void, BNetResult, uint64_t,
                         const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&,
                         std::_Nil, std::_Nil, std::_Nil, std::_Nil>
    LegalDocumentsCallbackBase;

void FUN_1425c2250(LegalDocumentsCallbackBase* destination, LegalDocumentsCallback&& source);

// src: RTTI
template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& operation, Callback&& callback)
        : BSAsyncRequestBase(std::move(operation)), callbackStorage(std::move(callback))
    {}

    virtual ~BSAsyncRequest();

private:
    // src: reasoned storage for the callback moved by the request's callable implementation
    class CallbackStorage : private LegalDocumentsCallbackBase {
    public:
        explicit CallbackStorage(Callback&& callback)
        {
            FUN_1425c2250(this, std::move(callback));
        }
    };

    CallbackStorage callbackStorage;
};

// src: PC_PDB_2019 0x1425b57b0
class BSBNetAccountManager {
public:
    uint64_t GetLegalDocumentsListAsync(bool abDownloadContent, LegalDocumentsCallback aCallback);

private:
    void OnListLegalDocuments(uint64_t requestId, bnet::LegalDocuments&& documents,
                              bnet::BNetError error, const bnet::HttpResponseInfo& response);

    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

// src: PC_PDB_2019 0x1425b57b0
uint64_t BSBNetAccountManager::GetLegalDocumentsListAsync(bool abDownloadContent,
                                                         LegalDocumentsCallback aCallback)
{
    uint64_t requestId = UINT64_MAX;
    if (pParent && pParent->online) {
        bnet::AsyncOperationProxy asyncProxy(
            abDownloadContent,
            pParent->countryCode.c_str(),
            pParent->languageCode.c_str(),
            bnet::CallbackBind<bnet::LegalDocumentsCallback, BSBNetAccountManager>(
                this, &BSBNetAccountManager::OnListLegalDocuments),
            bnet::_impl::LegalDocumentFilterStorage(DAT_143045e50));
        requestId = asyncProxy.GetRequestID();
        if (requestId != UINT64_MAX) {
            BSAsyncRequestBase* request = new BSAsyncRequest<LegalDocumentsCallback>(
                std::move(asyncProxy), std::move(aCallback));
            pParent->AddRequest(requestId, request);
            BSBNetLogger::SubmitRequestForLogging(requestId, "bnet::Legal::ListLegalDocuments");
        }
    }
    return requestId;
}
}
}   // namespace f4m_1425b57b0

// @f4 0x1425b5f80
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b5f80 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143045c38[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_143045eb8[];
}

extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_1425b7160();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_1425b5f80;

struct AsyncOp_1425b5f80 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b5f80() {}
    AsyncOp_1425b5f80(const AsyncOp_1425b5f80& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425b5f80() { FUN_142597100(this); }
};

struct CallbackSub_1425b5f80 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425b5f80() : m00(0), m08(0) {}
};

struct BaseCallback_1425b5f80 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_1425b5f80 s1;
    uint8_t pad40[0x200];
    CallbackSub_1425b5f80 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_1425b5f80()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_1425b5f80() { vtbl = DAT_143038348; }
};

struct CallbackBind_1425b5f80 : public BaseCallback_1425b5f80 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b5f80(void* obj, void (*handler)()) : BaseCallback_1425b5f80() {
        vtbl = DAT_143045c38; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_1425b5f80 {
    const char* pData;
    BSFixedString_1425b5f80() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425b5f80 {
    void* vtbl;
    AsyncOp_1425b5f80 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b5f80 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b5f80(const AsyncOp_1425b5f80& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b5f80() {}
};

struct BSAsyncRequest_1425b5f80 : public BSAsyncRequestBase_1425b5f80 {
    Func_1425b5f80 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_1425b5f80&& SetVtbl(Func_1425b5f80&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_1425b5f80(const AsyncOp_1425b5f80& arOp, Func_1425b5f80&& arCb)
        : BSAsyncRequestBase_1425b5f80(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Manager_1425b5f80 {
    void* pPlatform;
    uint64_t pad08;
    void* pSession;
    uint64_t SubmitAsync(uint32_t auiVal, Func_1425b5f80 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_1425b5f80 FUN_142600c60(void* session, uint32_t auiVal, const BSPlatform::BaseCallback_1425b5f80& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x1425b5f80
uint64_t Manager_1425b5f80::SubmitAsync(uint32_t auiVal, Func_1425b5f80 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (FUN_1425b28d0(this, false)) {
        AsyncOp_1425b5f80 op = FUN_142600c60(pSession, auiVal, CallbackBind_1425b5f80(this, FUN_1425b7160));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b5f80* pReq = new BSAsyncRequest_1425b5f80(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_143045eb8);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b5f80
#pragma pop_macro("_VARIADIC_MAX")
