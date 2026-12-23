// src/f4staging/f4blk_1425d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x1425da080
namespace f4m_1425da080 {
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt0And8And10And18(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint32_t*>(fields + 24) = 0;
    return fields;
}
}   // namespace f4m_1425da080

// @f4 0x1425da0a0
namespace f4m_1425da0a0 {
struct TriggerEnterEventSink;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct ManagedBlock_1425da0a0
{
    uint64_t unk00;      
    uint32_t count;      
    uint32_t unk0c;      
    void* payload;       
};

void FUN_141b0f450(uint64_t*, int*);
void FUN_141b0f2e0(uint64_t*,TriggerEnterEventSink*,int);

void FUN_1425da0a0(ManagedBlock_1425da0a0* object)
{
    uint32_t* countSlot = &object->count;
    *countSlot = 0;
    void* payload = object->payload;
    if (payload != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, (TriggerEnterEventSink*)payload, false);
        object->payload = 0;
    }
}
}   // namespace f4m_1425da0a0

// @f4 0x1425da110
namespace f4m_1425da110 {
// The caller's object as this setter sees it.
struct ValueHolder {
    void *unk000;     // +0x00
    uint32_t unk008;  // +0x08
};

void FUN_1425da110(ValueHolder *self, uint32_t value)
{
    self->unk008 = value;
}
}   // namespace f4m_1425da110

// @f4 0x1425da120
namespace f4m_1425da120 {
// src: REASONED sets the field to the observed constant.
void FUN_1425da120(uint32_t* fields) {
    fields[2] = 0x0;
}
}   // namespace f4m_1425da120

// @f4 0x1425da130
namespace f4m_1425da130 {
// Does nothing (an empty override or callback).
void FUN_1425da130()
{
}
}   // namespace f4m_1425da130

// @f4 0x1425da140
namespace f4m_1425da140 {
struct TargetObject
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

extern "C" bool FUN_1425da140(TargetObject* self)
{
    TargetObject* target = (TargetObject*)self->unk00;
    if (target != nullptr && target->unk0a != 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1425da140

// @f4 0x1425da280
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425da280 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_143049550[];
extern void* DAT_14303b1f0[];
extern const char DAT_143049580[];
extern void* DAT_143049518[];
}
extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_142583400();
extern void FUN_1425da870();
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

typedef std::function<void(BNetResult, uint64_t, const char*)> Fn_1425da280;

struct AsyncOp_1425da280 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425da280() {}
    AsyncOp_1425da280(const AsyncOp_1425da280& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425da280() { FUN_142597100(this); }
};

struct CallbackSub_1425da280 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425da280() : m00(0), m08(0) {}
};

struct BaseCallback_1425da280 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_1425da280 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425da280 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425da280()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    ~BaseCallback_1425da280() { vtbl = DAT_143038348; }
};

