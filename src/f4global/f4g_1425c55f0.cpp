#include "f4_common.h"
#include "BSTArray.h"

#include <emmintrin.h>
#include <functional>
#include <utility>

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray;

class BSFixedString { // src: RTTI
public:
    BSFixedString();

private:
    const char* data;
};

namespace BSPlatform {
class BSCreationClubManager;
}

class MemoryManager { // src: RTTI
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    friend class BSPlatform::BSCreationClubManager;
    static void UpdateInitState(char*, unsigned*);

};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void (*DAT_1465a34c0)(void*);
extern void (*DAT_142c176f8)(void*); // src: PC_PDB_2019 std::_Container_base0::_Orphan_all
extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();

namespace bnet {

enum Platform : int;
enum BNetError : int;
class UgcPagedContentListResult;
struct UgcType {
    enum Sort : int;
    enum Order : int;
};

const char* PlatformEnumToString(Platform platform); // src: PC_PDB_2019 0x142596fb0

namespace _impl {

template <class T>
class StdAllocator;

class AsyncOperation;
template <class Operation, class Error>
class Observable;

template <class Subject>
class Observer { // src: PC_PDB_2019 0x142597100
public:
    void Release();

private:
    Subject* subject;
    void* observerState;
    void* releaseState;
};

namespace _detail {

template <class Char, int Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString : private std::_Container_base0 { // src: PC_PDB_2019 0x1425942c0
public:
    void Clear()
    {
        size = 0;
        buffer[0] = 0;
        DAT_142c176f8(this);
        last = first;
    }

    void operator+=(const Char* text) { Append(text); }

private:
    void Append(const Char* text);

    Char* first;
    Char* last;
    Char* end;
    size_t size;
    Char buffer[Capacity];
};

} // namespace _detail

template <int Capacity>
class InlineString { // src: reasoned name for inline response text
public:
    InlineString() : size(0) { text[0] = '\0'; }

private:
    size_t size;
    char text[Capacity];
};

} // namespace _impl

namespace detail {

template <class T>
class Optional { // src: PC_PDB_2019 0x142596590
public:
    void Set(T value)
    {
        if (engaged) {
            GetRefData() = value;
        } else {
            data = value;
            engaged = true;
        }
    }

private:
    T& GetRefData();

    T data;
    bool engaged;
};

} // namespace detail

namespace _detail {

typedef _impl::_detail::FixedString<char, 10, true, true, _impl::StdAllocator<char>> PlatformName;
typedef _impl::_detail::FixedString<char, 128, true, true, _impl::StdAllocator<char>> CurrencyId;

class UgcFilterInfo { // src: PC_PDB_2019 0x14258fee0
protected:
    ~UgcFilterInfo();

public:
    UgcFilterInfo();

    // The SDK constructor and destructor manage the filter criteria.
    std::aligned_storage<0x1180, 8>::type criteria;
    PlatformName platform;
    CurrencyId currency;
    detail::Optional<bool> purchasedOnly;
};

} // namespace _detail

class BrowsePlatformVector { // src: reasoned name for the dynamic platform storage
protected:
    BrowsePlatformVector()
    {
        storage.first = nullptr;
        const __m128i emptyRange = _mm_setzero_si128();
        memcpy(&storage.range, &emptyRange, sizeof(storage.range));
    }

    ~BrowsePlatformVector()
    {
        if (storage.first) {
            DAT_142c176f8(this);
            DAT_1465a34c0(storage.first);
            storage.first = nullptr;
            const __m128i emptyRange = _mm_set1_epi32(0);
            memcpy(&storage.range, &emptyRange, sizeof(storage.range));
        }
    }

    void Clear()
    {
        DAT_142c176f8(this);
        storage.range.last = storage.first;
    }

private:
    struct Storage {
        Platform* first;
        struct Range {
            Platform* last;
            Platform* end;
        };
        Range range;
    };
    Storage storage;
};

class BrowsePlatforms : private BrowsePlatformVector { // src: reasoned name for the browse platform list
public:
    BrowsePlatforms() : inlineCount(0), usingInlineStorage(false) { Clear(); }

private:
    size_t inlineCount;
    bool usingInlineStorage;
    Platform inlinePlatforms[10];
};

class UgcBrowseInfo : public _detail::UgcFilterInfo { // src: PC_PDB_2019 0x14258fc40
public:
    __forceinline UgcBrowseInfo(UgcType::Sort aSort, UgcType::Order aOrder, int aPage, int aCount)
    {
        sort = aSort;
        order = aOrder;
        page = aPage;
        count = aCount;
    }

