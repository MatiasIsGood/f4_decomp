// src/f4staging/f4blk_142580000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x142581720
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142581720 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b718[];
extern void* DAT_14303b678[];
extern const char DAT_14303b748[];
extern void* DAT_14303b6e0[];
}
extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_142583f90();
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

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Fn_142581720;

struct AsyncOp_142581720 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_142581720() {}
    AsyncOp_142581720(const AsyncOp_142581720& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_142581720() { FUN_142597100(this); }
};

struct CallbackSub_142581720 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_142581720() : m00(0), m08(0) {}
};

struct BaseCallback_142581720 {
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
    CallbackSub_142581720 s1;
    uint8_t pad48[0x200];
    CallbackSub_142581720 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_142581720()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    ~BaseCallback_142581720() { vtbl = DAT_143038348; }
};

struct MidCallback_142581720 : public BaseCallback_142581720 {
    ~MidCallback_142581720() {
        vtbl = DAT_14303b6e0;
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_142581720 : public MidCallback_142581720 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_142581720(void* obj, void (*handler)()) : MidCallback_142581720() {
        vtbl = DAT_14303b718;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_142581720 {
    const char* pData;
    BSFixedString_142581720() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_142581720 {
    void* vtbl;
    AsyncOp_142581720 kOp;
    int64_t iTimestamp;
    BSFixedString_142581720 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_142581720(const AsyncOp_142581720& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_142581720() {}
};

struct BSAsyncRequest_142581720 : public BSAsyncRequestBase_142581720 {
    Fn_142581720 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_142581720&& SetVtbl(Fn_142581720&& arCb) { vtbl = DAT_14303b678; return std::move(arCb); }
    BSAsyncRequest_142581720(const AsyncOp_142581720& arOp, Fn_142581720&& arCb)
        : BSAsyncRequestBase_142581720(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_142581720 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_142581720 CallbackBind_t;
typedef BSPlatform::Fn_142581720 Fn_t;
extern BSPlatform::AsyncOp_142581720 FUN_1425e4230(const BSPlatform::BaseCallback_142581720& cb);

namespace BSPlatform {

struct AccountMgr_142581720 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform_142581720* pPlatform;
    AccountMgr_142581720* pAccountMgr;
    uint64_t GetFeaturedContentListAsync(Fn_t aCallback);
};

// Submits GetFeaturedContentListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142581720
uint64_t BSModsManager::GetFeaturedContentListAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true)) {
        AsyncOp_142581720 op = FUN_1425e4230(CallbackBind_t(this, (void(*)())FUN_142583f90));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_142581720* pReq = new BSAsyncRequest_142581720(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b748);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_142581720
#pragma pop_macro("_VARIADIC_MAX")
