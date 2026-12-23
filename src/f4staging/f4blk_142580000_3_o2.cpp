// src/f4staging/f4blk_142580000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include "BSTArray.h"

// @f4 0x1425831d0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425831d0 {
#define _VARIADIC_MAX 10

namespace bnet {
enum BNetError : __int64 { BNET_OK };
class HttpResponseInfo;

template <class T> class UniquePtr {
public:
    T* get() const { return pObject; }
    T* pObject;
};
}

extern void* DAT_143049710;

namespace bnet {
class FileChunk {
public:
    bool IsEmpty() const
    {
        if (pData == DAT_143049710)
            return uiSize == 0;
        return pData == 0;
    }
    unsigned __int64 uiPad[3];
    unsigned __int64 uiSize;
    void* pData;
};
}

namespace BSPlatform {
enum BNetResult { BNET_RESULT_OK = 0, BNET_RESULT_NOT_FOUND = 4 };
BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    unsigned __int64 uiPad[7];
};

template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Callback Callback;
};

typedef std::function<void(BNetResult, unsigned __int64)> DownloadCallback;

class BSBNetAccountManager;
class BSModsManager;

class BSBethesdaPlatform {
    friend class BSModsManager;
private:
    BSAsyncRequestBase* GetRequest(unsigned __int64 auiRequestId) const;
public:
    bool DeleteRequest(unsigned __int64 auiRequestId);
};

