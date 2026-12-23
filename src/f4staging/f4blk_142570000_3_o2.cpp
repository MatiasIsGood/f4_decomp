// src/f4staging/f4blk_142570000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"

// @f4 0x142573050
namespace f4m_142573050 {
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, template <class> class Buffer>
struct BSTSDMTraits
{
};

// Two empty bases: the Visual C++ layout gives the singleton base one byte (members start at +0x09).
template <class Traits>
struct BSTSingletonSDMBase : public Traits, public BSTSingletonSDMOpStaticBuffer<Traits>
{
};

template <class T, template <class> class Buffer>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> >
{
};

namespace BSPlatform
{
enum BNetResult
{
};

class BSBNetAccountManager
{
public:
    unsigned __int64 IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);

    bool bEnablePlatform;  // +0x09
    bool bInitialized;     // +0x0a
    bool bEditor;          // +0x0b
    char m_pad0c[0xa0 - 0x0c];
    BSBNetAccountManager* pAccountManager;  // +0xa0
};

// src: PC_PDB_2019 0x142573050 (BSPlatform/BSBethesdaPlatform.cpp)
// BSBethesdaPlatform::IsAccountLinkableAsync: forwards the request to the account manager when the platform is on.
unsigned __int64 BSBethesdaPlatform::IsAccountLinkableAsync(std::function<void(BNetResult, unsigned __int64)> aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pAccountManager)
    {
        uiRequestID = pAccountManager->IsAccountLinkableAsync(aCallback);
    }
    return uiRequestID;
}

}  // namespace BSPlatform
}   // namespace f4m_142573050

// @f4 0x142573150
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573150 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142573150;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573150 Fn_t;
extern uint64_t FUN_1425b3f50(void* apMgr, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr_142573150 {
    uint8_t dummy;
};

struct Platform_142573150 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142573150* pMgr;

    uint64_t LinkSteamAsync(void* apData, uint64_t uSize, Fn_t cb);
};

