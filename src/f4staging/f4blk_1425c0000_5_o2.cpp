// src/f4staging/f4blk_1425c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "BSTArray.h"
#include <functional>

// @f4 0x1425c52e0
namespace f4m_1425c52e0 {
extern "C" __declspec(dllimport) void DAT_143048ad8(void*, int);
extern uint8_t DAT_143048ab8[];
bool FUN_1425b28d0(const void*, bool);

struct Parent {
    uint8_t pad[0xa];
    uint8_t flag; // +0xa
};

struct Manager {
    Parent* pParent;       // +0x0
    void* pAccountManager; // +0x8
    uint8_t pad[0x20];     // +0x10
};

struct Callback {
    void* vftable;     // +0x0
    void* context;     // +0x8
    uint8_t pad[0x8];  // +0x10
    void* self;        // +0x18
};

int FUN_1425c52e0(Manager* self)
{
    int eresult = 4;
    try {
        if (self->pParent && self->pParent->flag && self->pAccountManager && FUN_1425b28d0(self->pAccountManager, true)) {
            Callback cb;
            cb.vftable = DAT_143048ab8;
            cb.context = &eresult;
            cb.self = &cb.vftable;
            DAT_143048ad8(&cb, 0);
            return 2;
        }
    } catch (...) {
        throw;
    }
    return 7;
}
}   // namespace f4m_1425c52e0

// @f4 0x1425c5360
namespace f4m_1425c5360 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(bool flag);
};

struct Holder
{
    uint8_t unknown000[0x18];
    VirtualObject* object;
};

int64_t FUN_1425c5360(void* context, Holder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        object->unknown020((void*)object != (void*)holder);
        holder->object = NULL;
    }
    object = holder->object;
    if (object != NULL)
    {
        object->unknown020((void*)object != (void*)holder);
        holder->object = NULL;
    }
    return -1;
}
}   // namespace f4m_1425c5360

// @f4 0x1425c53c0
namespace f4m_1425c53c0 {
extern "C" __declspec(dllimport) void DAT_143048b18(void*, int);
extern uint8_t DAT_143048af8[];
bool FUN_1425b28d0(const void*, bool);

struct Parent {
    uint8_t pad[0xa];
    uint8_t flag; // +0xa
};

struct Manager {
    Parent* pParent;       // +0x0
    void* pAccountManager; // +0x8
    uint8_t pad[0x20];     // +0x10
};

struct Callback {
    void* vftable;     // +0x0
    void* context;     // +0x8
    uint8_t pad[0x8];  // +0x10
    void* self;        // +0x18
};

int FUN_1425c53c0(Manager* self)
{
    int eresult = 4;
    try {
        if (self->pParent && self->pParent->flag && self->pAccountManager && FUN_1425b28d0(self->pAccountManager, true)) {
            Callback cb;
            cb.vftable = DAT_143048af8;
            cb.context = &eresult;
            cb.self = &cb.vftable;
            DAT_143048b18(&cb, 0);
            return 2;
        }
    } catch (...) {
        throw;
    }
    return 7;
}
}   // namespace f4m_1425c53c0

// @f4 0x1425c5440
namespace f4m_1425c5440 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(bool flag);
};

struct Holder
{
    uint8_t unknown000[0x18];
    VirtualObject* object;
};

int64_t FUN_1425c5440(void* context, Holder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
    {
        object->unknown020((void*)object != (void*)holder);
        holder->object = NULL;
    }
    object = holder->object;
    if (object != NULL)
    {
        object->unknown020((void*)object != (void*)holder);
        holder->object = NULL;
    }
    return -1;
}
}   // namespace f4m_1425c5440

// @f4 0x1425c5b10
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c5b10 {
#define _VARIADIC_MAX 10

extern "C" __declspec(dllimport) int64_t __stdcall _Xtime_get_ticks();

extern uint8_t DAT_1438cc980[];
extern int DAT_1438cce00;
extern uint8_t DAT_143038348[];
extern uint8_t DAT_14303b1d0[];
extern uint8_t DAT_14303b6e0[];
extern uint8_t DAT_143048658[];
extern uint8_t DAT_143048668[];

void FUN_1425c8f10();
bool FUN_1425b28d0(const void*, bool);
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_1425ada40(void*, void*);
void FUN_141b41ca0(void*);
bool FUN_142576fb0(void*, uint64_t, void*);
void FUN_1425c31e0(uint64_t, const char*);
void FUN_142597100(void*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSCreation;
typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> Fn_1425c4160;

struct AsyncOp_1425c4160 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425c4160() {}
    AsyncOp_1425c4160(const AsyncOp_1425c4160& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425c4160() { FUN_142597100(this); }
};

struct CallbackSub_1425c4160 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425c4160() : m00(0), m08(0) {}
};

struct BaseCallback_1425c4160 {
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
    CallbackSub_1425c4160 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425c4160 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425c4160()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    ~BaseCallback_1425c4160() { vtbl = DAT_143038348; }
};

struct MidCallback_1425c4160 : public BaseCallback_1425c4160 {
    ~MidCallback_1425c4160() {
        vtbl = DAT_14303b6e0;
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425c4160 : public MidCallback_1425c4160 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425c4160(void* obj, void (*handler)()) : MidCallback_1425c4160() {
        vtbl = DAT_143048668;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425c4160 {
    const char* pData;
    BSFixedString_1425c4160() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425c4160 {
    void* vtbl;
    AsyncOp_1425c4160 kOp;
    int64_t iTimestamp;
    BSFixedString_1425c4160 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425c4160(const AsyncOp_1425c4160& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425c4160() {}
};

struct BSAsyncRequest_1425c4160 : public BSAsyncRequestBase_1425c4160 {
    Fn_1425c4160 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, (int)sz, 0, 0);
    }
    void operator delete(void* p);
    Fn_1425c4160&& SetVtbl(Fn_1425c4160&& arCb) { vtbl = DAT_143048658; return std::move(arCb); }
    BSAsyncRequest_1425c4160(const AsyncOp_1425c4160& arOp, Fn_1425c4160&& arCb)
        : BSAsyncRequestBase_1425c4160(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425c4160 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

}

typedef BSPlatform::CallbackBind_1425c4160 CallbackBind_t;
typedef BSPlatform::Fn_1425c4160 Fn_t;
extern BSPlatform::AsyncOp_1425c4160 FUN_1425e44f0(void* sess, const BSPlatform::BaseCallback_1425c4160& cb);

namespace BSPlatform {

struct AccountMgr_1425c4160 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSCreationClubManager {
    Platform_1425c4160* pPlatform;
    AccountMgr_1425c4160* pAccountMgr;
    uint64_t FUN_1425c5b10(Fn_t aCallback);
};

uint64_t BSCreationClubManager::FUN_1425c5b10(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true)) {
        AsyncOp_1425c4160 op = FUN_1425e44f0(pAccountMgr->GetSession(), CallbackBind_t(this, (void(*)())FUN_1425c8f10));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425c4160* pReq = new BSAsyncRequest_1425c4160(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, "bnet::Ugc::ListFeaturedCreationClub");
        }
    }
    return uiReqId;
}

}
}   // namespace f4m_1425c5b10
#pragma pop_macro("_VARIADIC_MAX")
