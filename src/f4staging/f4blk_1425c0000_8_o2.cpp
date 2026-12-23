// src/f4staging/f4blk_1425c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1425c8070
namespace f4m_1425c8070 {
extern unsigned char DAT_143048db8[];

bool FUN_1425b28d0(const void*, bool);
__int64 FUN_1425c8120(__int64, __int64, __int64);
void FUN_142577120(__int64, __int64);

int FUN_1425c8070(__int64 a0, __int64 a1)
{
    __int64 lframe[4];
    __int64 parent;
    __int64 acct;
    __int64 request;
    int eresult;

    try
    {
        eresult = 4;
        parent = *(__int64*)a0;
        if (parent != 0)
        {
            if (*(unsigned char*)(parent + 0xa) != 0)
            {
                acct = *(__int64*)(a0 + 8);
                if (acct != 0)
                {
                    if (FUN_1425b28d0((const void*)acct, true))
                    {
                        lframe[0] = (__int64)DAT_143048db8;
                        lframe[1] = (__int64)&eresult;
                        lframe[3] = (__int64)&lframe[0];
                        request = FUN_1425c8120(a0, a1, (__int64)&lframe[0]);
                        if (request != -1)
                        {
                            FUN_142577120(*(__int64*)a0, request);
                            return eresult;
                        }
                        return 2;
                    }
                }
            }
        }
        return 7;
    }
    catch (...)
    {
        throw;
    }
}
}   // namespace f4m_1425c8070

// @f4 0x1425c8120
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c8120 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143048590[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b418[];
}

extern void FUN_1425ada40(void* destination, void* source);

namespace BSPlatform {
struct DeleteCreationRequest;
}

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    friend struct BSPlatform::DeleteCreationRequest;
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSFixedString {
public:
    BSFixedString();

private:
    const char* data;
};

namespace bnet_std {
struct void_t;
}

namespace bnet {
enum BNetError : int;
class HttpResponseInfo;

namespace _impl {
class AsyncOperation;

template <class Operation, class Error>
class Observable;

template <class Observed>
class Observer {
public:
    void Release();

private:
    uint64_t state[3];
};
}
}

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> DeleteCreationCompletion;

class BSCreationClubManager;
class BSAsyncRequestBase;

class BSBethesdaPlatform {
public:
    uint8_t platformState[0x0a];
    uint8_t initialized;

private:
    friend class BSCreationClubManager;
    bool AddRequest(uint64_t requestId, BSAsyncRequestBase* request);
};

class BSBNetAccountManager {
public:
    uint8_t accountState[0x10];
    void* session;

    bool IsLoggedIn(bool requireSession) const;
    void* GetSession() const { return session; }
};

class BSBNetLogger {
public:
    static void SubmitRequestForLogging(uint64_t requestId, const char* name);
};

class BSCreationClubManager {
public:
    uint64_t DeleteCreationAsync(const char* apContentId, DeleteCreationCompletion aCallback);

private:
    void OnDeleteCreation(uint64_t requestId, bnet_std::void_t&& result,
                          bnet::BNetError error, const bnet::HttpResponseInfo& response);

    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
};

struct DeleteCreationOperation {
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError>> observer;
    uint64_t requestId;

    DeleteCreationOperation() {}
    DeleteCreationOperation(const DeleteCreationOperation& other) {
        FUN_1425ada40(this, const_cast<DeleteCreationOperation*>(&other));
    }
    ~DeleteCreationOperation() { observer.Release(); }
};

struct DeleteCreationCallbackSlot {
    uint64_t value;
    uint8_t active;

    DeleteCreationCallbackSlot() : value(0), active(0) {}
};

struct DeleteCreationCallbackBase {
    void* volatile vtable;
    uint64_t requestId;
    uint8_t active;
    uint64_t context;
    int32_t status;
    int32_t error;
    uint64_t responseState;
    DeleteCreationCallbackSlot success;
    uint8_t successStorage[0x200];
    DeleteCreationCallbackSlot failure;
    uint8_t failureStorage[0x1f8];

    DeleteCreationCallbackBase()
        : requestId(uint64_t(-1)), active(0), context(0), status(-1), error(-1), success(), failure() {}
    ~DeleteCreationCallbackBase() { vtable = DAT_143038348; }
};

typedef void (BSCreationClubManager::*DeleteCreationHandler)(uint64_t, bnet_std::void_t&&,
                                                            bnet::BNetError, const bnet::HttpResponseInfo&);

struct DeleteCreationCallbackBind : public DeleteCreationCallbackBase {
    BSCreationClubManager* manager;
    DeleteCreationHandler handler;

