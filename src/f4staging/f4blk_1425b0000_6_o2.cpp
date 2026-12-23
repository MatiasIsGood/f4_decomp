// src/f4staging/f4blk_1425b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x1425b62a0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b62a0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_143045f20[];
extern void* DAT_143045f58[];
extern const char DAT_143045f60[];
extern void* DAT_143045ee8[];
}
extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_142583400();
extern void FUN_1425b7240();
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

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSEntitlement, BSTArrayHeapAllocator>&)> Fn_1425b62a0;

struct AsyncOp_1425b62a0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b62a0() {}
    AsyncOp_1425b62a0(const AsyncOp_1425b62a0& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425b62a0() { FUN_142597100(this); }
};

struct CallbackSub_1425b62a0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425b62a0() : m00(0), m08(0) {}
};

struct BaseCallback_1425b62a0 {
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
    CallbackSub_1425b62a0 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425b62a0 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425b62a0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    ~BaseCallback_1425b62a0() { vtbl = DAT_143038348; }
};

struct MidCallback_1425b62a0 : public BaseCallback_1425b62a0 {
    ~MidCallback_1425b62a0() {
        vtbl = DAT_143045ee8;
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425b62a0 : public MidCallback_1425b62a0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b62a0(void* obj, void (*handler)()) : MidCallback_1425b62a0() {
        vtbl = DAT_143045f20;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425b62a0 {
    const char* pData;
    BSFixedString_1425b62a0() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425b62a0 {
    void* vtbl;
    AsyncOp_1425b62a0 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b62a0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b62a0(const AsyncOp_1425b62a0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b62a0() {}
};

struct BSAsyncRequest_1425b62a0 : public BSAsyncRequestBase_1425b62a0 {
    Fn_1425b62a0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425b62a0&& SetVtbl(Fn_1425b62a0&& arCb) { vtbl = DAT_143045f58; return std::move(arCb); }
    BSAsyncRequest_1425b62a0(const AsyncOp_1425b62a0& arOp, Fn_1425b62a0&& arCb)
        : BSAsyncRequestBase_1425b62a0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425b62a0 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425b62a0 CallbackBind_t;
typedef BSPlatform::Fn_1425b62a0 Fn_t;
extern BSPlatform::AsyncOp_1425b62a0 FUN_1426063d0(void* sess, int32_t env, const BSPlatform::BaseCallback_1425b62a0& cb);

namespace BSPlatform {

struct BSBNetAccountManager {
    Platform_1425b62a0* pPlatform;
    int32_t iEnv;
    uint32_t pad0c;
    void* pSession;
    uint64_t GetEntitlementsListAsync(Fn_t aCallback);
};

// Submits GetEntitlementsListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425b62a0
uint64_t BSBNetAccountManager::GetEntitlementsListAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (FUN_1425b28d0(this, false)) {
        AsyncOp_1425b62a0 op = FUN_1426063d0(pSession, iEnv, CallbackBind_t(this, (void(*)())FUN_1425b7240));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b62a0* pReq = new BSAsyncRequest_1425b62a0(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_143045f60);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b62a0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b64d0
namespace f4m_1425b64d0 {
bool FUN_1425b64d0(void* unused, const unsigned char* s)
{
    if (s && *s)
    {
        do
        {
            unsigned char c = *s;
            if ((unsigned char)(c - '0') <= 9)
                s += 1;
            else if ((unsigned char)(c - 'A') <= 25)
                s += 1;
            else if ((unsigned char)(c - 'a') <= 25)
                s += 1;
            else if (c == '+' || c == '-' || c == '.' || c == '_')
                s += 1;
            else if (c == 0xc3)
            {
                unsigned char d = s[1];
                if ((unsigned char)(d + 0x80) > 0x3f || d == 0xb7)
                    return false;
                s += 2;
            }
            else if (c == 0xc5)
            {
                unsigned char d = s[1];
                if (d != 0x92 && d != 0x93 && d != 0xa0 && d != 0xa1 && d != 0xb8 && d != 0xbd && d != 0xbe)
                    return false;
                s += 2;
            }
            else
                return false;
        } while (*s);
        return true;
    }
    return false;
}
}   // namespace f4m_1425b64d0

// @f4 0x1425b6570
namespace f4m_1425b6570 {
// Checks that a non-empty UTF-8 string only holds visible ASCII characters (no spaces), Latin-1 letters encoded as
// C3 xx, or the Latin Extended-A letters OE/oe, S/s with caron, Y with diaeresis and Z/z with caron (C5 92, 93, A0,
// A1, B8, BD, BE).

struct NameValidator
{
	bool FUN_1425b6570(const char* a_text);
};

bool NameValidator::FUN_1425b6570(const char* a_text)
{
	if (!a_text || !*a_text)
		return false;

	while (*a_text) {
		uint8_t c = (uint8_t)*a_text;
		if ((uint8_t)(c - 0x21) <= 0x5D) {
			++a_text;
		} else if (c == 0xC3) {
			if ((uint8_t)(a_text[1] + 0x80) > 0x3F)
				return false;
			a_text += 2;
		} else if (c == 0xC5) {
			uint8_t next = (uint8_t)a_text[1];
			if (next != 0x92 && next != 0x93 && next != 0xA0 && next != 0xA1 && next != 0xB8 && next != 0xBD &&
			    next != 0xBE)
				return false;
			a_text += 2;
		} else {
			return false;
		}
	}
	return true;
}
}   // namespace f4m_1425b6570

// @f4 0x1425b65d0
namespace f4m_1425b65d0 {
// src: PC_PDB_2019 0x1425b65d0

namespace bnet {
enum BNetError : __int64 {};

class User;

template <typename T>
class UniquePtr {
public:
    UniquePtr& operator=(UniquePtr&& other);

    void reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

class AccountResult {
public:
    UniquePtr<User> user;
};

class AccountAuthenticationStatus {
public:
    unsigned char m_systems[3000];
};
} // namespace bnet

extern "C" const char* FUN_1425df8e0(bnet::User*);

namespace BSPlatform {

enum BNetResult {};

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
};

template <typename T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
    unsigned char pad08[0x38];
    T callback;
};

class BSBizIntEventManager {
public:
    void HandleBNetLogin(const char* userName);
};

class BSBNetLogger {
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::AccountAuthenticationStatus& arAuthenticationStatus);
};

class BSBethesdaPlatform {
private:
    BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
    friend class BSBNetAccountManager;

public:
    unsigned __int64 RefreshBNetEntitlementsAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
    bool DeleteRequest(unsigned __int64 aOperationId);

    unsigned char pad00[0xc0];
    BSBizIntEventManager eventManager;
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSBNetAccountManager {
public:
    void OnAuthenticate(
        unsigned __int64 aOperationId,
        bnet::UniquePtr<bnet::AccountResult>&& aspResult,
        bnet::BNetError aeErrorCode,
        const bnet::AccountAuthenticationStatus& arAuthenticationStatus);

    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};

void BSBNetAccountManager::OnAuthenticate(
    unsigned __int64 aOperationId,
    bnet::UniquePtr<bnet::AccountResult>&& aspResult,
    bnet::BNetError aeErrorCode,
    const bnet::AccountAuthenticationStatus& arAuthenticationStatus)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arAuthenticationStatus);
    upUser.reset();

    BSAsyncRequestBase* req = pParent->GetRequest(aOperationId);
    if (!req) {
        return;
    }

    typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)> > AuthRequest;
    AuthRequest* authReq = dynamic_cast<AuthRequest*>(req);
    if (authReq) {
        BNetResult result = GetBNetResult(aeErrorCode);
        if (aspResult.m_ptr && aspResult.m_ptr->user.m_ptr) {
            upUser = static_cast<bnet::UniquePtr<bnet::User>&&>(aspResult.m_ptr->user);
        }
        if (upUser.m_ptr) {
            pParent->RefreshBNetEntitlementsAsync(std::function<void(BNetResult, unsigned __int64)>());
            const char* userName = FUN_1425df8e0(upUser.m_ptr);
            pParent->eventManager.HandleBNetLogin(userName);
        }
        if (authReq->callback) {
            authReq->callback(result, aOperationId);
        }
    }

    pParent->DeleteRequest(aOperationId);
}

} // namespace BSPlatform
}   // namespace f4m_1425b65d0

// @f4 0x1425b6730
namespace f4m_1425b6730 {
namespace bnet
{
    enum BNetError : unsigned __int64   // 64-bit: the game passes the full register on
    {
    };

    enum Country
    {
    };

    namespace _impl
    {
        template <class T> class StdAllocator;

        // Heap block of a FixedString (laid out like std::vector<char>); this layout is the <N, true, B> form (N + 32 bytes).
        struct HeapText
        {
            char* pFirst;
            char* pLast;
            char* pEnd;
        };

        template <int N, bool B1, bool B2, class A>
        class FixedString
        {
        public:
            const char* c_str() const { return kHeap.pEnd != kHeap.pFirst ? kHeap.pFirst : aStorage; }

            HeapText kHeap;
            unsigned __int64 uiSize;
            char aStorage[N];   // inline text, used while no heap block is held
        };
    }

    template <class T, bool B>
    class Optional
    {
    public:
        ~Optional() { m_hasData = false; }   // clears the flag (the game keeps an unwind state for the returned copy)

        T m_data;          // guessed name
        bool m_hasData;    // guessed name
    };

    typedef _impl::FixedString<32, true, true, _impl::StdAllocator<char> > ExternalString;   // capacity from GetCountry offsets; flags guessed (heap form)

    // Layout from GetCountry (0x1425c0ad0): the country Optional sits at 0x100 right after the email text.
    // The fields before 0xc0 are unknown; three strings of the same capacity fill them (guess).
    class ExternalAccountInfo
    {
    public:
        Optional<Country, true> GetCountry() const;

        ExternalString m_unknown00;   // meaning unknown
        ExternalString m_unknown40;   // meaning unknown
        ExternalString m_unknown80;   // meaning unknown
        ExternalString m_email;       // guessed name
        Optional<Country, true> m_country;   // guessed name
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

    class HttpResponseInfo;

    class User;
}

namespace BSPlatform
{
    enum BNetResult
    {
        BNET_RESULT_OK = 0
    };

    BNetResult GetBNetResult(bnet::BNetError aeError);

    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        // From the destructor (0x142593e80): a bnet Observer starts at 0x08 and a BSFixedString sits at 0x30.
        unsigned __int64 uiUnknown08;   // meaning unknown
        unsigned __int64 uiUnknown10;   // meaning unknown
        unsigned __int64 uiUnknown18;   // meaning unknown
        unsigned __int64 uiUnknown20;   // meaning unknown
        unsigned __int64 uiUnknown28;   // meaning unknown
        unsigned __int64 uiUnknown30;   // meaning unknown
        unsigned __int64 uiUnknown38;   // meaning unknown
    };

    // src: RTTI BSAsyncRequest<std::function<...> >
    template <class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        Callback kCallback;   // guessed name
    };

    class BSBNetAccountManager;

    class BSBethesdaPlatform
    {
    public:
        bool DeleteRequest(unsigned __int64 auiRequestId);

    private:
        friend class BSBNetAccountManager;
        BSAsyncRequestBase* GetRequest(unsigned __int64 auiRequestId) const;
    };

    class BSBNetLogger
    {
    public:
        static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                             const bnet::HttpResponseInfo& arHttpResponseInfo);
    };

    class BSBNetAccountManager
    {
    private:
        void OnGetFirstPartyEmailAndCountryCode(unsigned __int64 aOperationId,
                                                bnet::UniquePtr<bnet::ExternalAccountInfo>&& aupResult,
                                                bnet::BNetError aeErrorCode,
                                                const bnet::HttpResponseInfo& arHttpResponseInfo);

        BSBethesdaPlatform* pParent;
    };
}

const char* FUN_1425abaa0(bnet::Country aeCountry);   // country code text (not bound in the symbol map)

namespace BSPlatform
{
    typedef std::function<void (BNetResult, unsigned __int64, const char*, const char*)> EmailAndCountryCallback;

    // src: PC_PDB_2019 0x1425b6730
    void BSBNetAccountManager::OnGetFirstPartyEmailAndCountryCode(unsigned __int64 aOperationId,
                                                                  bnet::UniquePtr<bnet::ExternalAccountInfo>&& aupResult,
                                                                  bnet::BNetError aeErrorCode,
                                                                  const bnet::HttpResponseInfo& arHttpResponseInfo)
    {
        BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
        BSAsyncRequestBase* pRequestBase = pParent->GetRequest(aOperationId);
        if (pRequestBase) {
            BSAsyncRequest<EmailAndCountryCallback>* pRequest =
                dynamic_cast<BSAsyncRequest<EmailAndCountryCallback>*>(pRequestBase);
            if (pRequest) {
                BNetResult eResult = GetBNetResult(aeErrorCode);
                const char* pEmail = "";
                const char* pCountryCode = "";
                if (eResult == BNET_RESULT_OK && aupResult) {
                    pEmail = aupResult->m_email.c_str();
                    bnet::Optional<bnet::Country, true> country = aupResult->GetCountry();
                    if (country.m_hasData)
                        pCountryCode = FUN_1425abaa0(country.m_data);
                }
                if (pRequest->kCallback)
                    pRequest->kCallback(eResult, aOperationId, pEmail, pCountryCode);
            }
            pParent->DeleteRequest(aOperationId);
        }
    }
}
}   // namespace f4m_1425b6730

// @f4 0x1425b6890
namespace f4m_1425b6890 {
namespace bnet
{
class AccountAuthenticationStatus;
class AccountResult;
class User;

// src: PC_PDB_2019 0x1425b6890
enum BNetError : __int64
{
    kBNetErrorNone = 0
};

template <class T>
class UniquePtr
{
public:
    void reset(T* p = nullptr)
    {
        if (m_deleter != nullptr)
            m_deleter(m_ptr);
        m_ptr = p;
    }

    T* m_ptr;
    void (*m_deleter)(T*);
};

// src: PC_PDB_2019 0x1425b6890
class AccountResult
{
public:
    UniquePtr<User> m_user;
};
}

namespace BSPlatform
{
// src: PC_PDB_2019 0x1425b6890
enum BNetResult
{
    kBNetResultNone = 0
};

// src: PC_PDB_2019 0x1425b6890
class BSBNetAccountManager
{
public:
    void OnQuickCreate(unsigned __int64 aOperationId,
                       bnet::UniquePtr<bnet::AccountResult>&& aspResult,
                       bnet::BNetError aeErrorCode,
                       const bnet::AccountAuthenticationStatus& arAuthenticationStatus);

    void* pParent;                // BSBethesdaPlatform*
    int iEntitlementsProductId;
    bnet::UniquePtr<bnet::User> upUser;
};
}

extern unsigned char DAT_1438adda0[];
extern unsigned char DAT_1438ade50[];

__int64 FUN_142936c62(__int64, int, __int64, __int64, int);
void FUN_1425c3320(unsigned __int64, bnet::BNetError, const bnet::AccountAuthenticationStatus&);
__int64 FUN_142577070(void*, unsigned __int64);
int FUN_14259c010(bnet::BNetError);
void FUN_1425be6b0(bnet::UniquePtr<bnet::User>*, const bnet::UniquePtr<bnet::User>*);
void FUN_142576b30(void*, unsigned __int64);

// Request object that carries the quick-create completion callback.
struct QuickCreateRequest
{
    unsigned char m_requestBase[0x40];
    std::function<void(BSPlatform::BNetResult, unsigned __int64)> m_callback;
};

// src: PC_PDB_2019 0x1425b6890
void BSPlatform::BSBNetAccountManager::OnQuickCreate(unsigned __int64 aOperationId,
                                                     bnet::UniquePtr<bnet::AccountResult>&& aspResult,
                                                     bnet::BNetError aeErrorCode,
                                                     const bnet::AccountAuthenticationStatus& arAuthenticationStatus)
{
    FUN_1425c3320(aOperationId, aeErrorCode, arAuthenticationStatus);

    upUser.reset();

    void* pRequest = (void*)FUN_142577070(pParent, aOperationId);
    if (pRequest != nullptr)
    {
        QuickCreateRequest* pQuickCreate = (QuickCreateRequest*)FUN_142936c62(
            (__int64)pRequest, 0, (__int64)DAT_1438adda0, (__int64)DAT_1438ade50, 0);
        if (pQuickCreate != nullptr)
        {
            BSPlatform::BNetResult eResult = (BSPlatform::BNetResult)FUN_14259c010(aeErrorCode);

            bnet::AccountResult* pAccountResult = aspResult.m_ptr;
            if (pAccountResult != nullptr && pAccountResult->m_user.m_ptr != nullptr)
                FUN_1425be6b0(&upUser, &pAccountResult->m_user);

            if (pQuickCreate->m_callback)
                pQuickCreate->m_callback(eResult, aOperationId);
        }

        FUN_142576b30(pParent, aOperationId);
    }
}
}   // namespace f4m_1425b6890

// @f4 0x1425b6990
namespace f4m_1425b6990 {
// src: PC_PDB_2019 0x1425b6990

namespace bnet {
enum BNetError : __int64 { kBNetErrorNone };
class HttpResponseInfo;
}

namespace BSPlatform {

enum BNetResult { kBNetResultNone };

class BSAsyncRequestBase
{
public:
	virtual ~BSAsyncRequestBase();
};

template <class Callback>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
	unsigned __int64 unk08;
	unsigned __int64 unk10;
	unsigned __int64 unk18;
	unsigned __int64 unk20;
	unsigned __int64 unk28;
	unsigned __int64 unk30;
	unsigned __int64 unk38;
	Callback callback;  // 40
};

class BSBNetLogger
{
public:
	static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

class BSBNetAccountManager;

class BSBethesdaPlatform
{
public:
	bool DeleteRequest(unsigned __int64 aOperationId);

private:
	friend class BSBNetAccountManager;
	BSAsyncRequestBase* GetRequest(unsigned __int64 aOperationId) const;
};

class BSBNetAccountManager
{
public:
	void OnIsAccountLinkable(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

	BSBethesdaPlatform* pParent;  // 00
};

void BSBNetAccountManager::OnIsAccountLinkable(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
	BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
	BSAsyncRequestBase* request = pParent->GetRequest(aOperationId);
	if (request) {
		typedef BSAsyncRequest<std::function<void(BNetResult, unsigned __int64)> > Request;
		Request* typed = dynamic_cast<Request*>(request);
		if (typed) {
			BNetResult result;
			if (!aeErrorCode)
				result = static_cast<BNetResult>(abResult ? 0x71 : 0x72);
			else
				result = GetBNetResult(aeErrorCode);
			if (typed->callback)
				typed->callback(result, aOperationId);
		}
		pParent->DeleteRequest(aOperationId);
	}
}

}
}   // namespace f4m_1425b6990

// @f4 0x1425b6a70
namespace f4m_1425b6a70 {
struct BSAsyncRequestBase
{
    virtual void vf0();
    virtual void vf1();
};

struct LinkingRequest : BSAsyncRequestBase
{
    char pad[0x38];
    std::function<void(int, uint64_t)> callback;
};

struct Manager
{
    void* pParent;
    int iEntitlementsProductId;
    uint8_t padc[0x4];
    void* upUser;
};

struct CallbackArg
{
    void* pad[3];
    void* impl;
};

extern unsigned char DAT_1438adda0[];
extern unsigned char DAT_1438ade50[];

extern "C" void* __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);
void FUN_142575510(void*, void*);
void FUN_142576b30(void*, uint64_t);
void* FUN_142577070(void*, uint64_t);
int FUN_14259c010(void*);
void FUN_1425c34b0(uint64_t, void*, void*);

void FUN_1425b6a70(Manager* apThis, uint64_t aOperationId, void* aspResult, uint64_t aeErrorCode, void* arHttpResponseInfo)
{
    CallbackArg callbackArg;

    FUN_1425c34b0(aOperationId, (void*)(uintptr_t)aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* request = (BSAsyncRequestBase*)FUN_142577070(apThis->pParent, aOperationId);
    if (request != 0)
    {
        LinkingRequest* linking = (LinkingRequest*)__RTDynamicCast(request, 0, DAT_1438adda0, DAT_1438ade50, 0);
        if (linking != 0)
        {
            int result = FUN_14259c010((void*)(uintptr_t)aeErrorCode);
            if (apThis->upUser != 0)
            {
                callbackArg.impl = 0;
                FUN_142575510(apThis->pParent, &callbackArg);
            }
            if (linking->callback)
                linking->callback(result, aOperationId);
        }
        FUN_142576b30(apThis->pParent, aOperationId);
    }
}
}   // namespace f4m_1425b6a70

// @f4 0x1425b6b60
namespace f4m_1425b6b60 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425b6b60
{
    virtual ~BSAsyncRequestBase_1425b6b60();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425b6b60 : BSAsyncRequestBase_1425b6b60
{
    virtual ~BSAsyncRequest_1425b6b60();
    Callback callback;
};

typedef BSAsyncRequest_1425b6b60<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void FUN_1425c34b0(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425b6b60* FUN_142577070(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult FUN_14259c010(void* response);
extern "C" void FUN_142576b30(void* manager, unsigned long long id);

struct RequestOwner_1425b6b60
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void FUN_1425b6b60(RequestOwner_1425b6b60* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    FUN_1425c34b0(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425b6b60* base = FUN_142577070(a_self->manager, a_id);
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
}   // namespace f4m_1425b6b60

// @f4 0x1425b6c30
namespace f4m_1425b6c30 {
namespace BSPlatform
{
    enum BNetResult
    {
        kSuccess = 0
    };

    // src: RTTI
    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        uint8_t unk08[0x38];
    };

    // src: RTTI
    template <class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        Callback callback;
    };
}

typedef BSPlatform::BSAsyncRequest<std::function<void(BSPlatform::BNetResult, unsigned __int64)> > ResultRequest;

struct BNetError;

struct AsyncRequestManager
{
    BSPlatform::BSAsyncRequestBase* FUN_142577070(unsigned __int64 requestID);
    void FUN_142576b30(unsigned __int64 requestID);
};

void FUN_1425c34b0(unsigned __int64 requestID, BNetError* error, void* response);
BSPlatform::BNetResult FUN_14259c010(BNetError* error);

struct AsyncRequestOwner
{
    AsyncRequestManager* manager;

    void FUN_1425b6c30(unsigned __int64 requestID, bool succeeded, BNetError* error, void* response);
};

void AsyncRequestOwner::FUN_1425b6c30(unsigned __int64 requestID, bool succeeded, BNetError* error, void* response)
{
    FUN_1425c34b0(requestID, error, response);
    BSPlatform::BSAsyncRequestBase* base = manager->FUN_142577070(requestID);
    if (!base)
        return;
    ResultRequest* request = dynamic_cast<ResultRequest*>(base);
    if (request)
    {
        BSPlatform::BNetResult result;
        if (!error)
            result = succeeded ? BSPlatform::kSuccess : static_cast<BSPlatform::BNetResult>(0x6B);
        else
            result = FUN_14259c010(error);
        if (request->callback)
            request->callback(result, requestID);
    }
    manager->FUN_142576b30(requestID);
}
}   // namespace f4m_1425b6c30

// @f4 0x1425b6d20
namespace f4m_1425b6d20 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

// A request object the game's network layer holds until its callback runs.
struct BSAsyncRequestBase_1425b6d20
{
    virtual ~BSAsyncRequestBase_1425b6d20();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_1425b6d20 : BSAsyncRequestBase_1425b6d20
{
    virtual ~BSAsyncRequest_1425b6d20();
    Callback callback;
};

typedef BSAsyncRequest_1425b6d20<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

// The game's own type descriptors for BSAsyncRequestBase and for
// BSAsyncRequest<std::function<void(BNetResult, unsigned long long)>>.
extern "C" const unsigned char DAT_1438adda0[];
extern "C" const unsigned char DAT_1438ade50[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void FUN_1425c34b0(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_1425b6d20* FUN_142577070(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult FUN_14259c010(void* response);
extern "C" void FUN_142576b30(void* manager, unsigned long long id);

struct RequestOwner_1425b6d20
{
    void* manager;
};

// Finishes the request a_id: runs the callback if one is registered, then drops
// the request from the manager.  src: RTTI (the cast in the original).
void FUN_1425b6d20(RequestOwner_1425b6d20* a_self, unsigned long long a_id, void* a_unused,
                 void* a_response, void* a_extra)
{
    FUN_1425c34b0(a_id, a_response, a_extra);
    BSAsyncRequestBase_1425b6d20* base = FUN_142577070(a_self->manager, a_id);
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
}   // namespace f4m_1425b6d20
