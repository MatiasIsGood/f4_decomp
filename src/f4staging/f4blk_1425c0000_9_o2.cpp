// src/f4staging/f4blk_1425c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <vector>
#include "BSTArray.h"

// @f4 0x1425c93c0
namespace f4m_1425c93c0 {
namespace bnet {


enum BNetError : __int64
{
    SystemInactive = 0x1LL,
    InvalidArgument = 0x2LL,
    Internal = 0x3LL,
    InternalJsonParserError = 0x4LL,
    InProgress = 0x6LL,
    IntegerOverflow = 0x7LL,
    CannotUseWithBeamAuth = 0x8LL,
    ResponseStatusParseError = 0x9LL,
    ResponseHeaderParseError = 0xALL
};

class HttpResponseInfo;

template <class T>
class UniquePtr
{
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

class UgcCategory
{
public:
    std::vector<char> vec;
    unsigned __int64 len;
    char inlineBuf[0x40];

    char const* c_str() const
    {
        return vec.capacity() ? vec.data() : inlineBuf;
    }
};

class UgcListCategoriesResult
{
public:
    std::vector<UgcCategory> vec;
    unsigned int count;
    unsigned int pad1c;
    UgcCategory inlineBuf[1];

    UgcCategory const* Begin() const
    {
        return vec.empty() ? inlineBuf : vec.data();
    }
};

}  

class DynamicMemoryManagementPol;

template <class T, int N, class Policy>
class BSStringT;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* data() { return (T*)this->QBuffer(); }
    template <class U>
    unsigned int Add(U val);
};

namespace BSPlatform {


enum BNetResult : __int32
{
    BNET_SUCCESS = 0x0,
    BNET_IN_PROGRESS = 0x1,
    BNET_INVALID_REQUEST_ID = 0x2,
    BNET_INVALID_ARGUMENT = 0x3,
    BNET_UNKNOWN_ERROR = 0x4,
    BNET_NOT_ENABLED = 0x5
};

typedef BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CategoryArray;


typedef std::function<void(BNetResult, unsigned __int64, CategoryArray const&)> BNetStringListCallback;


class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();
    unsigned char m_pad[0x38];
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequest();
    T callback;
};

class BSBethesdaPlatform;

class BSBNetAccountManager;

class BSCreationClubManager
{
public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    CategoryArray CachedCategories;

private:
    void OnGetCategoriesList(unsigned __int64 aOperationId,
        bnet::UniquePtr<bnet::UgcListCategoriesResult>&& aupResult,
        bnet::BNetError aeErrorCode, bnet::HttpResponseInfo const& arHttpResponseInfo);
};

}  

extern unsigned char DAT_1438adda0[];
extern unsigned char DAT_1438ae060[];

void FUN_1425c34b0(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
    bnet::HttpResponseInfo const& arHttpResponseInfo);
BSPlatform::BSAsyncRequestBase* FUN_142577070(BSPlatform::BSBethesdaPlatform* pPlatform, unsigned __int64 aOperationId);
void* FUN_142936c62(void* pObject, int vfDelta, void* pSrcType, void* pTargetType, int isReference);
BSPlatform::BNetResult FUN_14259c010(bnet::BNetError aeErrorCode);
void FUN_140b5cec0(BSPlatform::CategoryArray* pArray, bool abDeallocate);
unsigned int FUN_142571480(BSPlatform::CategoryArray* pArray, unsigned int aSize);
bnet::UgcCategory* FUN_142571c60(const bnet::UgcListCategoriesResult* resp);
void FUN_14256f840(BSPlatform::CategoryArray* pArray, char const* apString);
int FUN_1425cbf80(BSPlatform::CategoryArray* pArray, void* pLess, unsigned int aFirst, unsigned int aLast);
void FUN_1425cc0e0(BSPlatform::CategoryArray* pArray, void* pLess, unsigned int aFirst, unsigned int aLast);
void FUN_142576b30(BSPlatform::BSBethesdaPlatform* pPlatform, unsigned __int64 aOperationId);