    BrowsePlatforms platforms;
    uint64_t offset;
    uint64_t limit;
    UgcType::Sort sort;
    UgcType::Order order;
    int page;
    int count;
};

class AsyncOperationProxy : public _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError>> {
public:
    AsyncOperationProxy(AsyncOperationProxy&& other);
    ~AsyncOperationProxy() { Release(); }

    uint64_t requestId;
};

template <class T>
class UniquePtr { // src: RTTI
public:
    UniquePtr() : pointer(nullptr), deleter(nullptr) {}

    ~UniquePtr()
    {
        if (deleter) {
            deleter(pointer);
        }
        pointer = nullptr;
    }

private:
    T* pointer;
    void (*deleter)(T*);
};

class HttpResponseInfo { // src: RTTI
public:
    HttpResponseInfo() : responseSize(0), statusCode(-1), errorCode(-1) {}

private:
    size_t responseSize;
    int statusCode;
    int errorCode;
    size_t responseTime;
    _impl::InlineString<513> responseHeaders;
    _impl::InlineString<512> responseBody;
};

class BaseCallback { // src: RTTI
public:
    BaseCallback() : requestId(uint64_t(-1)), completed(false) {}
    virtual ~BaseCallback() {}
    virtual void Call() = 0;
    virtual UniquePtr<BaseCallback> BaseClone() const = 0;

private:
    uint64_t requestId;
    bool completed;
};

template <class Result, class Info>
class Callback : public BaseCallback { // src: RTTI
public:
    virtual ~Callback() {}
    virtual UniquePtr<BaseCallback> BaseClone() const;

private:
    Result result;
    Info response;
};

template <class CallbackType, class Object>
class CallbackBind : public CallbackType { // src: RTTI
public:
    typedef void (Object::*Method)(uint64_t, UniquePtr<UgcPagedContentListResult>&&, BNetError,
                                  const HttpResponseInfo&);

    CallbackBind(Object* object, Method method) : object(object), method(method) {}
    virtual void Call();

private:
    Object* object;
    Method method;
};

typedef Callback<UniquePtr<UgcPagedContentListResult>, HttpResponseInfo> UgcListCallback;

} // namespace bnet

namespace BSPlatform {

enum BNetResult : int;
class BSCreation;
class BSCreationClubManager;
class BSAsyncRequestBase;
typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation>&)> PurchasedCreationsCallback;

class BSSearchParams { // src: PC_PDB_2019 0x1425c55f0
public:
    enum SearchOrder : int;

    int iPage;
    int iCount;
    SearchOrder eSearchOrder;
};

class BSBethesdaPlatform { // src: PC_PDB_2019 0x142576fb0
public:
    void* platformServices;
    bool signedIn;
    bool connected;
    bool initialized;

private:
    friend class BSCreationClubManager;
    bool AddRequest(uint64_t requestId, BSAsyncRequestBase* request);
};

class BSBNetAccountManager { // src: PC_PDB_2019 0x1425b28d0
public:
    bool IsLoggedIn(bool requireOnline) const;

    BSBethesdaPlatform* platform;
    void* account;
    void* GetUgc() const { return ugc; }
    void* ugc;
};

class BSBNetLogger { // src: PC_PDB_2019 0x1425c31e0
public:
    static void SubmitRequestForLogging(uint64_t requestId, const char* operation);
};

bnet::UgcType::Sort GetBDKSortType(BSSearchParams::SearchOrder order); // src: PC_PDB_2019 0x14259beb0
bnet::UgcType::Order GetBDKSortOrder(BSSearchParams::SearchOrder order); // src: PC_PDB_2019 0x14259bf80

} // namespace BSPlatform

void FUN_1425ada40(bnet::AsyncOperationProxy* destination, bnet::AsyncOperationProxy& source);
bnet::Platform FUN_1425de000();
const char* FUN_14259f540();
bnet::AsyncOperationProxy FUN_1425e4ad0(void* ugc, const bnet::UgcBrowseInfo& browseInfo,
                                       const bnet::UgcListCallback& callback);

