#include "f4_common.h"
#include "BSTArray.h"

#include <chrono>
#include <functional>
#include <utility>

extern "C" __declspec(dllimport) __declspec(nothrow) void DAT_1465a34c0(void* allocation);
extern "C" __declspec(dllimport) __declspec(nothrow) void DAT_142c176f8(void* container);
extern const char DAT_1430485e0[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager
{
public:
    void* Allocate(uint64_t size, unsigned int alignment, bool aligned);

    static void Initialize();

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern char DAT_1438cc980[];

inline void MemoryManager::Initialize()
{
    UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
}

namespace BSPlatform { class BSCreationClubManager; }
namespace bnet { class AsyncOperationProxy; }
void FUN_1425ada40(bnet::AsyncOperationProxy*, bnet::AsyncOperationProxy&&);

// src: RTTI
namespace bnet_std
{
    struct void_t;
}

// src: RTTI
namespace bnet
{
    enum BNetError : int
    {
        kNoResult = -1
    };

    class Session;
    class HttpResponseInfo;

    namespace _impl
    {
        template <class Element>
        class StdAllocator;

        namespace _detail
        {
            template <class Char, int Capacity, bool NullTerminated, bool AllowOverflow, class Allocator>
            class FixedString
            {
            public:
                FixedString(FixedString&& other);
                __declspec(nothrow) ~FixedString()
                {
                    if (first)
                    {
                        DAT_142c176f8(this);
                        DAT_1465a34c0(first);
                        first = nullptr;
                        last = nullptr;
                        capacityEnd = nullptr;
                    }
                }

            private:
                Char* first;
                Char* last;
                Char* capacityEnd;
                size_t length;
                Char text[Capacity];
            };
        }

        template <int Capacity, bool NullTerminated, bool AllowOverflow, class Allocator>
        class FixedString : public _detail::FixedString<char, Capacity, NullTerminated, AllowOverflow, Allocator>
        {
        };

        class AsyncOperation;
        template <class Operation, class Result>
        class Observable;

        template <class Source>
        class Observer
        {
        public:
            void Release();

        private:
            Source* observable;
            Observer* previous;
            Observer* next;
        };
    }

    typedef _impl::FixedString<1024, true, true, _impl::StdAllocator<char> > AuthPayload;

    template <class T>
    class UniquePtr;

    // src: RTTI for the external authentication dispatch tables
    typedef void (*AuthDispatchEntry)();
    extern const AuthDispatchEntry DAT_143045aa8[];
    extern const AuthDispatchEntry DAT_143045ac0[];

    struct ExternalAuthInfo
    {
        enum Type { kSteam = 2 };

        ExternalAuthInfo(Type provider, AuthPayload&& data)
            : dispatch(DAT_143045aa8), type(provider), payload(std::move(data))
        {
        }

        ~ExternalAuthInfo() { dispatch = DAT_143045aa8; }

    protected:
        const AuthDispatchEntry* dispatch;

    private:
        Type type;
        _impl::_detail::FixedString<char, 1024, true, true, _impl::StdAllocator<char> > payload;
    };

    struct SteamExternalAuthInfo : ExternalAuthInfo
    {
        explicit SteamExternalAuthInfo(AuthPayload&& payload)
            : ExternalAuthInfo(kSteam, std::move(payload))
        {
        }

        void BindSteamOperations() { dispatch = DAT_143045ac0; }

    private:
        friend class BSPlatform::BSCreationClubManager;
        static AuthPayload SetPayload(const unsigned char* ticket, uint64_t size);
    };

    class AsyncOperationProxy
    {
    public:
        AsyncOperationProxy(AsyncOperationProxy&& other)
        {
            FUN_1425ada40(this, std::move(other));
        }
        ~AsyncOperationProxy() { observer.Release(); }
        uint64_t GetRequestId() const { return requestId; }

    private:
        _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > observer;
        uint64_t requestId;
    };

    // src: reasoned names for callback state and inline response storage
    class BaseCallback
    {
    public:
        BaseCallback() : requestId(uint64_t(-1)), cancelled(false), context(nullptr) {}
        virtual ~BaseCallback() {}

    private:
        uint64_t requestId;
        bool cancelled;
        void* context;
    };

    class ResponseText
    {
    public:
        ResponseText() : length(0) { text[0] = '\0'; }

    private:
        size_t length;
        char text[512];
    };

    template <class Result, class Response>
    class Callback : public BaseCallback
    {
    public:
        typedef Result Value;
        typedef Response ResponseInfo;

        Callback() : error(kNoResult), httpStatus(-1) {}

    private:
        BNetError error;
        int httpStatus;
        uint64_t responseSize;
        ResponseText responseBody;
        uint64_t headerSize;
        ResponseText responseHeaders;
    };

    template <class CallbackType, class Target>
    class CallbackBind : public CallbackType
    {
    public:
        typedef void (Target::*Handler)(uint64_t, typename CallbackType::Value&&,
                                        BNetError, const typename CallbackType::ResponseInfo&);

        CallbackBind(Target* target, Handler handler) : object(target), method(handler) {}
        virtual void Call();
        virtual UniquePtr<CallbackType> Clone() const;
        virtual UniquePtr<CallbackType> MakePtr();

    private:
        Target* object;
        Handler method;
    };
}

bnet::AsyncOperationProxy FUN_1426128e0(
    bnet::Session&, const bnet::ExternalAuthInfo&,
    const bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>&);

namespace BSPlatform { enum BNetResult : int; }

// src: PC_PDB_2019 0x142599090
// Bind the callback move to the engine's implementation of the same operation.
namespace std
{
    typedef _Func_class<void, BSPlatform::BNetResult, uint64_t,
                        _Nil, _Nil, _Nil, _Nil, _Nil> EntitlementFunctionBase;

    void FUN_142599090(EntitlementFunctionBase*, EntitlementFunctionBase&&);

    template <>
    inline void EntitlementFunctionBase::_Resetm(EntitlementFunctionBase&& other)
    {
        FUN_142599090(this, std::move(other));
    }
}

// src: PC_PDB_2019 0x1425c5000
namespace BSPlatform
{
    enum BNetResult : int;
    typedef std::function<void(BNetResult, uint64_t)> EntitlementCallback;

    class BSAsyncRequestBase;
    class BSCreationClubManager;

    // src: reasoned names for platform and account state
    class BSBethesdaPlatform
    {
        friend class BSCreationClubManager;

    public:
        virtual ~BSBethesdaPlatform();

    private:
        bool AddRequest(uint64_t requestId, BSAsyncRequestBase* request);

        bool initialized;
        bool shuttingDown;
        bool online;
    };

    class BSBNetAccountManager
    {
    public:
        bool IsLoggedIn(bool requireSession) const;

        BSBethesdaPlatform* platform;
        void* account;
        bnet::Session& GetSession() const { return *session; }

    private:
        bnet::Session* session;
    };

    class BSBNetLogger
    {
    public:
        static void SubmitRequestForLogging(uint64_t requestId, const char* operation);
    };

    class BSAsyncRequestBase
    {
    public:
        static void* operator new(size_t size) throw()
        {
            return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(size, 0, false);
        }
        static void operator delete(void* memory);

        explicit BSAsyncRequestBase(bnet::AsyncOperationProxy&& proxy)
            : operation(std::move(proxy)), startedAt(0), state(0)
        {
            startedAt = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
        }

        virtual ~BSAsyncRequestBase();

    private:
        bnet::AsyncOperationProxy operation;
        int64_t startedAt;
        BSFixedString name;
        unsigned int state;
    };

    template <class Function>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        BSAsyncRequest(bnet::AsyncOperationProxy&& proxy, Function&& callback)
            : BSAsyncRequestBase(std::move(proxy)), onComplete(std::move(callback))
        {
        }

    private:
        Function onComplete;
    };

    class BSCreationClubManager
    {
    public:
        uint64_t RefreshSteamEntitlementsAsync(unsigned char* apAppTicket, uint64_t auiTicketSize,
                                               EntitlementCallback aCallback);

    private:
        void OnRefreshFirstPartyEntitlements(uint64_t, bnet_std::void_t&&,
                                             bnet::BNetError, const bnet::HttpResponseInfo&);

        BSBethesdaPlatform* pParent;
        BSBNetAccountManager* pAccountManager;
        BSTArrayHeapAllocator cachedCategoriesAllocator;
        BSTArrayBase cachedCategoriesCount;
    };
}

// src: PC_PDB_2019 0x1425c5000
uint64_t BSPlatform::BSCreationClubManager::RefreshSteamEntitlementsAsync(
    unsigned char* apAppTicket, uint64_t auiTicketSize, EntitlementCallback aCallback)
{
    uint64_t requestId = uint64_t(-1);
    if (pParent && pParent->online && pAccountManager && pAccountManager->IsLoggedIn(true))
    {
        bnet::SteamExternalAuthInfo authInfo(
            bnet::SteamExternalAuthInfo::SetPayload(apAppTicket, auiTicketSize));
        authInfo.BindSteamOperations();
        typedef bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> RefreshCallback;
        bnet::AsyncOperationProxy asyncProxy = FUN_1426128e0(
            pAccountManager->GetSession(), authInfo,
            bnet::CallbackBind<RefreshCallback, BSCreationClubManager>(
                this, &BSCreationClubManager::OnRefreshFirstPartyEntitlements));

        requestId = asyncProxy.GetRequestId();
        if (requestId != uint64_t(-1))
        {
            if (DAT_1438cce00 != 2)
                MemoryManager::Initialize();

            BSAsyncRequestBase* request = new BSAsyncRequest<EntitlementCallback>(
                std::move(asyncProxy), std::move(aCallback));
            pParent->AddRequest(requestId, request);
            BSBNetLogger::SubmitRequestForLogging(requestId, DAT_1430485e0);
        }
    }
    return requestId;
}