struct CategoryLess
{
};

static inline void SortCachedCategories(BSPlatform::CategoryArray& arr, CategoryLess const& less)
{
    if (arr.size > 1)
    {
        unsigned int high = arr.size - 1;
        if (high != 0)
        {
            unsigned int pivot = FUN_1425cbf80(&arr, (void*)&less, 0, high);
            if (pivot > 0)
                FUN_1425cc0e0(&arr, (void*)&less, 0, pivot - 1);
            if (pivot < arr.size - 1)
                FUN_1425cc0e0(&arr, (void*)&less, pivot + 1, high);
        }
    }
}

// src: PC_PDB_2019 0x1425c93c0
void BSPlatform::BSCreationClubManager::OnGetCategoriesList(unsigned __int64 aOperationId,
    bnet::UniquePtr<bnet::UgcListCategoriesResult>&& aupResult, bnet::BNetError aeErrorCode,
    bnet::HttpResponseInfo const& arHttpResponseInfo)
{
    FUN_1425c34b0(aOperationId, aeErrorCode, arHttpResponseInfo);

    BSAsyncRequestBase* pRequest = FUN_142577070(this->pParent, aOperationId);
    if (pRequest == nullptr)
        return;

    BSAsyncRequest<BNetStringListCallback>* pTyped =
        dynamic_cast<BSAsyncRequest<BNetStringListCallback>*>(pRequest);
    if (pTyped != nullptr)
    {
        BNetResult eResult = FUN_14259c010(aeErrorCode);
        if (eResult == BNET_SUCCESS)
        {
            bnet::UgcListCategoriesResult* pResult = aupResult.m_ptr;
            if (pResult != nullptr)
            {
                FUN_140b5cec0(&this->CachedCategories, true);
                FUN_142571480(&this->CachedCategories, (unsigned int)pResult->count);

                for (bnet::UgcCategory const* pCategory = pResult->Begin();
                     pCategory != FUN_142571c60(pResult); ++pCategory)
                {
                    this->CachedCategories.Add<char const*>(pCategory->c_str());
                }

                SortCachedCategories(this->CachedCategories, CategoryLess());
            }
        }
        if (pTyped->callback)
            pTyped->callback(eResult, aOperationId, this->CachedCategories);
    }
    FUN_142576b30(this->pParent, aOperationId);
}
}   // namespace f4m_1425c93c0

// @f4 0x1425c99f0
namespace f4m_1425c99f0 {
// Target is a completion callback for BSPlatform async requests; the name is a
// placeholder.  Types and RTTI come from the executable's own RTTI records.
extern "C" {
void FUN_1425c34b0(void* a, void* b, void* c);
void* FUN_142577070(void* a, void* b);
void FUN_142576b30(void* a, void* b);
int FUN_14259c010(void* a);
void FUN_142592ae0(void* out, void* zero, void* owner, void* data);
extern const char DAT_142c4bb83[];
}

namespace BSPlatform {

enum class BNetResult : int {
    Success = 0,
    Failure = 1
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase() {}
};

typedef std::function<void(BNetResult, uint64_t, const char*)> CompletionCallback;

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    char reserved[0x40 - sizeof(void*)];
    T callback;
};

} // namespace BSPlatform

struct RequestHolder {
    void* request;
};

struct StringRange {
    char reserved0[8];
    char* end;
    char reserved10[8];
    void* inlineEnd;
    char reserved20[8];
    char inlineData[0x10];
};

