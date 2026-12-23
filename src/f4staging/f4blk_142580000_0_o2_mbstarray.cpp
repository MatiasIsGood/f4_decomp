// src/f4staging/f4blk_142580000_0_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <utility>

// @f4 0x142580720
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142580720 {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern int32_t DAT_1438add90;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void (*DAT_142c176f8)(void*);
extern void (*DAT_1465a34c0)(void*);
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b608[];
extern void* DAT_14303b640[];
extern void* DAT_14303b678[];
extern const char DAT_14303b680[];
}

extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern int32_t FUN_14259bf80(int32_t order);
extern int32_t FUN_14259beb0(int32_t order);
extern int32_t FUN_1425de000();
extern const char* FUN_142596fb0(int32_t platform);
extern void FUN_1425942c0(void* fixedStr, const char* s);
extern const char* FUN_14259f540();
extern void FUN_142594df0(void* fixedStr, const char* s);
extern void FUN_142583870();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

class DynamicMemoryManagementPol;

template <class T, int N, class Alloc>
class BSStringT {
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad0c;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    BSTArray() : Alloc(), BSTArrayBase() {}
};

namespace bnet {

struct BNetVec_1425811a0 {
    char* pBegin;
    char* pEnd;
    char* pCap;

    __forceinline BNetVec_1425811a0() : pBegin(0), pEnd(0), pCap(0) {}
    __forceinline ~BNetVec_1425811a0() {
        if (pBegin) {
            DAT_142c176f8(this);
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
    __forceinline void Clear() {
        DAT_142c176f8(this);
        pEnd = pBegin;
    }
};

template <int N>
struct FixedStringBuf_1425811a0 {
    BNetVec_1425811a0 vec;
    size_t len;
    char buf[N + 1];

    __forceinline FixedStringBuf_1425811a0() : vec(), len(0) {
        buf[0] = '\0';
        vec.Clear();
    }

    __forceinline void Clear() {
        len = 0;
        buf[0] = '\0';
        vec.Clear();
    }
};

namespace _detail {

class UgcFilterInfo {
public:
    uint8_t pad00[0x1180];
    FixedStringBuf_1425811a0<9> platformStr;
    FixedStringBuf_1425811a0<128> productStr;

    UgcFilterInfo();
protected:
    ~UgcFilterInfo();
};

} // namespace _detail

struct UgcPagedFilter_1425811a0 : public _detail::UgcFilterInfo {
    int32_t iSortType;
    int32_t iSortOrder;
    int32_t iPage;
    int32_t iCount;

    __forceinline UgcPagedFilter_1425811a0(int32_t aSortType, int32_t aSortOrder, int32_t aPage, int32_t aCount)
        : _detail::UgcFilterInfo(), iSortType(aSortType), iSortOrder(aSortOrder), iPage(aPage), iCount(aCount) {}
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;

struct BSSearchParams {
    int32_t iPage;
    int32_t iCount;
    int32_t eSearchOrder;
    uint32_t pad0c;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchText;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchAuthor;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;

    BSSearchParams()
        : iPage(1), iCount(500), eSearchOrder(0), sSearchText(), sSearchAuthor(), Categories() {}
    ~BSSearchParams();
};

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Fn_1425811a0;

struct AsyncOp_1425811a0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425811a0() {}
    AsyncOp_1425811a0(const AsyncOp_1425811a0& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425811a0() { FUN_142597100(this); }
};

struct CallbackSub_1425811a0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425811a0() : m00(0), m08(0) {}
};

struct BaseCallback_1425811a0 {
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
    CallbackSub_1425811a0 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425811a0 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425811a0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    ~BaseCallback_1425811a0() { vtbl = DAT_143038348; }
};

struct MidCallback_1425811a0 : public BaseCallback_1425811a0 {
    ~MidCallback_1425811a0() {
        vtbl = DAT_14303b608;
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425811a0 : public MidCallback_1425811a0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425811a0(void* obj, void (*handler)()) : MidCallback_1425811a0() {
        vtbl = DAT_14303b640;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425811a0 {
    const char* pData;
    BSFixedString_1425811a0() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425811a0 {
    void* vtbl;
    AsyncOp_1425811a0 kOp;
    int64_t iTimestamp;
    BSFixedString_1425811a0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425811a0(const AsyncOp_1425811a0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425811a0() {}
};

struct BSAsyncRequest_1425811a0 : public BSAsyncRequestBase_1425811a0 {
    Fn_1425811a0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425811a0&& SetVtbl(Fn_1425811a0&& arCb) { vtbl = DAT_14303b678; return std::move(arCb); }
    BSAsyncRequest_1425811a0(const AsyncOp_1425811a0& arOp, Fn_1425811a0&& arCb)
        : BSAsyncRequestBase_1425811a0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425811a0 {
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
    uint8_t bEditor;
};

struct AccountMgr_1425811a0 {
    uint8_t pad00[0x10];
    void* pSession;
    void* GetSession() const { return pSession; }
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_1425811a0 FUN_1425e3b00(
    void* pSession,
    const bnet::UgcPagedFilter_1425811a0& arFilter,
    const BSPlatform::BaseCallback_1425811a0& arCallback);

namespace BSPlatform {

struct BSModsManager {
    Platform_1425811a0* pPlatform;
    AccountMgr_1425811a0* pAccountMgr;
    uint64_t GetAuthoredContentListAsync(Fn_1425811a0 aCallback);
};

// Submits the GetAuthoredContentListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142580720
uint64_t BSModsManager::GetAuthoredContentListAsync(Fn_1425811a0 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true)) {
        BSSearchParams searchParams;
        int32_t iMax = DAT_1438add90;
        searchParams.iCount = (iMax > 0) ? iMax : 1;

        int32_t page = searchParams.iPage;
        int32_t order = searchParams.eSearchOrder;
        bnet::UgcPagedFilter_1425811a0 filter(
            FUN_14259beb0(order),
            FUN_14259bf80(order),
            page,
            searchParams.iCount);

        if (!pPlatform->bEditor) {
            const char* pPlatformStr = FUN_142596fb0(FUN_1425de000());
            filter.platformStr.Clear();
            FUN_1425942c0(&filter.platformStr, pPlatformStr);
        }

        const char* pProduct = FUN_14259f540();
        if (pProduct && *pProduct) {
            const char* pProduct2 = FUN_14259f540();
            filter.productStr.Clear();
            FUN_142594df0(&filter.productStr, pProduct2);
        }

        AsyncOp_1425811a0 op = FUN_1425e3b00(
            pAccountMgr->GetSession(),
            filter,
            CallbackBind_1425811a0(this, (void(*)())FUN_142583870));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425811a0* pReq = new BSAsyncRequest_1425811a0(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b680);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_142580720
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142580c20
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142580c20 {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern int32_t DAT_1438add90;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void (*DAT_142c176f8)(void*);
extern void (*DAT_1465a34c0)(void*);
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b608[];
extern void* DAT_14303b640[];
extern void* DAT_14303b678[];
extern const char DAT_14303b6a0[];
}

extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern int32_t FUN_14259bf80(int32_t order);
extern int32_t FUN_14259beb0(int32_t order);
extern int32_t FUN_1425de000();
extern const char* FUN_142596fb0(int32_t platform);
extern void FUN_1425942c0(void* fixedStr, const char* s);
extern const char* FUN_14259f540();
extern void FUN_142594df0(void* fixedStr, const char* s);
extern void FUN_142583a70();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

class DynamicMemoryManagementPol;

template <class T, int N, class Alloc>
class BSStringT {
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad0c;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    BSTArray() : Alloc(), BSTArrayBase() {}
};

namespace bnet {

struct BNetVec_1425811a0 {
    char* pBegin;
    char* pEnd;
    char* pCap;

    __forceinline BNetVec_1425811a0() : pBegin(0), pEnd(0), pCap(0) {}
    __forceinline ~BNetVec_1425811a0() {
        if (pBegin) {
            DAT_142c176f8(this);
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
    __forceinline void Clear() {
        DAT_142c176f8(this);
        pEnd = pBegin;
    }
};

template <int N>
struct FixedStringBuf_1425811a0 {
    BNetVec_1425811a0 vec;
    size_t len;
    char buf[N + 1];

    __forceinline FixedStringBuf_1425811a0() : vec(), len(0) {
        buf[0] = '\0';
        vec.Clear();
    }

    __forceinline void Clear() {
        len = 0;
        buf[0] = '\0';
        vec.Clear();
    }
};

namespace _detail {

class UgcFilterInfo {
public:
    uint8_t pad00[0x1180];
    FixedStringBuf_1425811a0<9> platformStr;
    FixedStringBuf_1425811a0<128> productStr;

    UgcFilterInfo();
protected:
    ~UgcFilterInfo();
};

} // namespace _detail

struct UgcPagedFilter_1425811a0 : public _detail::UgcFilterInfo {
    FixedStringBuf_1425811a0<63> extraStr;
    int32_t iSortType;
    int32_t iSortOrder;
    int32_t iPage;
    int32_t iCount;

    __forceinline UgcPagedFilter_1425811a0(int32_t aSortType, int32_t aSortOrder, int32_t aPage, int32_t aCount)
        : _detail::UgcFilterInfo(), extraStr(), iSortType(aSortType), iSortOrder(aSortOrder), iPage(aPage), iCount(aCount) {}
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;

struct BSSearchParams {
    int32_t iPage;
    int32_t iCount;
    int32_t eSearchOrder;
    uint32_t pad0c;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchText;
    BSStringT<char, -1, DynamicMemoryManagementPol> sSearchAuthor;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> Categories;

    BSSearchParams()
        : iPage(1), iCount(500), eSearchOrder(0), sSearchText(), sSearchAuthor(), Categories() {}
    ~BSSearchParams();
};

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Fn_1425811a0;

struct AsyncOp_1425811a0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425811a0() {}
    AsyncOp_1425811a0(const AsyncOp_1425811a0& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425811a0() { FUN_142597100(this); }
};

struct CallbackSub_1425811a0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425811a0() : m00(0), m08(0) {}
};

struct BaseCallback_1425811a0 {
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
    CallbackSub_1425811a0 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425811a0 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425811a0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    ~BaseCallback_1425811a0() { vtbl = DAT_143038348; }
};

struct MidCallback_1425811a0 : public BaseCallback_1425811a0 {
    ~MidCallback_1425811a0() {
        vtbl = DAT_14303b608;
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425811a0 : public MidCallback_1425811a0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425811a0(void* obj, void (*handler)()) : MidCallback_1425811a0() {
        vtbl = DAT_14303b640;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425811a0 {
    const char* pData;
    BSFixedString_1425811a0() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425811a0 {
    void* vtbl;
    AsyncOp_1425811a0 kOp;
    int64_t iTimestamp;
    BSFixedString_1425811a0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425811a0(const AsyncOp_1425811a0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425811a0() {}
};

struct BSAsyncRequest_1425811a0 : public BSAsyncRequestBase_1425811a0 {
    Fn_1425811a0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425811a0&& SetVtbl(Fn_1425811a0&& arCb) { vtbl = DAT_14303b678; return std::move(arCb); }
    BSAsyncRequest_1425811a0(const AsyncOp_1425811a0& arOp, Fn_1425811a0&& arCb)
        : BSAsyncRequestBase_1425811a0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425811a0 {
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
    uint8_t bEditor;
};

struct AccountMgr_1425811a0 {
    uint8_t pad00[0x10];
    void* pSession;
    void* GetSession() const { return pSession; }
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_1425811a0 FUN_1425e4ad0(
    void* pSession,
    const bnet::UgcPagedFilter_1425811a0& arFilter,
    const BSPlatform::BaseCallback_1425811a0& arCallback);

namespace BSPlatform {

struct BSModsManager {
    Platform_1425811a0* pPlatform;
    AccountMgr_1425811a0* pAccountMgr;
    uint64_t GetSubscribedContentListAsync(Fn_1425811a0 aCallback);
};

// Submits GetSubscribedContentListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142580c20
uint64_t BSModsManager::GetSubscribedContentListAsync(Fn_1425811a0 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && FUN_1425b28d0(pAccountMgr, true)) {
        BSSearchParams searchParams;
        int32_t iMax = DAT_1438add90;
        searchParams.iCount = (iMax > 0) ? iMax : 1;

        int32_t page = searchParams.iPage;
        int32_t order = searchParams.eSearchOrder;
        bnet::UgcPagedFilter_1425811a0 filter(
            FUN_14259beb0(order),
            FUN_14259bf80(order),
            page,
            searchParams.iCount);

        if (!pPlatform->bEditor) {
            const char* pPlatformStr = FUN_142596fb0(FUN_1425de000());
            filter.platformStr.Clear();
            FUN_1425942c0(&filter.platformStr, pPlatformStr);
        }

        const char* pProduct = FUN_14259f540();
        if (pProduct && *pProduct) {
            const char* pProduct2 = FUN_14259f540();
            filter.productStr.Clear();
            FUN_142594df0(&filter.productStr, pProduct2);
        }

        AsyncOp_1425811a0 op = FUN_1425e4ad0(
            pAccountMgr->GetSession(),
            filter,
            CallbackBind_1425811a0(this, (void(*)())FUN_142583a70));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425811a0* pReq = new BSAsyncRequest_1425811a0(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b6a0);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_142580c20
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")