// Forwards LinkSteamAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573150
uint64_t Platform_142573150::LinkSteamAsync(void* apData, uint64_t uSize, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425b3f50(pMgr, apData, uSize, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573150
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573270
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573270 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142573270;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573270 Fn_t;
extern uint64_t FUN_1425b4300(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142573270 {
    uint8_t dummy;
};

struct Platform_142573270 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142573270* pMgr;

    uint64_t LinkPS4Async(Fn_t cb);
};

// Forwards LinkPS4Async request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573270
uint64_t Platform_142573270::LinkPS4Async(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425b4300(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573270
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573370
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573370 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142573370;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573370 Fn_t;
extern uint64_t FUN_1425b4430(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142573370 {
    uint8_t dummy;
};

struct Platform_142573370 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142573370* pMgr;

    uint64_t LinkXboxOneAsync(Fn_t cb);
};

// Forwards LinkXboxOneAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573370
uint64_t Platform_142573370::LinkXboxOneAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425b4430(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573370
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573470
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573470 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142573470;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573470 Fn_t;
extern uint64_t FUN_1425b4570(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142573470 {
    uint8_t dummy;
};

struct Platform_142573470 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142573470* pMgr;

    uint64_t UnlinkSteamAsync(const void* apArg, Fn_t cb);
};

// Forwards UnlinkSteamAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573470
uint64_t Platform_142573470::UnlinkSteamAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425b4570(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573470
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573580
namespace f4m_142573580 {
namespace BSPlatform {

enum BNetResult {
    BNET_RESULT_OK = 0
};

class BSBNetAccountManager {
public:
    unsigned long long UnlinkPS4Async(char const* apPassword, std::function<void(BNetResult, unsigned long long)> aCallback);
};

class BSBethesdaPlatform {
public:
    unsigned long long UnlinkPS4Async(char const* apPassword, std::function<void(BNetResult, unsigned long long)> aCallback);

private:
    char m_pad0[9];
    bool bEnablePlatform;
    char m_pad1[0x96];
    BSBNetAccountManager* pAccountManager;
    char m_pad2[0x188 - 0xa8];
};

}

// src: PC_PDB_2019 0x142573580
unsigned long long BSPlatform::BSBethesdaPlatform::UnlinkPS4Async(char const* apPassword, std::function<void (BSPlatform::BNetResult, unsigned long long)> aCallback)
{
    unsigned long long result = (unsigned long long)-1;
    if (bEnablePlatform && pAccountManager != 0)
        result = pAccountManager->UnlinkPS4Async(apPassword, aCallback);
    return result;
}
}   // namespace f4m_142573580

// @f4 0x142573690
namespace f4m_142573690 {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSBNetAccountManager
    {
    public:
        unsigned __int64 UnlinkXboxOneAsync(const char* apPassword, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142573690
        unsigned __int64 UnlinkXboxOneAsync(const char* apPassword, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;        // 0xa0
    };

    unsigned __int64 BSBethesdaPlatform::UnlinkXboxOneAsync(const char* apPassword, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pAccountManager)
            id = pAccountManager->UnlinkXboxOneAsync(apPassword, aCallback);
        return id;
    }
}
}   // namespace f4m_142573690

// @f4 0x1425737a0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425737a0 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_1425737a0;

} // namespace BSPlatform

typedef BSPlatform::Fn_1425737a0 Fn_t;
extern uint64_t FUN_1425b4ea0(void* apMgr, int32_t, Fn_t);

namespace BSPlatform {

struct SubMgr_1425737a0 {
    uint8_t dummy;
};

struct Platform_1425737a0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_1425737a0* pMgr;

    uint64_t VerifyLinkAsync(int32_t ePlatform, Fn_t cb);
};

// Forwards VerifyLinkAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425737a0
uint64_t Platform_1425737a0::VerifyLinkAsync(int32_t ePlatform, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425b4ea0(pMgr, ePlatform, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_1425737a0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425738a0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425738a0 {
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x1425738a0
//
// BSBethesdaPlatform::RequestCodeAsync forwards the caller's completion handler to the
// account manager and reports its request id; an uninitialised platform answers with an
// invalid id.

namespace BSPlatform
{
enum BNetResult
{
	BNetResult_None
};

class BSBNetAccountManager
{
public:
	unsigned __int64 RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBethesdaPlatform
{
public:
	virtual ~BSBethesdaPlatform();

	char pad_0008[1];
	bool bEnablePlatform;
	bool bInitialized;
	bool bEditor;
	char pad_000c[4];
	char pad_0010[0x90];
	BSBNetAccountManager* pAccountManager;

	unsigned __int64 RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback);
};

unsigned __int64 BSBethesdaPlatform::RequestCodeAsync(std::function<void(BNetResult, unsigned __int64)> aCallback)
{
	unsigned __int64 uiRequest = (unsigned __int64)-1;
	if (bEnablePlatform && pAccountManager)
		uiRequest = pAccountManager->RequestCodeAsync(aCallback);
	return uiRequest;
}
}
}   // namespace f4m_1425738a0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425739a0
namespace f4m_1425739a0 {
// The singleton base holds one byte of its own state (not used here).
template <class T, class Policy> struct BSTSingletonSDM
{
	char state;
};

struct BSTSingletonSDMOpStaticBuffer
{
};

namespace BSPlatform
{
	enum BNetResult
	{
	};

	class BSBNetAccountManager
	{
	public:
		unsigned __int64 VerifyCodeAsync(const char* apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback);
	};

	class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
	{
	public:
		virtual ~BSBethesdaPlatform();

		bool bEnablePlatform;
		bool bInitialized;
		bool bEditor;

		BSBNetAccountManager* AccountManager() const { return *(BSBNetAccountManager* const*)((const char*)this + 0xa0); }

		unsigned __int64 VerifyCodeAsync(const char* apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback);
	};

	// src: PC_PDB_2019 0x1425739a0
	unsigned __int64 BSBethesdaPlatform::VerifyCodeAsync(const char* apOTPCode, std::function<void(BNetResult, unsigned __int64)> aCallback)
	{
		unsigned __int64 requestID = (unsigned __int64)-1;
		if (bEnablePlatform && AccountManager())
			requestID = AccountManager()->VerifyCodeAsync(apOTPCode, aCallback);
		return requestID;
	}
}
}   // namespace f4m_1425739a0

// @f4 0x142573ab0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573ab0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142573ab0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573ab0 Fn_t;
extern uint64_t FUN_1425b57b0(void* apMgr, bool, Fn_t);

namespace BSPlatform {

struct SubMgr_142573ab0 {
    uint8_t dummy;
};

struct Platform_142573ab0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142573ab0* pMgr;

    uint64_t GetLegalDocumentsListAsync(bool bArg, Fn_t cb);
};

// Forwards GetLegalDocumentsListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573ab0
uint64_t Platform_142573ab0::GetLegalDocumentsListAsync(bool bArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425b57b0(pMgr, bArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573ab0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573bc0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573bc0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142573bc0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573bc0 Fn_t;
extern uint64_t FUN_1425b5bc0(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142573bc0 {
    uint8_t dummy;
};

struct Platform_142573bc0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142573bc0* pMgr;

    uint64_t GetUnacceptedLegalDocumentsListAsync(Fn_t cb);
};

// Forwards GetUnacceptedLegalDocumentsListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573bc0
uint64_t Platform_142573bc0::GetUnacceptedLegalDocumentsListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425b5bc0(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573bc0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573cc0
namespace f4m_142573cc0 {
// src: PC_PDB_2019 0x142573cc0
namespace BSPlatform
{
    enum BNetResult { };

    class BSBNetAccountManager
    {
    public:
        unsigned __int64 AcceptLegalDocumentAsync(int aiDocumentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        unsigned __int64 AcceptLegalDocumentAsync(int aiDocumentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        uint8_t pad00[9];
        bool bInitialized;                         // 0x09
        uint8_t pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;     // 0xa0
    };

    // Forwards the request to the account manager once the platform is ready; otherwise returns an invalid id.
    unsigned __int64 BSBethesdaPlatform::AcceptLegalDocumentAsync(int aiDocumentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 requestId = (unsigned __int64)-1;
        if (bInitialized && pAccountManager)
            requestId = pAccountManager->AcceptLegalDocumentAsync(aiDocumentId, aCallback);
        return requestId;
    }
}
}   // namespace f4m_142573cc0

// @f4 0x142573dc0
namespace f4m_142573dc0 {
template <class T, class A> class BSTArray;

namespace BSPlatform
{
    enum BNetResult { BNET_OK = 0 };
    class BSEntitlement;

    typedef std::function<void (BNetResult, uint64_t, const BSTArray<BSEntitlement, BSTArrayHeapAllocator>&)> EntitlementsCallback;

    class BSBNetAccountManager
    {
    public:
        uint64_t GetEntitlementsListAsync(EntitlementsCallback aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();
        uint64_t GetEntitlementsListAsync(EntitlementsCallback aCallback);

        char pad08[1];
        bool bEnablePlatform;                   // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;  // 0xa0
    };

    // src: PC_PDB_2019 0x142573dc0
    uint64_t BSBethesdaPlatform::GetEntitlementsListAsync(EntitlementsCallback aCallback)
    {
        uint64_t result = (uint64_t)-1;
        if (bEnablePlatform && pAccountManager)
            result = pAccountManager->GetEntitlementsListAsync(aCallback);
        return result;
    }
}
}   // namespace f4m_142573dc0

// @f4 0x142573ec0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142573ec0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142573ec0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142573ec0 Fn_t;
extern uint64_t FUN_14257ce00(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142573ec0 {
    uint8_t dummy;
};

struct Platform_142573ec0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142573ec0* pMgr;

    uint64_t CreateUGCAsync(const void* apArg, Fn_t cb);
};

// Forwards CreateUGCAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142573ec0
uint64_t Platform_142573ec0::CreateUGCAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_14257ce00(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142573ec0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142573fd0
namespace f4m_142573fd0 {
// src: PC_PDB_2019 0x142573fd0

namespace BSPlatform
{
enum BNetResult
{
    BNETRESULT_OK = 0,
    BNETRESULT_FAIL = 1
};

class BSUserContent;
class BSNetAccountManager;

class DynamicMemoryManagementPol
{
};

class BSModsManager
{
public:
    unsigned __int64 UpdateUGCAsync(const BSUserContent& arContent,
                                    std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBNetEnvironment
{
public:
    // Engine environment state; the pack fixes its 112-byte footprint, not its internals.
    unsigned __int64 m_state[14];
};

template <typename T, int N, typename Alloc>
class BSStringT
{
public:
    T* m_data;
    int m_length;
    int m_capacity;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class BSBethesdaPlatform
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 UpdateUGCAsync(const BSUserContent& arContent,
                                    std::function<void(BNetResult, unsigned __int64)> aCallback);

private:
    unsigned char m_singletonBase;

public:
    bool bEnablePlatform;
    bool bInitialized;
    bool bEditor;
    BSBNetEnvironment Environment;
    BSString sCountryCode;
    BSString sLanguageCode;
    BSNetAccountManager* pAccountManager;
    BSModsManager* pModsManager;
};

unsigned __int64 BSBethesdaPlatform::UpdateUGCAsync(const BSUserContent& arContent,
                                                    std::function<void(BNetResult, unsigned __int64)> aCallback)
{
    unsigned __int64 uiRequestId = (unsigned __int64)-1;
    if (bEnablePlatform && pModsManager)
        uiRequestId = pModsManager->UpdateUGCAsync(arContent, aCallback);
    return uiRequestId;
}
}
}   // namespace f4m_142573fd0
