// src/f4staging/f4blk_142570000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x14257e010
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257e010 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b3b8[];
extern void* DAT_14303b3f0[];
extern const char DAT_14303b3f8[];
extern void* DAT_14303b380[];
}
extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_142583400();
extern void FUN_142582bf0();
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

typedef std::function<void(BNetResult, uint64_t, const BSUserContent&)> Fn_14257e010;

struct AsyncOp_14257e010 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257e010() {}
    AsyncOp_14257e010(const AsyncOp_14257e010& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_14257e010() { FUN_142597100(this); }
};

struct CallbackSub_14257e010 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257e010() : m00(0), m08(0) {}
};

struct BaseCallback_14257e010 {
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
    CallbackSub_14257e010 s1;
    uint8_t pad48[0x200];
    CallbackSub_14257e010 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_14257e010()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    ~BaseCallback_14257e010() { vtbl = DAT_143038348; }
};

struct MidCallback_14257e010 : public BaseCallback_14257e010 {
    ~MidCallback_14257e010() {
        vtbl = DAT_14303b380;
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_14257e010 : public MidCallback_14257e010 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257e010(void* obj, void (*handler)()) : MidCallback_14257e010() {
        vtbl = DAT_14303b3b8;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_14257e010 {
    const char* pData;
    BSFixedString_14257e010() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_14257e010 {
    void* vtbl;
    AsyncOp_14257e010 kOp;
    int64_t iTimestamp;
    BSFixedString_14257e010 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257e010(const AsyncOp_14257e010& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257e010() {}
};

struct BSAsyncRequest_14257e010 : public BSAsyncRequestBase_14257e010 {
    Fn_14257e010 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_14257e010&& SetVtbl(Fn_14257e010&& arCb) { vtbl = DAT_14303b3f0; return std::move(arCb); }
    BSAsyncRequest_14257e010(const AsyncOp_14257e010& arOp, Fn_14257e010&& arCb)
        : BSAsyncRequestBase_14257e010(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257e010 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_14257e010 CallbackBind_t;
typedef BSPlatform::Fn_14257e010 Fn_t;
extern BSPlatform::AsyncOp_14257e010 FUN_1425e3860(void* sess, const char* apId, const BSPlatform::BaseCallback_14257e010& cb);

namespace BSPlatform {

struct AccountMgr_14257e010 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform_14257e010* pPlatform;
    AccountMgr_14257e010* pAccountMgr;
    uint64_t GetUGCAsync(const char* apId, Fn_t aCallback);
};

// Submits GetUGCAsync request and registers its completion callback.
// src: PC_PDB_2019 0x14257e010
uint64_t BSModsManager::GetUGCAsync(const char* apId, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true) && apId && *apId) {
        AsyncOp_14257e010 op = FUN_1425e3860(pAccountMgr->GetSession(), apId, CallbackBind_t(this, (void(*)())FUN_142582bf0));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257e010* pReq = new BSAsyncRequest_14257e010(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b3f8);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257e010
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257e380
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257e380 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b330[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b418[];
}

extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_142582d50();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_14257e380;

struct AsyncOp_14257e380 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257e380() {}
    AsyncOp_14257e380(const AsyncOp_14257e380& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_14257e380() { FUN_142597100(this); }
};

struct CallbackSub_14257e380 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257e380() : m00(0), m08(0) {}
};

struct BaseCallback_14257e380 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_14257e380 s1;
    uint8_t pad40[0x200];
    CallbackSub_14257e380 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_14257e380()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_14257e380() { vtbl = DAT_143038348; }
};

struct CallbackBind_14257e380 : public BaseCallback_14257e380 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257e380(void* obj, void (*handler)()) : BaseCallback_14257e380() {
        vtbl = DAT_14303b330; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_14257e380 {
    const char* pData;
    BSFixedString_14257e380() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_14257e380 {
    void* vtbl;
    AsyncOp_14257e380 kOp;
    int64_t iTimestamp;
    BSFixedString_14257e380 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257e380(const AsyncOp_14257e380& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257e380() {}
};

struct BSAsyncRequest_14257e380 : public BSAsyncRequestBase_14257e380 {
    Func_14257e380 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_14257e380&& SetVtbl(Func_14257e380&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257e380(const AsyncOp_14257e380& arOp, Func_14257e380&& arCb)
        : BSAsyncRequestBase_14257e380(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257e380 { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr_14257e380 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager_14257e380 {
    Platform_14257e380* pPlatform;
    AccountMgr_14257e380* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func_14257e380 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_14257e380 FUN_1425e2e80(void* session, const char* apStr, const BSPlatform::BaseCallback_14257e380& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257e380
uint64_t Manager_14257e380::SubmitAsync(const char* apContentId, Func_14257e380 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp_14257e380 op = FUN_1425e2e80(pAccountMgr->GetSession(), apContentId, CallbackBind_14257e380(this, FUN_142582d50));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257e380* pReq = new BSAsyncRequest_14257e380(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b418);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257e380
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257efb0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257efb0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b510[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b560[];
extern void* DAT_14303b4d8[];
}
extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_1425831d0();
extern void* FUN_1400030d0(size_t size);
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

typedef std::function<void(BNetResult, uint64_t)> Fn_14257efb0;

struct AsyncOp_14257efb0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257efb0() {}
    AsyncOp_14257efb0(const AsyncOp_14257efb0& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_14257efb0() { FUN_142597100(this); }
};

struct CallbackSub_14257efb0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257efb0() : m00(0), m08(0) {}
};

struct BaseCallback_14257efb0 {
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
    CallbackSub_14257efb0 s1;
    uint8_t pad48[0x200];
    CallbackSub_14257efb0 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_14257efb0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    ~BaseCallback_14257efb0() { vtbl = DAT_143038348; }
};

struct MidCallback_14257efb0 : public BaseCallback_14257efb0 {
    ~MidCallback_14257efb0() {
        vtbl = DAT_14303b4d8;
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_14257efb0 : public MidCallback_14257efb0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257efb0(void* obj, void (*handler)()) : MidCallback_14257efb0() {
        vtbl = DAT_14303b510;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_14257efb0 {
    const char* pData;
    BSFixedString_14257efb0() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_14257efb0 {
    void* vtbl;
    AsyncOp_14257efb0 kOp;
    int64_t iTimestamp;
    BSFixedString_14257efb0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257efb0(const AsyncOp_14257efb0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257efb0() {}
};

struct BSAsyncRequest_14257efb0 : public BSAsyncRequestBase_14257efb0 {
    Fn_14257efb0 kCallback;
    __forceinline void* operator new(size_t sz) { return FUN_1400030d0(sz); }
    void operator delete(void* p);
    Fn_14257efb0&& SetVtbl(Fn_14257efb0&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257efb0(const AsyncOp_14257efb0& arOp, Fn_14257efb0&& arCb)
        : BSAsyncRequestBase_14257efb0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257efb0 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_14257efb0 CallbackBind_t;
typedef BSPlatform::Fn_14257efb0 Fn_t;
extern BSPlatform::AsyncOp_14257efb0 FUN_1425e3170(void* sess, const char* url, size_t sz1, uint8_t* buf, size_t sz2, const BSPlatform::BaseCallback_14257efb0& cb);

namespace BSPlatform {

struct AccountMgr_14257efb0 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform_14257efb0* pPlatform;
    AccountMgr_14257efb0* pAccountMgr;
    uint64_t DownloadImageAsync(const char* apUrl, uint8_t* apBuf, size_t aBufSize, Fn_t aCallback);
};

// Submits DownloadImageAsync request and registers its completion callback.
// src: PC_PDB_2019 0x14257efb0
uint64_t BSModsManager::DownloadImageAsync(const char* apUrl, uint8_t* apBuf, size_t aBufSize, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true) && apUrl && *apUrl && apBuf && aBufSize) {
        AsyncOp_14257efb0 op = FUN_1425e3170(pAccountMgr->GetSession(), apUrl, aBufSize, apBuf, aBufSize, CallbackBind_t(this, (void(*)())FUN_1425831d0));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257efb0* pReq = new BSAsyncRequest_14257efb0(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b560);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257efb0
#pragma pop_macro("_VARIADIC_MAX")