void FUN_1425c99f0(RequestHolder* holder, uint64_t owner, StringRange** range,
                   void* key, void* extra)
{
    FUN_1425c34b0(reinterpret_cast<void*>(owner), key, extra);

    BSPlatform::BSAsyncRequestBase* base = static_cast<BSPlatform::BSAsyncRequestBase*>(
        FUN_142577070(holder->request, reinterpret_cast<void*>(owner)));
    if (!base)
        return;

    BSPlatform::BSAsyncRequest<BSPlatform::CompletionCallback>* request =
        dynamic_cast<BSPlatform::BSAsyncRequest<BSPlatform::CompletionCallback>*>(base);
    if (!request)
        goto done;

    BSPlatform::BNetResult result = static_cast<BSPlatform::BNetResult>(FUN_14259c010(key));
    if (!request->callback)
        goto done;

    if (result == BSPlatform::BNetResult::Success) {
        StringRange* strings = *range;
        if (strings) {
            char* text = strings->end;
            if (strings->inlineEnd == text)
                text = strings->inlineData;
            FUN_142592ae0(&request->callback, 0, reinterpret_cast<void*>(owner), text);
            goto done;
        }
    }

    request->callback(result, owner, DAT_142c4bb83);

done:
    FUN_142576b30(holder->request, reinterpret_cast<void*>(owner));
}
}   // namespace f4m_1425c99f0

// @f4 0x1425c9b00
namespace f4m_1425c9b00 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425c9b00
{
    virtual ~BSAsyncRequestBase_1425c9b00();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425c9b00 : BSAsyncRequestBase_1425c9b00
{
    virtual ~BSAsyncRequest_1425c9b00();
    Callback callback;
};

typedef BSAsyncRequest_1425c9b00<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void FUN_1425c34b0(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425c9b00* FUN_142577070(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult FUN_14259c010(void* response);
extern "C" void FUN_142576b30(void* manager, unsigned long long id);

struct RequestOwner_1425c9b00
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void FUN_1425c9b00(RequestOwner_1425c9b00* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    FUN_1425c34b0(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425c9b00* base = FUN_142577070(a_self->manager, a_id);
    if (base) {
        ResultRequest* request = (ResultRequest*)FUN_142936c62(base, 0, (const void*)DAT_1438adda0,
                                                              (const void*)DAT_1438ade50, 0);
        if (request) {
            BSPlatform::BNetResult result = FUN_14259c010(a_response);
            if (request->callback) {
                request->callback(result, a_id);
            }
        }
        FUN_142576b30(a_self->manager, a_id);
    }
}
}   // namespace f4m_1425c9b00

// @f4 0x1425c9bd0
namespace f4m_1425c9bd0 {
namespace BSPlatform {
    enum BNetResult { Success = 0 };

    class BSAsyncRequestBase {
    public:
        virtual ~BSAsyncRequestBase();

    private:
        unsigned char requestState[0x38];
    };

    template<class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase {
    public:
        Callback callback;
    };
}

typedef uint64_t RequestId;
typedef BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, RequestId)> > CompletionRequest;

struct RequestRegistry;
struct ResultPayload;
struct RequestEvent;
struct RequestStatus;

struct RequestManager {
    RequestRegistry* registry;
};

void FUN_1425c34b0(RequestId request, const ResultPayload* payload, const RequestStatus* status);
BSPlatform::BSAsyncRequestBase* FUN_142577070(RequestRegistry* registry, RequestId request);
BSPlatform::BNetResult FUN_14259c010(const ResultPayload* payload);
void FUN_142576b30(RequestRegistry* registry, RequestId request);

void FUN_1425c9bd0(RequestManager* manager, RequestId request, const RequestEvent*,
    const ResultPayload* payload, const RequestStatus* status)
{
    FUN_1425c34b0(request, payload, status);
    BSPlatform::BSAsyncRequestBase* pendingRequest = FUN_142577070(manager->registry, request);
    if (pendingRequest) {
        CompletionRequest* completion = dynamic_cast<CompletionRequest*>(pendingRequest);
        if (completion) {
            const BSPlatform::BNetResult result = FUN_14259c010(payload);
            if (completion->callback)
                completion->callback(result, request);
        }
        FUN_142576b30(manager->registry, request);
    }
}
}   // namespace f4m_1425c9bd0