struct MidCallback_1425da280 : public BaseCallback_1425da280 {
    ~MidCallback_1425da280() {
        vtbl = DAT_143049518;
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425da280 : public MidCallback_1425da280 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425da280(void* obj, void (*handler)()) : MidCallback_1425da280() {
        vtbl = DAT_143049550;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425da280 {
    const char* pData;
    BSFixedString_1425da280() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425da280 {
    void* vtbl;
    AsyncOp_1425da280 kOp;
    int64_t iTimestamp;
    BSFixedString_1425da280 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425da280(const AsyncOp_1425da280& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425da280() {}
};

struct BSAsyncRequest_1425da280 : public BSAsyncRequestBase_1425da280 {
    Fn_1425da280 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425da280&& SetVtbl(Fn_1425da280&& arCb) { vtbl = DAT_14303b1f0; return std::move(arCb); }
    BSAsyncRequest_1425da280(const AsyncOp_1425da280& arOp, Fn_1425da280&& arCb)
        : BSAsyncRequestBase_1425da280(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425da280 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425da280 CallbackBind_t;
typedef BSPlatform::Fn_1425da280 Fn_t;
extern BSPlatform::AsyncOp_1425da280 FUN_142613ea0(int32_t env, int32_t mode, const BSPlatform::BaseCallback_1425da280& cb);

namespace BSPlatform {

struct BSCoreServicesManager {
    Platform_1425da280* pPlatform;
    int32_t iEnv;
    uint64_t GetMOTDAsync(Fn_t aCallback);
};

// Submits GetMOTDAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425da280
uint64_t BSCoreServicesManager::GetMOTDAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp_1425da280 op = FUN_142613ea0(iEnv, 1, CallbackBind_t(this, (void(*)())FUN_1425da870));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425da280* pReq = new BSAsyncRequest_1425da280(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_143049580);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425da280
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425da4b0
namespace f4m_1425da4b0 {
extern "C" void FUN_140044040(void* logger, const char* text, int32_t level);
extern "C" const char DAT_142c4bb83[];

// A record whose enabled flag decides whether a name is reported.  src: reasoned name.
struct ReportRecord {
    uint32_t identity;   // +0x00
    uint32_t flags;      // +0x04
    uint16_t slot;       // +0x08
    uint8_t enabled;     // +0x0a
};

// The source of a report: the record to inspect and an optional name.  src: reasoned name.
struct ReportSource {
    ReportRecord* record;   // +0x00
    uint64_t reserved;      // +0x08
    const char* name;       // +0x10
};

// Reports the source name through the logger, or a dot when no name is given.  src: reasoned name.
extern "C" int32_t FUN_1425da4b0(ReportSource* source, void* logger)
{
    const char* label = DAT_142c4bb83;
    FUN_140044040(logger, label, 0);

    ReportRecord* record = source->record;
    if (record == nullptr || record->enabled == 0)
        return 6;

    if (source->name != nullptr)
        label = source->name;
    FUN_140044040(logger, label, 0);
    return 0;
}
}   // namespace f4m_1425da4b0

// @f4 0x1425da620
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425da620 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_1430495d8[];
extern void* DAT_143049610[];
extern const char DAT_143049618[];
extern void* DAT_1430495a0[];
}
extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_1425da9a0();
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

typedef std::function<void(BNetResult, uint64_t, const BSExternalServerStatusInfo&)> Fn_1425da620;

struct AsyncOp_1425da620 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425da620() {}
    AsyncOp_1425da620(const AsyncOp_1425da620& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425da620() { FUN_142597100(this); }
};

struct CallbackSub_1425da620 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425da620() : m00(0), m08(0) {}
};

struct BaseCallback_1425da620 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_1425da620 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425da620 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425da620()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    ~BaseCallback_1425da620() { vtbl = DAT_143038348; }
};

struct MidCallback_1425da620 : public BaseCallback_1425da620 {
    ~MidCallback_1425da620() {
        vtbl = DAT_1430495a0;
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425da620 : public MidCallback_1425da620 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425da620(void* obj, void (*handler)()) : MidCallback_1425da620() {
        vtbl = DAT_1430495d8;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425da620 {
    const char* pData;
    BSFixedString_1425da620() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425da620 {
    void* vtbl;
    AsyncOp_1425da620 kOp;
    int64_t iTimestamp;
    BSFixedString_1425da620 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425da620(const AsyncOp_1425da620& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425da620() {}
};

struct BSAsyncRequest_1425da620 : public BSAsyncRequestBase_1425da620 {
    Fn_1425da620 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425da620&& SetVtbl(Fn_1425da620&& arCb) { vtbl = DAT_143049610; return std::move(arCb); }
    BSAsyncRequest_1425da620(const AsyncOp_1425da620& arOp, Fn_1425da620&& arCb)
        : BSAsyncRequestBase_1425da620(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425da620 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425da620 CallbackBind_t;
typedef BSPlatform::Fn_1425da620 Fn_t;
extern BSPlatform::AsyncOp_1425da620 FUN_1426141b0(int32_t env, const BSPlatform::BaseCallback_1425da620& cb);

namespace BSPlatform {

struct BSCoreServicesManager {
    Platform_1425da620* pPlatform;
    int32_t iEnv;
    uint64_t GetExternalServerStatusAsync(Fn_t aCallback);
};

// Submits GetExternalServerStatusAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425da620
uint64_t BSCoreServicesManager::GetExternalServerStatusAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp_1425da620 op = FUN_1426141b0(iEnv, CallbackBind_t(this, (void(*)())FUN_1425da9a0));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425da620* pReq = new BSAsyncRequest_1425da620(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_143049618);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425da620
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425da9a0
#pragma push_macro("creationClubService")
#pragma push_macro("freeStringStorage")
#pragma push_macro("modsService")
#pragma push_macro("orphanStringIterators")
namespace f4m_1425da9a0 {
#define creationClubService DAT_143049640
#define modsService DAT_142d20320
#define orphanStringIterators DAT_142c176f8
#define freeStringStorage DAT_1465a34c0
extern const char creationClubService[], modsService[];
extern void (*orphanStringIterators)(std::_Container_base0*);
extern void (*freeStringStorage)(void*);
namespace bnet {
enum BNetError : uint64_t { kSuccess = 0 };
class HttpResponseInfo;
template <class T> class UniquePtr {
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

template <size_t N> class FixedString : public std::_Container_base0 {
public:
    char* first;
    char* last;
    char* limit;
    size_t length;
    char buffer[N];
    const char* c_str() const { return (limit - first) == 0 ? buffer : first; }
    __forceinline ~FixedString() {
        if (first) {
            orphanStringIterators(this);
            freeStringStorage(first);
            first = 0; last = 0; limit = 0;
        }
    }
};
namespace Status {
class ExtServerStatusResult {
public:
    class StatusEntry {
    public:
        enum Value { kUnknown = 2 };
        FixedString<56> service;
        Value status;
        FixedString<64> description;
        StatusEntry(const StatusEntry&);
    };
    StatusEntry* first;
    StatusEntry* last;
    StatusEntry* limit;
    size_t count;
    StatusEntry buffer[1];
    const StatusEntry* begin() const { return first == last ? buffer : first; }
};
}
}

namespace BSPlatform {
enum BNetResult { kSuccess = 0 };
struct BSExternalServerStatusInfo {
    enum Status { kUnknown = 2 };
    Status creationClub;
    Status mods;
};
BNetResult GetBNetResult(bnet::BNetError);
BSExternalServerStatusInfo::Status GetBNetExtServerStatus(bnet::Status::ExtServerStatusResult::StatusEntry::Value);
class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t, bnet::BNetError, const bnet::HttpResponseInfo&);
};
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    unsigned char asyncProxy[32];
    int64_t iCreateTime;
    BSFixedString sName;
    unsigned uNameCrc32;
};
template <class Callback> class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Callback callback;
};
class BSBethesdaPlatform {
    friend class BSCoreServicesManager;
    BSAsyncRequestBase* GetRequest(uint64_t) const;
public:
    bool DeleteRequest(uint64_t);
};
class BSCoreServicesManager {
    BSBethesdaPlatform* pParent;
    void OnGetExternalServerStatus(uint64_t, bnet::UniquePtr<bnet::Status::ExtServerStatusResult>&&, bnet::BNetError, const bnet::HttpResponseInfo&);
};

// src: symbol map
void BSCoreServicesManager::OnGetExternalServerStatus(uint64_t aOperationId, bnet::UniquePtr<bnet::Status::ExtServerStatusResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* base = pParent->GetRequest(aOperationId);
    if (base) {
        typedef std::function<void(BNetResult, uint64_t, const BSExternalServerStatusInfo&)> Callback;
        BSAsyncRequest<Callback>* request = dynamic_cast<BSAsyncRequest<Callback>*>(base);
        if (request) {
            BNetResult result = GetBNetResult(aeErrorCode);
            BSExternalServerStatusInfo status = { BSExternalServerStatusInfo::kUnknown, BSExternalServerStatusInfo::kUnknown };
            if (aspResult.m_ptr && result == kSuccess) {
                typedef bnet::Status::ExtServerStatusResult::StatusEntry Entry;
                size_t count = aspResult.m_ptr->count;
                const Entry* it = aspResult.m_ptr->begin();
                const Entry* end = it + count;
                for (; it != end; ++it) {
                    Entry entry(*it);
                    if (!_stricmp(creationClubService, entry.service.c_str()))
                        status.creationClub = GetBNetExtServerStatus(entry.status);
                    else if (!_stricmp(modsService, entry.service.c_str()))
                        status.mods = GetBNetExtServerStatus(entry.status);
                }
            }
            if (request->callback)
                request->callback(result, aOperationId, status);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace f4m_1425da9a0
#pragma pop_macro("creationClubService")
#pragma pop_macro("freeStringStorage")
#pragma pop_macro("modsService")
#pragma pop_macro("orphanStringIterators")

// @f4 0x1425dad40
namespace f4m_1425dad40 {
// src: PC_PDB_2019 0x1425cb270
// Self-contained minimal MATCH source for the library claim (our own code only).
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* cbuffer, uint32_t* fence);
void* FUN_141b0efd0(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_143049698[];

struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { ~FuncBase(); uint8_t pad[0x18]; FuncImpl* impl; };
struct Func : FuncBase { __forceinline Func(const void* lambda); };

Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_143049698;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}

Func* Construct_1425dad40(Func* self, const void* lambda) {
    self->Func::Func(lambda);
    return self;
}
}   // namespace f4m_1425dad40

// @f4 0x1425dae10
namespace f4m_1425dae10 {
// src: PC_PDB_2019 0x1425cb270
// Self-contained minimal MATCH source for the library claim (our own code only).
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

namespace std { __declspec(noreturn) __declspec(dllimport) void _Xbad_alloc(); }

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* cbuffer, uint32_t* fence);
void* FUN_141b0efd0(void* cbuffer, uint64_t size, uint32_t align, bool zero);
extern "C" uint8_t DAT_1430496d8[];

struct FuncImpl { void* vtable; uint64_t a, b, c; };
struct FuncBase { ~FuncBase(); uint8_t pad[0x18]; FuncImpl* impl; };
struct Func : FuncBase { __forceinline Func(const void* lambda); };

Func::Func(const void* lambda) {
    if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* p = (FuncImpl*)FUN_141b0efd0(DAT_1438cc980, 0x20, 0, false);
    if (!p) std::_Xbad_alloc();
    p->vtable = DAT_1430496d8;
    p->a = *(const uint64_t*)lambda;
    p->b = *(const uint64_t*)((const uint8_t*)lambda + 8);
    impl = p;
}

Func* Construct_1425dae10(Func* self, const void* lambda) {
    self->Func::Func(lambda);
    return self;
}
}   // namespace f4m_1425dae10

// @f4 0x1425daf20
namespace f4m_1425daf20 {
extern "C" {
    void FUN_1425db380(void*);
    bool FUN_14259b540(const char*, const char*, const char*, int);
    extern const char DAT_143038420[];
}

struct UniquePtr_1425daf20 {
    void* m_ptr;
    void (*m_deleter)(void*);

    UniquePtr_1425daf20(void* ptr, void (*deleter)(void*)) : m_ptr(ptr), m_deleter(deleter) {
        if (!(m_ptr == 0 || m_deleter != 0)) {
            if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", DAT_143038420, 90)) {
                __debugbreak();
            }
        }
    }
    ~UniquePtr_1425daf20();
};

UniquePtr_1425daf20 FUN_1425daf20(void* ptr) {
    return UniquePtr_1425daf20(ptr, &FUN_1425db380);
}
}   // namespace f4m_1425daf20

// @f4 0x1425daf80
namespace f4m_1425daf80 {
// src: PC_PDB_2019 0x1425daf80
// CallbackFactory::Create: allocate, placement-copy BoundCallback, wrap with UniquePtrFactory::Create.
extern void *(*DAT_1465a34b8)(unsigned int size);
extern void *DAT_143049550;
void FUN_1425dbe50(void *dst, const void *src);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundCallback {
	void *vtable;
	char base[0x450];
	unsigned long long first;
	unsigned long long second;

	static void *operator new(unsigned long long size) throw()
	{
		return DAT_1465a34b8((unsigned int)size);
	}
	static void operator delete(void *memory)
	{
		FreeDefaultAlignedAllocation(memory);
	}

	BoundCallback(const BoundCallback &source)
	{
		FUN_1425dbe50(this, &source);
		vtable = &DAT_143049550;
		first = source.first;
		second = source.second;
	}
};

struct UniquePtr {
	void *ptr;
	void *deleter;
	~UniquePtr()
	{
		if (ptr)
			FreeDefaultAlignedAllocation(ptr);
	}
};

UniquePtr FUN_1425daf20(BoundCallback *object);

UniquePtr FUN_1425daf80(const BoundCallback &source)
{
	void *memory = BoundCallback::operator new(sizeof(BoundCallback));
	BoundCallback *object = ::new (memory) BoundCallback(source);
	return FUN_1425daf20(object);
}
}   // namespace f4m_1425daf80