class BSModsManager {
private:
    void OnDownloadImage(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::FileChunk>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    unsigned __int64 uiUploadBufferSize;
    unsigned __int64 uiDownloadBufferSize;
};

// src: PC_PDB_2019 0x1425831d0
void BSModsManager::OnDownloadImage(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::FileChunk>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pBase = pParent->GetRequest(aOperationId);
    if (pBase) {
        BSAsyncRequest<DownloadCallback>* pRequest = dynamic_cast<BSAsyncRequest<DownloadCallback>*>(pBase);
        if (pRequest) {
            bnet::FileChunk* pChunk = aspResult.get();
            if (pChunk) {
                if (aeErrorCode == bnet::BNET_OK) {
                    if (pChunk->IsEmpty()) {
                        if (pRequest->Callback)
                            pRequest->Callback(BNET_RESULT_OK, aOperationId);
                    } else {
                        if (pRequest->Callback)
                            pRequest->Callback(BNET_RESULT_NOT_FOUND, aOperationId);
                    }
                } else {
                    if (pRequest->Callback)
                        pRequest->Callback(GetBNetResult(aeErrorCode), aOperationId);
                }
            } else {
                if (pRequest->Callback)
                    pRequest->Callback(GetBNetResult(aeErrorCode), aOperationId);
            }
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace f4m_1425831d0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142583310
namespace f4m_142583310 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// The request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_142583310
{
    virtual ~BSAsyncRequestBase_142583310();
    unsigned long long unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_142583310 : BSAsyncRequestBase_142583310
{
    virtual ~BSAsyncRequest_142583310();
    Callback callback;
};

typedef BSAsyncRequest_142583310<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void FUN_1425c34b0(unsigned long long id, void* response, void* message);
extern "C" BSAsyncRequestBase_142583310* FUN_142577070(void* manager, unsigned long long id);
extern "C" int FUN_14259c010(void* response);
extern "C" void FUN_142576b30(void* manager, unsigned long long id);

struct RequestOwner_142583310
{
    void* manager;
};

// The two integers the response message carries.
struct NetworkMessage
{
    int type;
    int sub;
};

// Finishes request a_id: runs the callback if one is registered, then drops the request.
void FUN_142583310(RequestOwner_142583310* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, NetworkMessage* a_message)
{
    FUN_1425c34b0(a_id, a_response, a_message);
    BSAsyncRequestBase_142583310* base = FUN_142577070(a_self->manager, a_id);
    if (base) {
        int result = 0;
        ResultRequest* request = (ResultRequest*)FUN_142936c62(base, 0, (const void*)DAT_1438adda0,
                                                              (const void*)DAT_1438ade50, 0);
        if (request) {
            // This one message pair already carries its own result.
            if (a_message->type != 0x199 || a_message->sub != 0x32d7) {
                result = FUN_14259c010(a_response);
            }
            if (request->callback) {
                request->callback((BSPlatform::BNetResult)result, a_id);
            }
        }
        FUN_142576b30(a_self->manager, a_id);
    }
}
}   // namespace f4m_142583310

// @f4 0x142583400
namespace f4m_142583400 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// The request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_142583400
{
    virtual ~BSAsyncRequestBase_142583400();
    unsigned long long unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_142583400 : BSAsyncRequestBase_142583400
{
    virtual ~BSAsyncRequest_142583400();
    Callback callback;
};

typedef BSAsyncRequest_142583400<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void FUN_1425c34b0(unsigned long long id, void* response, void* message);
extern "C" BSAsyncRequestBase_142583400* FUN_142577070(void* manager, unsigned long long id);
extern "C" int FUN_14259c010(void* response);
extern "C" void FUN_142576b30(void* manager, unsigned long long id);

struct RequestOwner_142583400
{
    void* manager;
};

// The two integers the response message carries.
struct NetworkMessage
{
    int type;
    int sub;
};

// Finishes request a_id: runs the callback if one is registered, then drops the request.
void FUN_142583400(RequestOwner_142583400* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, NetworkMessage* a_message)
{
    FUN_1425c34b0(a_id, a_response, a_message);
    BSAsyncRequestBase_142583400* base = FUN_142577070(a_self->manager, a_id);
    if (base) {
        int result = 0;
        ResultRequest* request = (ResultRequest*)FUN_142936c62(base, 0, (const void*)DAT_1438adda0,
                                                              (const void*)DAT_1438ade50, 0);
        if (request) {
            // This one message pair already carries its own result.
            if (a_message->type != 0x190 || a_message->sub != 0x32d8) {
                result = FUN_14259c010(a_response);
            }
            if (request->callback) {
                request->callback((BSPlatform::BNetResult)result, a_id);
            }
        }
        FUN_142576b30(a_self->manager, a_id);
    }
}
}   // namespace f4m_142583400

// @f4 0x1425834f0
namespace f4m_1425834f0 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// The request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425834f0
{
    virtual ~BSAsyncRequestBase_1425834f0();
    unsigned long long unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425834f0 : BSAsyncRequestBase_1425834f0
{
    virtual ~BSAsyncRequest_1425834f0();
    Callback callback;
};

typedef BSAsyncRequest_1425834f0<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void FUN_1425c34b0(unsigned long long id, void* response, void* message);
extern "C" BSAsyncRequestBase_1425834f0* FUN_142577070(void* manager, unsigned long long id);
extern "C" int FUN_14259c010(void* response);
extern "C" void FUN_142576b30(void* manager, unsigned long long id);

struct RequestOwner_1425834f0
{
    void* manager;
};

// The two integers the response message carries.
struct NetworkMessage
{
    int type;
    int sub;
};

// Finishes request a_id: runs the callback if one is registered, then drops the request.
void FUN_1425834f0(RequestOwner_1425834f0* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, NetworkMessage* a_message)
{
    FUN_1425c34b0(a_id, a_response, a_message);
    BSAsyncRequestBase_1425834f0* base = FUN_142577070(a_self->manager, a_id);
    if (base) {
        int result = 0;
        ResultRequest* request = (ResultRequest*)FUN_142936c62(base, 0, (const void*)DAT_1438adda0,
                                                              (const void*)DAT_1438ade50, 0);
        if (request) {
            // This one message pair already carries its own result.
            if (a_message->type != 0x199 || a_message->sub != 0x3300) {
                result = FUN_14259c010(a_response);
            }
            if (request->callback) {
                request->callback((BSPlatform::BNetResult)result, a_id);
            }
        }
        FUN_142576b30(a_self->manager, a_id);
    }
}
}   // namespace f4m_1425834f0

// @f4 0x1425835e0
namespace f4m_1425835e0 {
namespace BSPlatform
{
    enum BNetResult { Success = 0 };

    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

    private:
        unsigned char requestState[0x38];
    };

    template<class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        Callback callback;
    };
}

typedef uint64_t RequestId;
typedef BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, RequestId)> > CompletionRequest;

struct RequestRegistry;
struct ResultPayload;
struct RequestEvent;
struct RequestManager
{
    RequestRegistry* registry;
};
struct RequestStatus
{
    int32_t httpStatus;
    int32_t serviceCode;
};

void FUN_1425c34b0(RequestId request, const ResultPayload* payload, const RequestStatus* status);
BSPlatform::BSAsyncRequestBase* FUN_142577070(RequestRegistry* registry, RequestId request);
BSPlatform::BNetResult FUN_14259c010(const ResultPayload* payload);
void FUN_142576b30(RequestRegistry* registry, RequestId request);

void FUN_1425835e0(RequestManager* manager, RequestId request, const RequestEvent*,
    const ResultPayload* payload, const RequestStatus* status)
{
    FUN_1425c34b0(request, payload, status);
    BSPlatform::BSAsyncRequestBase* pendingRequest = FUN_142577070(manager->registry, request);
    if (pendingRequest)
    {
        CompletionRequest* completion = dynamic_cast<CompletionRequest*>(pendingRequest);
        if (completion)
        {
            BSPlatform::BNetResult result = BSPlatform::Success;
            if (status->httpStatus != 400 || status->serviceCode != 0x3301)
            {
                result = FUN_14259c010(payload);
            }
            if (completion->callback)
            {
                completion->callback(result, request);
            }
        }
        FUN_142576b30(manager->registry, request);
    }
}
}   // namespace f4m_1425835e0

// @f4 0x1425836d0
namespace f4m_1425836d0 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425836d0
{
    virtual ~BSAsyncRequestBase_1425836d0();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425836d0 : BSAsyncRequestBase_1425836d0
{
    virtual ~BSAsyncRequest_1425836d0();
    Callback callback;
};

typedef BSAsyncRequest_1425836d0<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void FUN_1425c34b0(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425836d0* FUN_142577070(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult FUN_14259c010(void* response);
extern "C" void FUN_142576b30(void* manager, unsigned long long id);

struct RequestOwner_1425836d0
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void FUN_1425836d0(RequestOwner_1425836d0* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    FUN_1425c34b0(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425836d0* base = FUN_142577070(a_self->manager, a_id);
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
}   // namespace f4m_1425836d0

// @f4 0x1425837a0
namespace f4m_1425837a0 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425837a0
{
    virtual ~BSAsyncRequestBase_1425837a0();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425837a0 : BSAsyncRequestBase_1425837a0
{
    virtual ~BSAsyncRequest_1425837a0();
    Callback callback;
};

typedef BSAsyncRequest_1425837a0<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void FUN_1425c34b0(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425837a0* FUN_142577070(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult FUN_14259c010(void* response);
extern "C" void FUN_142576b30(void* manager, unsigned long long id);

struct RequestOwner_1425837a0
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void FUN_1425837a0(RequestOwner_1425837a0* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    FUN_1425c34b0(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425837a0* base = FUN_142577070(a_self->manager, a_id);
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
}   // namespace f4m_1425837a0

// @f4 0x142583870
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142583870 {
#define _VARIADIC_MAX 10   // the game's std::function has ten _Nil slots

// BSTArray.h does not declare these constructors and destructors yet.
void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b11250(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void FUN_141b10d00(BSTArrayBase* apBase);                 // BSTArrayBase::BSTArrayBase
void FUN_141b10fc0(BSTArrayBase* apBase);                 // BSTArrayBase::~BSTArrayBase

struct HeapAllocatorPart : BSTArrayHeapAllocator
{
    HeapAllocatorPart() { FUN_141b10fd0(this); }
    ~HeapAllocatorPart() { FUN_141b11250(this); }
};
struct BasePart : BSTArrayBase
{
    BasePart() { FUN_141b10d00(this); }
    ~BasePart() { FUN_141b10fc0(this); }
};

template <class T, class Allocator>
class BSTArray : public HeapAllocatorPart, public BasePart
{
public:
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

    unsigned int Add(T&& arItem);

    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pEntry->~T();
            ++pEntry;
        }
    }
};

namespace bnet {

enum BNetError : unsigned __int64 { BNET_OK };   // only "no error" (0) is used here

class HttpResponseInfo;

class UgcContent
{
public:
    char cUnknown[0xbfe0];   // layout not modelled: only the size is used here
};

template <class T>
class UniquePtr
{
public:
    T* operator->() const { return m_ptr; }
    operator bool() const { return m_ptr != 0; }

    T* m_ptr;
    void (*m_deleter)(T*);
};

namespace _impl {

template <class T> class StdAllocator;

template <class T, int N, bool B, class A>
class FixedVector
{
public:
    bool UsesHeap() const { return pFirst != pLast; }
    T* begin() { return UsesHeap() ? pFirst : (T*)aStorage; }
    T* end() { return UsesHeap() ? pFirst + uiSize : (T*)aStorage + uiSize; }

    T* pFirst;
    T* pLast;
    T* pEnd;
    uint64_t uiSize;
    char aStorage[N * sizeof(T)];   // inline storage for the first N items
};

}   // namespace _impl

class UgcPagedContentListResult
{
public:
    UniquePtr<_impl::FixedVector<UgcContent, 25, true, _impl::StdAllocator<UgcContent> > > m_content;   // guessed name
};

}   // namespace bnet

namespace BSPlatform {

enum BNetResult { BNET_RESULT_OK = 0 };   // only success (0) is named here

BNetResult GetBNetResult(bnet::BNetError aeError);

class BSUserContent
{
public:
    BSUserContent(const bnet::UgcContent& arContent);
    ~BSUserContent();

    char cUnknown[0x158];   // layout not modelled
};

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
};

template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    Callback kCallback;   // guessed name
};

class BSBethesdaPlatform
{
public:
    virtual ~BSBethesdaPlatform();
    bool DeleteRequest(unsigned __int64 aOperationId);
private:
    BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
    friend class BSModsManager;
public:
    unsigned char ucUnknown08;   // meaning unknown: singleton base byte
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
};

class BSBNetLogger
{
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                         const bnet::HttpResponseInfo& arHttpResponseInfo);
};

class BSBNetAccountManager;

class BSModsManager
{
    void OnGetAuthoredContentList(unsigned __int64 aOperationId,
                                  bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult,
                                  bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
    static bool IsValidForCurrentPlatform(const bnet::UgcContent& arContent);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

typedef BSAsyncRequest<std::function<void (BNetResult, unsigned __int64,
                                           const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> >
    UserContentListRequest;

// src: PC_PDB_2019 0x142583870
void BSModsManager::OnGetAuthoredContentList(unsigned __int64 aOperationId,
                                             bnet::UniquePtr<bnet::UgcPagedContentListResult>&& aspResult,
                                             bnet::BNetError aeErrorCode,
                                             const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pBaseRequest = pParent->GetRequest(aOperationId);
    if (!pBaseRequest)
        return;

    UserContentListRequest* pRequest = dynamic_cast<UserContentListRequest*>(pBaseRequest);
    if (pRequest) {
        BNetResult eResult = GetBNetResult(aeErrorCode);
        BSTArray<BSUserContent, BSTArrayHeapAllocator> contentList;
        if (eResult == BNET_RESULT_OK && aspResult && aspResult->m_content) {
            for (bnet::UgcContent* pContent = aspResult->m_content->begin();
                 pContent != aspResult->m_content->end(); ++pContent) {
                if (pParent->bEditor || IsValidForCurrentPlatform(*pContent))
                    contentList.Add(BSUserContent(*pContent));
            }
        }
        if (pRequest->kCallback)
            pRequest->kCallback(eResult, aOperationId, contentList);
    }
    pParent->DeleteRequest(aOperationId);
}

}   // namespace BSPlatform
}   // namespace f4m_142583870
#pragma pop_macro("_VARIADIC_MAX")
