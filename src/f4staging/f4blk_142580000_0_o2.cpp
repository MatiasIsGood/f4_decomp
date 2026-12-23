// src/f4staging/f4blk_142580000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x142580360
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142580360 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b330[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b5f0[];
}
extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_142583400();
extern void FUN_1425837a0();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);
extern int32_t FUN_14259be40(int32_t eType);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t)> Fn_142580360;

struct AsyncOp_142580360 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_142580360() {}
    AsyncOp_142580360(const AsyncOp_142580360& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_142580360() { FUN_142597100(this); }
};

struct CallbackSub_142580360 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_142580360() : m00(0), m08(0) {}
};

struct BaseCallback_142580360 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_142580360 s1;
    uint8_t pad40[0x200];
    CallbackSub_142580360 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_142580360()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_142580360() { vtbl = DAT_143038348; }
};

struct CallbackBind_142580360 : public BaseCallback_142580360 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_142580360(void* obj, void (*handler)()) : BaseCallback_142580360() {
        vtbl = DAT_14303b330;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_142580360 {
    const char* pData;
    BSFixedString_142580360() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_142580360 {
    void* vtbl;
    AsyncOp_142580360 kOp;
    int64_t iTimestamp;
    BSFixedString_142580360 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_142580360(const AsyncOp_142580360& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_142580360() {}
};

struct BSAsyncRequest_142580360 : public BSAsyncRequestBase_142580360 {
    Fn_142580360 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_142580360&& SetVtbl(Fn_142580360&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_142580360(const AsyncOp_142580360& arOp, Fn_142580360&& arCb)
        : BSAsyncRequestBase_142580360(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_142580360 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_142580360 CallbackBind_t;
typedef BSPlatform::Fn_142580360 Fn_t;
extern BSPlatform::AsyncOp_142580360 FUN_1425e3340(void* sess, const char* apId, const char* apReason, int32_t eFlag, const BSPlatform::BaseCallback_142580360& cb);

namespace BSPlatform {

struct AccountMgr_142580360 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform_142580360* pPlatform;
    AccountMgr_142580360* pAccountMgr;
    uint64_t FlagContentAsync(const char* apId, int32_t eType, const char* apReason, Fn_t aCallback);
};

// Submits FlagContentAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142580360
uint64_t BSModsManager::FlagContentAsync(const char* apId, int32_t eType, const char* apReason, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true) && apId && *apId) {
        AsyncOp_142580360 op = FUN_1425e3340(pAccountMgr->GetSession(), apId, apReason, FUN_14259be40(eType), CallbackBind_t(this, (void(*)())FUN_1425837a0));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_142580360* pReq = new BSAsyncRequest_142580360(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b5f0);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_142580360
#pragma pop_macro("_VARIADIC_MAX")
