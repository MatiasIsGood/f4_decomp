// src/f4staging/f4blk_1425b0000_3_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include <utility>
#include <new>

// @f4 0x1425b3760
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b3760 {
#define BSTARRAY_SPECIAL_MEMBERS
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void (*DAT_142c176f8)(void*);
extern void (*DAT_1465a34c0)(void*);
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_143045ae8[];
extern void* DAT_143045b20[];
extern void* DAT_14303b1e0[];
extern const char DAT_143045bd8[];
extern const char DAT_142c4bb83[];
}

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
    __forceinline ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t i) { return ((T*)this->data)[i]; }
    const T& operator[](uint32_t i) const { return ((const T*)this->data)[i]; }
};

extern int32_t FUN_1425ac5f0(const char* s);
extern int32_t FUN_1425acda0(const char* s);
extern void FUN_1425b6890();
extern void FUN_142594b90(void* fixedStr, const char* s);

namespace bnet {

struct BNetVec_1425b3760 {
    char* pBegin;
    char* pEnd;
    char* pCap;

    __forceinline BNetVec_1425b3760() : pBegin(0), pEnd(0), pCap(0) {}
    __forceinline ~BNetVec_1425b3760() {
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
struct FixedStringBuf_1425b3760 {
    BNetVec_1425b3760 vec;
    size_t len;
    char buf[N];

    __forceinline FixedStringBuf_1425b3760() : vec(), len(0) {
        buf[0] = '\0';
        vec.Clear();
    }
    __forceinline void Clear() {
        len = 0;
        buf[0] = '\0';
        vec.Clear();
    }
};




namespace _impl {
template <class T> class StdAllocator;
}

template <class T, int N>
struct FixedVector_1425b3760 {
    T* pBegin;
    T* pEnd;
    T* pCap;
    size_t uiSize;
    T aBuffer[N];

    void FUN_1425c08f0(size_t auiCount);
    void FUN_1425c2ae0(const T& arValue);

    __forceinline void push_back(T aValue) {
        if (pBegin != pEnd) {
            FUN_1425c2ae0(aValue);
            uiSize = pEnd - pBegin;
        } else {
            size_t uiNew = uiSize + 1;
            if (uiNew > N) {
                FUN_1425c08f0(uiNew);
                FUN_1425c2ae0(aValue);
                uiSize = pEnd - pBegin;
            } else {
                T* p = &aBuffer[uiNew - 1];
                if (p) {
                    new (p) T(aValue);
                }
                ++uiSize;
            }
        }
    }
};

enum Country {};
enum Language {};

class AccountAuthenticationStatus {
public:
    class System {
    public:
        uint8_t data[0x258];
        System();
        ~System();
    };
};

class AccountQuickCreationInfo {
public:
    uint8_t pad00[0x90];
    FixedStringBuf_1425b3760<64> sUsername;
    FixedVector_1425b3760<int, 16> kLegalDocuments;
    uint64_t unk150;
    uint64_t unk158;

    AccountQuickCreationInfo(const char* apEmail, Country aeCountry, Language aeLanguage, bool abNewsOptIn, bool abCoppa);
    ~AccountQuickCreationInfo();
};

} // namespace bnet

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b3760;

struct AsyncOp_1425b3760 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b3760() {}
    AsyncOp_1425b3760(const AsyncOp_1425b3760& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425b3760() { FUN_142597100(this); }
};

struct BaseCallback_1425b3760 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;

    BaseCallback_1425b3760(void** apVtbl) : vtbl(apVtbl), m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0) {}
    ~BaseCallback_1425b3760() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
        vtbl = DAT_143038348;
    }
};

struct CallbackVtbl_1425b3760 : public BaseCallback_1425b3760 {
    CallbackVtbl_1425b3760() : BaseCallback_1425b3760(DAT_143045ae8) {}
    ~CallbackVtbl_1425b3760() {}
};

struct MidCallback_1425b3760 : public CallbackVtbl_1425b3760 {
    bnet::AccountAuthenticationStatus::System aSystems[5];
    ~MidCallback_1425b3760() { vtbl = DAT_143045ae8; }
};