typedef std::_Func_class<void, BSPlatform::BNetResult, uint64_t,
                        const BSTArray<BSPlatform::BSCreation>&> PurchasedCreationsFunctionBase;

void FUN_1425d8b30(PurchasedCreationsFunctionBase* destination, PurchasedCreationsFunctionBase&& source);

namespace std {

// src: PC_PDB_2019 0x1425d8b30
template <>
inline void PurchasedCreationsFunctionBase::_Resetm(PurchasedCreationsFunctionBase&& source)
{
    FUN_1425d8b30(this, std::move(source));
}

} // namespace std

namespace bnet {

inline AsyncOperationProxy::AsyncOperationProxy(AsyncOperationProxy&& other)
{
    FUN_1425ada40(this, other);
}

} // namespace bnet

namespace BSPlatform {

class BSAsyncRequestBase { // src: PC_PDB_2019 0x14258fb70
public:
    static void* operator new(size_t size) throw()
    {
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(size, 0, false);
    }

    static void operator delete(void* memory);

    BSAsyncRequestBase(bnet::AsyncOperationProxy&& proxy)
        : proxy(std::move(proxy)), startTime(0), state(0)
    {
        startTime = _Xtime_get_ticks() / 10000;
    }

    virtual ~BSAsyncRequestBase();

private:
    bnet::AsyncOperationProxy proxy;
    int64_t startTime;
    BSFixedString name;
    int state;
};

template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase { // src: RTTI
public:
    BSAsyncRequest(bnet::AsyncOperationProxy&& proxy, Callback&& callback)
        : BSAsyncRequestBase(std::move(proxy)), callback(std::move(callback))
    {
    }

    virtual ~BSAsyncRequest();

private:
    Callback callback;
};

class BSCreationClubManager { // src: PC_PDB_2019 0x1425c55f0
public:
    uint64_t GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams,
                                           PurchasedCreationsCallback aCallback);

private:
    void OnGetPurchasedCreationsList(uint64_t requestId,
                                     bnet::UniquePtr<bnet::UgcPagedContentListResult>&& result,
                                     bnet::BNetError error, const bnet::HttpResponseInfo& response);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

// src: PC_PDB_2019 0x1425c55f0
uint64_t BSCreationClubManager::GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams,
                                                              PurchasedCreationsCallback aCallback)
{
    uint64_t requestId = uint64_t(-1);
    if (pParent && pParent->initialized && pAccountManager && pAccountManager->IsLoggedIn(true)) {
        const int count = arSearchParams.iCount;
        const int page = arSearchParams.iPage;
        const BSSearchParams::SearchOrder searchOrder = arSearchParams.eSearchOrder;
        const bnet::UgcType::Order order = GetBDKSortOrder(searchOrder);
        const bnet::UgcType::Sort sort = GetBDKSortType(searchOrder);
        bnet::UgcBrowseInfo browseInfo(sort, order, page, count);
        const char* platformName = bnet::PlatformEnumToString(FUN_1425de000());
        browseInfo.platform.Clear();
        browseInfo.platform += platformName;
        const char* currencyId = FUN_14259f540();
        browseInfo.currency.Clear();
        browseInfo.currency += currencyId;
        browseInfo.purchasedOnly.Set(true);

        typedef bnet::CallbackBind<bnet::UgcListCallback, BSCreationClubManager> Callback;
        bnet::AsyncOperationProxy asyncProxy =
            FUN_1425e4ad0(pAccountManager->GetUgc(), browseInfo,
                          Callback(this, &BSCreationClubManager::OnGetPurchasedCreationsList));
        requestId = asyncProxy.requestId;
        if (requestId != uint64_t(-1)) {
            typedef BSAsyncRequest<PurchasedCreationsCallback> Request;
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            BSAsyncRequestBase* request = new Request(std::move(asyncProxy), std::move(aCallback));
            pParent->AddRequest(requestId, request);
            BSBNetLogger::SubmitRequestForLogging(requestId, "bnet::Ugc::ListSubscribed");
        }
    }
    return requestId;
}

} // namespace BSPlatform
