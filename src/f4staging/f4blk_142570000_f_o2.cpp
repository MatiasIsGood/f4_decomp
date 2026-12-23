// src/f4staging/f4blk_142570000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x14257f320
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257f320 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b330[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b580[];
}

extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_142583310();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_14257f320;

struct AsyncOp_14257f320 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257f320() {}
    AsyncOp_14257f320(const AsyncOp_14257f320& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_14257f320() { FUN_142597100(this); }
};

struct CallbackSub_14257f320 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257f320() : m00(0), m08(0) {}
};

struct BaseCallback_14257f320 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_14257f320 s1;
    uint8_t pad40[0x200];
    CallbackSub_14257f320 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_14257f320()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_14257f320() { vtbl = DAT_143038348; }
};

struct CallbackBind_14257f320 : public BaseCallback_14257f320 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257f320(void* obj, void (*handler)()) : BaseCallback_14257f320() {
        vtbl = DAT_14303b330; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_14257f320 {
    const char* pData;
    BSFixedString_14257f320() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_14257f320 {
    void* vtbl;
    AsyncOp_14257f320 kOp;
    int64_t iTimestamp;
    BSFixedString_14257f320 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257f320(const AsyncOp_14257f320& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257f320() {}
};

struct BSAsyncRequest_14257f320 : public BSAsyncRequestBase_14257f320 {
    Func_14257f320 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_14257f320&& SetVtbl(Func_14257f320&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257f320(const AsyncOp_14257f320& arOp, Func_14257f320&& arCb)
        : BSAsyncRequestBase_14257f320(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257f320 { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr_14257f320 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager_14257f320 {
    Platform_14257f320* pPlatform;
    AccountMgr_14257f320* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func_14257f320 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_14257f320 FUN_1425e4f30(void* session, const char* apStr, const BSPlatform::BaseCallback_14257f320& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257f320
uint64_t Manager_14257f320::SubmitAsync(const char* apContentId, Func_14257f320 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp_14257f320 op = FUN_1425e4f30(pAccountMgr->GetSession(), apContentId, CallbackBind_14257f320(this, FUN_142583310));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257f320* pReq = new BSAsyncRequest_14257f320(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b580);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257f320
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257f650
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257f650 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b330[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b598[];
}

extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_142583400();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_14257f650;

struct AsyncOp_14257f650 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257f650() {}
    AsyncOp_14257f650(const AsyncOp_14257f650& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_14257f650() { FUN_142597100(this); }
};

struct CallbackSub_14257f650 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257f650() : m00(0), m08(0) {}
};

struct BaseCallback_14257f650 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_14257f650 s1;
    uint8_t pad40[0x200];
    CallbackSub_14257f650 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_14257f650()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_14257f650() { vtbl = DAT_143038348; }
};

struct CallbackBind_14257f650 : public BaseCallback_14257f650 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257f650(void* obj, void (*handler)()) : BaseCallback_14257f650() {
        vtbl = DAT_14303b330; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_14257f650 {
    const char* pData;
    BSFixedString_14257f650() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_14257f650 {
    void* vtbl;
    AsyncOp_14257f650 kOp;
    int64_t iTimestamp;
    BSFixedString_14257f650 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257f650(const AsyncOp_14257f650& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257f650() {}
};

struct BSAsyncRequest_14257f650 : public BSAsyncRequestBase_14257f650 {
    Func_14257f650 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_14257f650&& SetVtbl(Func_14257f650&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257f650(const AsyncOp_14257f650& arOp, Func_14257f650&& arCb)
        : BSAsyncRequestBase_14257f650(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257f650 { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr_14257f650 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager_14257f650 {
    Platform_14257f650* pPlatform;
    AccountMgr_14257f650* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func_14257f650 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_14257f650 FUN_1425e5450(void* session, const char* apStr, const BSPlatform::BaseCallback_14257f650& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257f650
uint64_t Manager_14257f650::SubmitAsync(const char* apContentId, Func_14257f650 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp_14257f650 op = FUN_1425e5450(pAccountMgr->GetSession(), apContentId, CallbackBind_14257f650(this, FUN_142583400));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257f650* pReq = new BSAsyncRequest_14257f650(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b598);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257f650
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257f980
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257f980 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b330[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b5b0[];
}

extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_1425834f0();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_14257f980;

struct AsyncOp_14257f980 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257f980() {}
    AsyncOp_14257f980(const AsyncOp_14257f980& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_14257f980() { FUN_142597100(this); }
};

struct CallbackSub_14257f980 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257f980() : m00(0), m08(0) {}
};

struct BaseCallback_14257f980 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_14257f980 s1;
    uint8_t pad40[0x200];
    CallbackSub_14257f980 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_14257f980()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_14257f980() { vtbl = DAT_143038348; }
};

struct CallbackBind_14257f980 : public BaseCallback_14257f980 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257f980(void* obj, void (*handler)()) : BaseCallback_14257f980() {
        vtbl = DAT_14303b330; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_14257f980 {
    const char* pData;
    BSFixedString_14257f980() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_14257f980 {
    void* vtbl;
    AsyncOp_14257f980 kOp;
    int64_t iTimestamp;
    BSFixedString_14257f980 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257f980(const AsyncOp_14257f980& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257f980() {}
};

struct BSAsyncRequest_14257f980 : public BSAsyncRequestBase_14257f980 {
    Func_14257f980 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_14257f980&& SetVtbl(Func_14257f980&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257f980(const AsyncOp_14257f980& arOp, Func_14257f980&& arCb)
        : BSAsyncRequestBase_14257f980(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257f980 { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr_14257f980 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager_14257f980 {
    Platform_14257f980* pPlatform;
    AccountMgr_14257f980* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func_14257f980 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_14257f980 FUN_1425e3410(void* session, const char* apStr, const BSPlatform::BaseCallback_14257f980& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257f980
uint64_t Manager_14257f980::SubmitAsync(const char* apContentId, Func_14257f980 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp_14257f980 op = FUN_1425e3410(pAccountMgr->GetSession(), apContentId, CallbackBind_14257f980(this, FUN_1425834f0));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257f980* pReq = new BSAsyncRequest_14257f980(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b5b0);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257f980
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257fcb0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257fcb0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b330[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b5c8[];
}

extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_1425835e0();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_14257fcb0;

struct AsyncOp_14257fcb0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257fcb0() {}
    AsyncOp_14257fcb0(const AsyncOp_14257fcb0& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_14257fcb0() { FUN_142597100(this); }
};

struct CallbackSub_14257fcb0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257fcb0() : m00(0), m08(0) {}
};

struct BaseCallback_14257fcb0 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_14257fcb0 s1;
    uint8_t pad40[0x200];
    CallbackSub_14257fcb0 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_14257fcb0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_14257fcb0() { vtbl = DAT_143038348; }
};

struct CallbackBind_14257fcb0 : public BaseCallback_14257fcb0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257fcb0(void* obj, void (*handler)()) : BaseCallback_14257fcb0() {
        vtbl = DAT_14303b330; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_14257fcb0 {
    const char* pData;
    BSFixedString_14257fcb0() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_14257fcb0 {
    void* vtbl;
    AsyncOp_14257fcb0 kOp;
    int64_t iTimestamp;
    BSFixedString_14257fcb0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257fcb0(const AsyncOp_14257fcb0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257fcb0() {}
};

struct BSAsyncRequest_14257fcb0 : public BSAsyncRequestBase_14257fcb0 {
    Func_14257fcb0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_14257fcb0&& SetVtbl(Func_14257fcb0&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257fcb0(const AsyncOp_14257fcb0& arOp, Func_14257fcb0&& arCb)
        : BSAsyncRequestBase_14257fcb0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257fcb0 { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr_14257fcb0 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager_14257fcb0 {
    Platform_14257fcb0* pPlatform;
    AccountMgr_14257fcb0* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func_14257fcb0 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_14257fcb0 FUN_1425e5000(void* session, const char* apStr, const BSPlatform::BaseCallback_14257fcb0& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257fcb0
uint64_t Manager_14257fcb0::SubmitAsync(const char* apContentId, Func_14257fcb0 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp_14257fcb0 op = FUN_1425e5000(pAccountMgr->GetSession(), apContentId, CallbackBind_14257fcb0(this, FUN_1425835e0));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257fcb0* pReq = new BSAsyncRequest_14257fcb0(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b5c8);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257fcb0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257fff0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257fff0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b330[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b5e0[];
}

extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_1425836d0();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_14257fff0;

struct AsyncOp_14257fff0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257fff0() {}
    AsyncOp_14257fff0(const AsyncOp_14257fff0& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_14257fff0() { FUN_142597100(this); }
};

struct CallbackSub_14257fff0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257fff0() : m00(0), m08(0) {}
};

struct BaseCallback_14257fff0 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_14257fff0 s1;
    uint8_t pad40[0x200];
    CallbackSub_14257fff0 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_14257fff0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_14257fff0() { vtbl = DAT_143038348; }
};

struct CallbackBind_14257fff0 : public BaseCallback_14257fff0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257fff0(void* obj, void (*handler)()) : BaseCallback_14257fff0() {
        vtbl = DAT_14303b330; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_14257fff0 {
    const char* pData;
    BSFixedString_14257fff0() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_14257fff0 {
    void* vtbl;
    AsyncOp_14257fff0 kOp;
    int64_t iTimestamp;
    BSFixedString_14257fff0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257fff0(const AsyncOp_14257fff0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257fff0() {}
};

struct BSAsyncRequest_14257fff0 : public BSAsyncRequestBase_14257fff0 {
    Func_14257fff0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_14257fff0&& SetVtbl(Func_14257fff0&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257fff0(const AsyncOp_14257fff0& arOp, Func_14257fff0&& arCb)
        : BSAsyncRequestBase_14257fff0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257fff0 { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr_14257fff0 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager_14257fff0 {
    Platform_14257fff0* pPlatform;
    AccountMgr_14257fff0* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, int32_t aiVal, Func_14257fff0 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_14257fff0 FUN_1425e4bc0(void* session, const char* apStr, int32_t aiVal, const BSPlatform::BaseCallback_14257fff0& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257fff0
uint64_t Manager_14257fff0::SubmitAsync(const char* apContentId, int32_t aiVal, Func_14257fff0 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp_14257fff0 op = FUN_1425e4bc0(pAccountMgr->GetSession(), apContentId, aiVal, CallbackBind_14257fff0(this, FUN_1425836d0));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257fff0* pReq = new BSAsyncRequest_14257fff0(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b5e0);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257fff0
#pragma pop_macro("_VARIADIC_MAX")