struct CallbackBind_1425b3760 : public MidCallback_1425b3760 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b3760(void* obj, void (*handler)()) : MidCallback_1425b3760() {
        vtbl = DAT_143045b20;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425b3760 {
    const char* pData;
    BSFixedString_1425b3760() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425b3760 {
    void* vtbl;
    AsyncOp_1425b3760 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b3760 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b3760(const AsyncOp_1425b3760& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b3760() {}
};

struct BSAsyncRequest_1425b3760 : public BSAsyncRequestBase_1425b3760 {
    Fn_1425b3760 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425b3760&& SetVtbl(Fn_1425b3760&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_1425b3760(const AsyncOp_1425b3760& arOp, Fn_1425b3760&& arCb)
        : BSAsyncRequestBase_1425b3760(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct BSStringT_1425b3760 {
    const char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    const char* c_str() const { return pString ? pString : DAT_142c4bb83; }
};

struct BSBethesdaPlatform {
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
    uint8_t pad0b[0x80 - 0x0b];
    BSStringT_1425b3760 sLanguage;
    BSStringT_1425b3760 sCountry;
};

class BSBNetAccountInfo {
public:
    BSStringT_1425b3760 sEmailAddress;
    BSStringT_1425b3760 sUsername;
    bool bNewsOptIn;
    bool bCoppaCompliant;
    bool ValidForQuickCreate() const;
    void GetAcceptedLegalDocuments(BSTArray<int, BSTArrayHeapAllocator>& arDocuments) const;
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_1425b3760 FUN_142604eb0(
    const bnet::AccountQuickCreationInfo& arInfo,
    const BSPlatform::BaseCallback_1425b3760& arCallback);

namespace BSPlatform {

struct BSBNetAccountManager {
    BSBethesdaPlatform* pParent;
    int32_t iEntitlementsProductId;
    struct UserPtr {
        void* p;
        void (*pfnDelete)(void*);
        void reset() {
            if (pfnDelete) {
                pfnDelete(p);
            }
            p = 0;
        }
    } upUser;
    uint64_t CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, Fn_1425b3760 aCallback);
};

// src: PC_PDB_2019 0x1425b3760
// Drops the current user and requests a quick account creation, registering its completion callback.
uint64_t BSBNetAccountManager::CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, Fn_1425b3760 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    upUser.reset();
    if (pParent && pParent->bInitialized && arAccountInfo.ValidForQuickCreate()) {
        bool bCoppaCompliant = arAccountInfo.bCoppaCompliant;
        bool bNewsOptIn = arAccountInfo.bNewsOptIn;
        bnet::AccountQuickCreationInfo accountInfo(
            arAccountInfo.sEmailAddress.c_str(),
            (bnet::Country)FUN_1425ac5f0(pParent->sLanguage.c_str()),
            (bnet::Language)FUN_1425acda0(pParent->sCountry.c_str()),
            bNewsOptIn,
            bCoppaCompliant);

        const char* pUsername = arAccountInfo.sUsername.pString;
        if (pUsername && *pUsername) {
            accountInfo.sUsername.Clear();
            FUN_142594b90(&accountInfo.sUsername, pUsername);
        }

        BSTArray<int, BSTArrayHeapAllocator> acceptedDocuments;
        arAccountInfo.GetAcceptedLegalDocuments(acceptedDocuments);
        for (uint32_t i = 0; i < acceptedDocuments.size; ++i) {
            accountInfo.kLegalDocuments.push_back(acceptedDocuments[i]);
        }

        AsyncOp_1425b3760 asyncProxy = FUN_142604eb0(
            accountInfo,
            CallbackBind_1425b3760(this, (void(*)())FUN_1425b6890));
        uiReqId = asyncProxy.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b3760* pReq = new BSAsyncRequest_1425b3760(asyncProxy, std::move(aCallback));
            FUN_142576fb0(pParent, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_143045bd8);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b3760
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("_VARIADIC_MAX")