    DeleteCreationCallbackBind(BSCreationClubManager* object, DeleteCreationHandler method)
        : DeleteCreationCallbackBase() {
        vtable = DAT_143048590;
        manager = object;
        handler = method;
    }
};

class BSAsyncRequestBase {
public:
    void* vtable;
    DeleteCreationOperation operation;
    int64_t timestamp;
    BSFixedString name;
    uint32_t flags;

    BSAsyncRequestBase(const DeleteCreationOperation& asyncProxy)
        : vtable(DAT_14303b1d0), operation(asyncProxy), timestamp(0), name(), flags(0) {
        timestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase() {}
};

struct DeleteCreationRequest : public BSAsyncRequestBase {
    DeleteCreationCompletion callback;

    __forceinline void* operator new(size_t size) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    DeleteCreationCompletion&& InitializeCallback(DeleteCreationCompletion&& completion) {
        vtable = DAT_14303b1e0;
        return std::move(completion);
    }

    DeleteCreationRequest(const DeleteCreationOperation& asyncProxy, DeleteCreationCompletion&& completion)
        : BSAsyncRequestBase(asyncProxy), callback(InitializeCallback(std::move(completion))) {}
};

} // namespace BSPlatform

extern BSPlatform::DeleteCreationOperation FUN_1425e2e80(
    void* session, const char* contentId, const BSPlatform::DeleteCreationCallbackBase& callback);

namespace BSPlatform {

// src: PC_PDB_2019 0x1425c8120
uint64_t BSCreationClubManager::DeleteCreationAsync(const char* apContentId, DeleteCreationCompletion aCallback) {
    const uint64_t invalidRequest = uint64_t(-1);
    uint64_t requestId = invalidRequest;
    if (pParent && pParent->initialized && pAccountManager && pAccountManager->IsLoggedIn(true) &&
        apContentId && *apContentId) {
        DeleteCreationOperation asyncProxy = FUN_1425e2e80(
            pAccountManager->GetSession(), apContentId, DeleteCreationCallbackBind(this, &BSCreationClubManager::OnDeleteCreation));
        requestId = asyncProxy.requestId;
        if (requestId != invalidRequest) {
            DeleteCreationRequest* request = new DeleteCreationRequest(asyncProxy, std::move(aCallback));
            pParent->AddRequest(requestId, request);
            BSBNetLogger::SubmitRequestForLogging(requestId, DAT_14303b418);
        }
    }
    return requestId;
}

} // namespace BSPlatform
}   // namespace f4m_1425c8120
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c8350
namespace f4m_1425c8350 {
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void* DAT_143048df8;

void FUN_141b0f450(char* apBuffer, uint32_t* apInitState);

static inline void* AllocateGameMemory(uint64_t auiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(auiSize, 0, false);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Release()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData)
        {
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pData[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BSPlatform
{
enum BNetResult
{
    kSuccess = 0,
    kError = 2,
    kDefault = 4,
    kNotLoggedIn = 7
};

class BSCreation
{
public:
    ~BSCreation();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
};

class BSBethesdaPlatform
{
public:
    uint64_t unk00;
    uint16_t unk08;
    bool bInitialized;

private:
    BNetResult FlushRequest(uint64_t auiRequestID);

    friend class BSCreationClubManager;
};

class BSBNetAccountManager
{
public:
    bool IsLoggedIn(bool abCheck) const;
};

struct CreationsCapture
{
    BNetResult& rResult;
    BSTArray<BSCreation, BSTArrayHeapAllocator>& rCreationsOut;

    CreationsCapture(BNetResult& arResult, BSTArray<BSCreation, BSTArrayHeapAllocator>& arCreationsOut)
        : rResult(arResult), rCreationsOut(arCreationsOut) {}
};

struct CreationsCallbackImpl
{
    void* pVtable;
    CreationsCapture capture;
    uint64_t unk18;

    CreationsCallbackImpl(const CreationsCapture& arCapture)
        : pVtable(&DAT_143048df8)
        , capture(arCapture)
    {
    }
};

struct CallbackBase
{
    uint64_t space0;
    uint64_t space1;
    uint64_t space2;
    CreationsCallbackImpl* pImpl;

    ~CallbackBase();

    static CreationsCallbackImpl* AllocImpl(const CreationsCapture& arCapture)
    {
        void* pMem = AllocateGameMemory(sizeof(CreationsCallbackImpl));
        if (!pMem)
            std::_Xbad_alloc();
        return ::new (pMem) CreationsCallbackImpl(arCapture);
    }

    void Reset(const CreationsCapture& arCapture)
    {
        pImpl = AllocImpl(arCapture);
    }
};

struct CreationsCallback : public CallbackBase
{
    CreationsCallback(const CreationsCapture& arCapture)
    {
        Reset(arCapture);
    }

    CreationsCallback(const CreationsCallback&);
};

class BSCreationClubManager
{
public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;

    BNetResult GetAuthoredCreationsList(BSTArray<BSCreation, BSTArrayHeapAllocator>& arCreationsOut);
};
}

uint64_t FUN_1425c8490(
    BSPlatform::BSCreationClubManager* apManager,
    BSPlatform::CreationsCallback aCallback);

// src: PC_PDB_2019 0x1425c8350
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::GetAuthoredCreationsList(
    BSTArray<BSCreation, BSTArrayHeapAllocator>& arCreationsOut)
{
    BNetResult eresult = kDefault;
    arCreationsOut.Release();
    if (!pParent || !pParent->bInitialized || !pAccountManager || !pAccountManager->IsLoggedIn(true))
    {
        return kNotLoggedIn;
    }

    uint64_t uiRequest = FUN_1425c8490(this, CreationsCapture(eresult, arCreationsOut));
    if (uiRequest != static_cast<uint64_t>(-1))
    {
        pParent->FlushRequest(uiRequest);
        return eresult;
    }
    return kError;
}
}   // namespace f4m_1425c8350

// @f4 0x1425c8860
namespace f4m_1425c8860 {
namespace bnet
{
enum BNetError : __int64
{
};

class HttpResponseInfo;

// src: PC_PDB_2019 (bnet::UgcContent, reduced: the price currency string)
class UgcContent
{
public:
    // bnet::_impl::FixedString: heap vector, length, inline buffer used while the vector is empty
    const char* GetCurrencyId() const
    {
        return m_pCurrencyHeapCapacity == m_pCurrencyHeapBegin ? m_acCurrencyBuffer : m_pCurrencyHeapBegin;
    }

    char pad000[0x2f0];
    char* m_pCurrencyHeapBegin;      // 2f0
    char* m_pCurrencyHeapEnd;        // 2f8
    char* m_pCurrencyHeapCapacity;   // 300
    uint64_t m_uiCurrencyLength;     // 308
    char m_acCurrencyBuffer[0x10];   // 310
};

// src: PC_PDB_2019 (bnet::UniquePtr<T>)
template <class T>
class UniquePtr
{
public:
    T* get() const { return m_ptr; }

    T* m_ptr;                        // 00
    void (*m_deleter)(T*);           // 08
};
}   // namespace bnet

const char* FUN_14259f540();   // BSPlatform::GetVirtualCurrencyId

namespace BSPlatform
{
enum BNetResult
{
    BNET_RESULT_OK = 0,
    BNET_RESULT_WRONG_CURRENCY = 0x10d
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSBNetLogger
{
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
        const bnet::HttpResponseInfo& arHttpResponseInfo);
};

// src: PC_PDB_2019 (BSPlatform::BSAsyncRequestBase, reduced)
class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

    void* kObserver[5];         // 08 bnet::_impl::Observer<Observable<AsyncOperation, BNetError>>
    const char* sName;          // 30 BSFixedString
    uint64_t uiRequestID;       // 38
};

// src: PC_PDB_2019 (BSPlatform::BSAsyncRequest<Callback>)
template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequest();

    Callback kCallback;         // 40
};

// src: PC_PDB_2019 (BSPlatform::BSCreation, reduced)
class BSCreation
{
public:
    BSCreation();
    ~BSCreation();

    void SetCreation(const bnet::UgcContent& arContent);

    char pad000[0x110];
};

class BSBethesdaPlatform
{
public:
    bool DeleteRequest(unsigned __int64 aRequestId);

private:
    friend class BSCreationClubManager;
    BSAsyncRequestBase* GetRequest(unsigned __int64 aRequestId) const;
};

class BSBNetAccountManager;

// src: PC_PDB_2019 (BSPlatform::BSCreationClubManager, reduced)
class BSCreationClubManager
{
public:
    typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64, const BSCreation&)> > CreationRequest;

    void OnGetCreation(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent>&& aupResult,
        bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

    BSBethesdaPlatform* pParent;                 // 00
    BSBNetAccountManager* pAccountManager;       // 08
};

// src: PC_PDB_2019 0x1425c8860
void BSCreationClubManager::OnGetCreation(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent>&& aupResult,
    bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pBase = pParent->GetRequest(aOperationId);
    if (pBase)
    {
        CreationRequest* pRequest = dynamic_cast<CreationRequest*>(pBase);
        if (pRequest)
        {
            BNetResult eResult = GetBNetResult(aeErrorCode);
            BSCreation kCreation;
            if (eResult == BNET_RESULT_OK && aupResult.get())
            {
                if (_stricmp(aupResult.get()->GetCurrencyId(), FUN_14259f540()) == 0)
                    kCreation.SetCreation(*aupResult.get());
                else
                    eResult = BNET_RESULT_WRONG_CURRENCY;
            }
            if (pRequest->kCallback)
                pRequest->kCallback(eResult, aOperationId, kCreation);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}   // namespace BSPlatform
}   // namespace f4m_1425c8860

// @f4 0x1425c89c0
namespace f4m_1425c89c0 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425c89c0
{
    virtual ~BSAsyncRequestBase_1425c89c0();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425c89c0 : BSAsyncRequestBase_1425c89c0
{
    virtual ~BSAsyncRequest_1425c89c0();
    Callback callback;
};

typedef BSAsyncRequest_1425c89c0<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void FUN_1425c34b0(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425c89c0* FUN_142577070(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult FUN_14259c010(void* response);
extern "C" void FUN_142576b30(void* manager, unsigned long long id);

struct RequestOwner_1425c89c0
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void FUN_1425c89c0(RequestOwner_1425c89c0* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    FUN_1425c34b0(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425c89c0* base = FUN_142577070(a_self->manager, a_id);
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
}   // namespace f4m_1425c89c0

// @f4 0x1425c8a90
namespace f4m_1425c8a90 {
namespace BSPlatform {
enum BNetResult { BNET_OK = 0 };

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    T callback;
};
}

struct Pending {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint32_t code;
};

struct Manager;
void FUN_1425c34b0(uint64_t id, void* a, void* b);
BSPlatform::BSAsyncRequestBase* FUN_142577070(Manager* m, uint64_t id);
int FUN_14259c010(void* a);
void FUN_142576b30(Manager* m, uint64_t id);

typedef std::function<void(BSPlatform::BNetResult, unsigned __int64, int)> NetCallback;

struct Owner {
    Manager* manager;
};

void FUN_1425c8a90(Owner* self, uint64_t id, Pending** pending, void* a, void* b)
{
    FUN_1425c34b0(id, a, b);
    BSPlatform::BSAsyncRequestBase* base = FUN_142577070(self->manager, id);
    if (base) {
        BSPlatform::BSAsyncRequest<NetCallback>* req = dynamic_cast<BSPlatform::BSAsyncRequest<NetCallback>*>(base);
        if (req) {
            int result = FUN_14259c010(a);
            int code = 0;
            if (result == 0 && *pending)
                code = (*pending)->code;
            if (req->callback)
                req->callback((BSPlatform::BNetResult)result, id, code);
        }
        FUN_142576b30(self->manager, id);
    }
}
}   // namespace f4m_1425c8a90

// @f4 0x1425c8b80
namespace f4m_1425c8b80 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425c8b80
{
    virtual ~BSAsyncRequestBase_1425c8b80();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425c8b80 : BSAsyncRequestBase_1425c8b80
{
    virtual ~BSAsyncRequest_1425c8b80();
    Callback callback;
};

typedef BSAsyncRequest_1425c8b80<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void FUN_1425c34b0(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425c8b80* FUN_142577070(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult FUN_14259c010(void* response);
extern "C" void FUN_142576b30(void* manager, unsigned long long id);

struct RequestOwner_1425c8b80
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void FUN_1425c8b80(RequestOwner_1425c8b80* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    FUN_1425c34b0(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425c8b80* base = FUN_142577070(a_self->manager, a_id);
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
}   // namespace f4m_1425c8b80

// @f4 0x1425c8c50
namespace f4m_1425c8c50 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425c8c50
{
    virtual ~BSAsyncRequestBase_1425c8c50();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425c8c50 : BSAsyncRequestBase_1425c8c50
{
    virtual ~BSAsyncRequest_1425c8c50();
    Callback callback;
};

typedef BSAsyncRequest_1425c8c50<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void FUN_1425c34b0(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425c8c50* FUN_142577070(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult FUN_14259c010(void* response);
extern "C" void FUN_142576b30(void* manager, unsigned long long id);

struct RequestOwner_1425c8c50
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void FUN_1425c8c50(RequestOwner_1425c8c50* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    FUN_1425c34b0(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425c8c50* base = FUN_142577070(a_self->manager, a_id);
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
}   // namespace f4m_1425c8c50
