// src/f4staging/f4blk_142570000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdlib.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <functional>
#include <utility>

// @f4 0x142572260
namespace f4m_142572260 {
// ---- globals of the unit -------------------------------------------------
extern bool DAT_1438ad930;                 // bEnableBNetPlatform
extern const char DAT_143038598[];         // "FALLOUT4"
extern const char* DAT_1436d4b40;          // sLanguage.uValue.str
extern const char* DAT_1438ad948;          // sBNetEnvironment.uValue.str
extern const char DAT_142c4bb83[];         // empty text used as the default value
extern unsigned int DAT_1438ad918;         // uBdkJobThreadCount

// ---- helpers of the platform --------------------------------------------
void FUN_142576d90(void* platform, const char* countryCode);
void FUN_142576ef0(void* platform, const char* languageCode);
void FUN_1425b1d40(void* environment, const char* name, bool a, bool b, int issuerId);
unsigned __int64 FUN_14259b740(const char* text);
void FUN_14257a1c0(void* destination, const char* text);
void FUN_14257a450(void* destination, const char* text, unsigned __int64 length);
void FUN_14257a560(void* destination, const char* text);
void FUN_1425772d0();
void FUN_1425799e0(void* serverInfo);
void FUN_14259b920(const char* source, char* destination, unsigned __int64 size);
void FUN_1425ad3c0(void* serverInfo, unsigned char target);
void FUN_1425ae640(void* option, int server, bool enabled);
void FUN_1425ae610(void* option, unsigned int count);
int FUN_1425acda0(const char* language);
void FUN_1425c3fc0(void* manager);
void FUN_1425b0f80(void* eventManager);

// ---- bnet value types ---------------------------------------------------
template <int N> struct FixedString {
    unsigned __int64 m_reserved;
    unsigned __int64 m_length;
    char m_buffer[N];

    void Clear() { m_length = 0; m_buffer[0] = 0; }
};

namespace bnet {
class Allocator {
public:
    void* m_allocate;
    void* m_release;
    void* m_context;
};

struct _FUN_1425a7e60 : Allocator {
    _FUN_1425a7e60(void* (*allocate)(unsigned __int64), void (*release)(void*));
};

enum LoggerSeverity {};
enum LoggerChannel {};

struct Product {
    char m_name[128];                          // 0x00
    char m_version[32];                        // 0x80
    FixedString<256> m_beamKey;                // 0xa0
    FixedString<33> m_webPurifyKey;            // 0x1b0
    FixedString<256> m_oauthClientId;          // 0x1e8
    FixedString<33> m_applicationId;           // 0x2f8
    FixedString<256> m_notificationsProductId; // 0x330
    FixedString<33> m_gspApiKey;               // 0x440
    FixedString<256> m_bnetKey;                // 0x478
    bool m_shouldUseBeamAuth;                  // 0x588
    __int64 m_loggingProductId;                // 0x590
    FixedString<129> m_loggingSecretKey;       // 0x598
    int m_BILoggingPlatform;                   // 0x630
    bool m_automatedMetricsLogging;            // 0x634
};

struct BNetOption {
    unsigned char m_data[0x360];
    ~BNetOption();
};

struct _FUN_1425ae1f0 : BNetOption {
    _FUN_1425ae1f0(const Allocator& allocator, void (*logger)(LoggerSeverity, LoggerChannel, const char*), unsigned int count, bool flag);
};

struct _FUN_142577860 {
    unsigned char m_data[0x150];
    _FUN_142577860(void (*handler)());
    ~_FUN_142577860() { m_data[0] = 0; }
};

class Gateway {
public:
    enum Environment {};
    unsigned char m_target;
};

class ServerInfo {
public:
    struct UrlPort {
        unsigned char m_data[0x230];
        ~UrlPort();
    };
    UrlPort m_ports[20];
    unsigned char m_tail[0x10];
};

struct _FUN_1425ad3c0 : ServerInfo {
    _FUN_1425ad3c0(Gateway gateway);
};
}

unsigned char FUN_14259bdb0(int environment);
bnet::Gateway* FUN_1425ad180(bnet::Gateway* gateway, unsigned char environment);

// ---- platform classes ---------------------------------------------------
int FUN_1425b0340(void* product, int language, void* servers, void* terminatedCallback, const bnet::_FUN_142577860& callback, void* option);

namespace BSPlatform {
class BSBethesdaPlatform;

class BSBNetAccountManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    BSBNetAccountManager(BSBethesdaPlatform* platform);
    void Initialize(int productId);
};

class BSModsManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    void* m_unused4;
    void* m_unused5;
    void* m_unused6;
    BSModsManager(BSBethesdaPlatform* platform, BSBNetAccountManager* accountManager);
    void Initialize();
};

class BSCreationClubManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    void* m_unused4;
    BSCreationClubManager(BSBethesdaPlatform* platform, BSBNetAccountManager* accountManager);
};

class BSCoreServicesManager {
public:
    void* m_unused0;
    void* m_unused1;
    void* m_unused2;
    void* m_unused3;
    BSCoreServicesManager(BSBethesdaPlatform* platform);
    void Initialize(int productId);
};

struct BSBNetEnvironment {
    int eEnvironment;                     // 0x00
    unsigned char m_pad04[4];
    const char* sBeamKey;                 // 0x08
    unsigned char m_pad10[8];
    const char* sOAuthId;                 // 0x18
    unsigned char m_pad20[8];
    int iEntitlementsProductId;           // 0x28
    int iMotdProductId;                   // 0x2c
    const char* sLoggingKey;              // 0x30
    unsigned char m_pad38[8];
    int iLoggingProductId;                // 0x40
    unsigned char m_pad44[0x2c];
};

struct BSString {
    const char* pString;
    void* pAllocationInfo;

    const char* c_str() const { return pString != 0 ? pString : DAT_142c4bb83; }
};

class BSBethesdaPlatform {
public:
    unsigned char m_pad00[9];
    bool bEnablePlatform;                                  // 0x09
    bool bInitialized;                                     // 0x0a
    bool bEditor;                                          // 0x0b
    unsigned char m_pad0c[4];
    BSBNetEnvironment Environment;                         // 0x10
    BSString sCountryCode;                                 // 0x80
    BSString sLanguageCode;                                // 0x90
    BSBNetAccountManager* pAccountManager;                 // 0xa0
    BSModsManager* pModsManager;                           // 0xa8
    BSCreationClubManager* pCreationClubManager;           // 0xb0
    BSCoreServicesManager* pCoreServicesManager;           // 0xb8
    unsigned char BizIntEventManager[0x88];                // 0xc0
    unsigned char AsyncRequests[0x38];                     // 0x148
    void* pTerminatedCallback;                             // 0x180

    void Initialize(bool abEditor, int aiIssuerId);        // src: PC_PDB_2019 0x142572260
};
}

// Starts the platform services: the Bethesda.net gateway, the account, mods, Creation Club and core services managers.
void BSPlatform::BSBethesdaPlatform::Initialize(bool abEditor, int aiIssuerId)
{
    this->bEnablePlatform = DAT_1438ad930;
    this->bEditor = abEditor;

    if (this->bEnablePlatform && !this->bInitialized)
    {
        bnet::Product product;

        FUN_142576d90(this, 0);
        FUN_142576ef0(this, DAT_1436d4b40);

        FUN_1425b1d40(&this->Environment, DAT_1438ad948, true, this->bEditor, aiIssuerId);

        const char* pString = this->Environment.sBeamKey != 0 ? this->Environment.sBeamKey : DAT_142c4bb83;

        product.m_beamKey.Clear();
        FUN_14257a1c0(&product.m_beamKey, pString);

        product.m_webPurifyKey.Clear();
        FUN_14257a450(&product.m_webPurifyKey, DAT_142c4bb83, FUN_14259b740(DAT_142c4bb83));

        product.m_oauthClientId.Clear();
        product.m_applicationId.Clear();
        product.m_notificationsProductId.Clear();
        product.m_gspApiKey.Clear();
        FUN_14257a450(&product.m_gspApiKey, DAT_142c4bb83, FUN_14259b740(DAT_142c4bb83));

        product.m_bnetKey.Clear();
        product.m_shouldUseBeamAuth = true;
        product.m_loggingProductId = 0;
        product.m_loggingSecretKey.Clear();
        product.m_BILoggingPlatform = 0;
        product.m_automatedMetricsLogging = true;

        FUN_14259b920(DAT_142c4bb83, product.m_name, 0x80);
        FUN_14259b920(DAT_142c4bb83, product.m_version, 0x20);
        FUN_14259b920(DAT_143038598, product.m_name, 0x80);

        product.m_shouldUseBeamAuth = true;

        const char* pOAuthId = this->Environment.sOAuthId != 0 ? this->Environment.sOAuthId : DAT_142c4bb83;
        product.m_oauthClientId.Clear();
        FUN_14257a1c0(&product.m_oauthClientId, pOAuthId);

        const char* pLoggingKey = this->Environment.sLoggingKey != 0 ? this->Environment.sLoggingKey : DAT_142c4bb83;
        product.m_loggingSecretKey.Clear();
        FUN_14257a560(&product.m_loggingSecretKey, pLoggingKey);

        product.m_loggingProductId = this->Environment.iLoggingProductId;
        product.m_automatedMetricsLogging = false;

        bnet::Gateway gateway;
        bnet::_FUN_1425ad3c0 servers(*FUN_1425ad180(&gateway, FUN_14259bdb0(this->Environment.eEnvironment)));

        bnet::_FUN_1425ae1f0 options(bnet::_FUN_1425a7e60(malloc, free), 0, 4, false);
        FUN_1425ae640(&options, 5, true);
        FUN_1425ae640(&options, 15, true);
        FUN_1425ae640(&options, 4, true);
        FUN_1425ae640(&options, 14, true);
        FUN_1425ae640(&options, 2, true);
        FUN_1425ae640(&options, 6, true);
        FUN_1425ae640(&options, 10, true);
        FUN_1425ae610(&options, DAT_1438ad918);


        int bnetResult = FUN_1425b0340(&product,
                                       FUN_1425acda0(this->sLanguageCode.c_str()),
                                       &servers,
                                       this->pTerminatedCallback, bnet::_FUN_142577860(FUN_1425772d0), &options);

        if (bnetResult == 0)
        {
            this->bInitialized = true;

            if (this->pAccountManager == 0)
            {
                BSBNetAccountManager* pManager = new BSBNetAccountManager(this);
                this->pAccountManager = pManager;
                if (pManager != 0)
                    pManager->Initialize(this->Environment.iEntitlementsProductId);
            }

            if (this->pModsManager == 0)
            {
                this->pModsManager = new BSModsManager(this, this->pAccountManager);
                if (this->pModsManager != 0)
                    this->pModsManager->Initialize();
            }

            if (this->pCreationClubManager == 0)
            {
                this->pCreationClubManager = new BSCreationClubManager(this, this->pAccountManager);
                if (this->pCreationClubManager != 0)
                    FUN_1425c3fc0(this->pCreationClubManager);
            }

            if (this->pCoreServicesManager == 0)
            {
                this->pCoreServicesManager = new BSCoreServicesManager(this);
                if (this->pCoreServicesManager != 0)
                    this->pCoreServicesManager->Initialize(this->Environment.iMotdProductId);
            }

            FUN_1425b0f80(this->BizIntEventManager);
        }
    }
}
}   // namespace f4m_142572260

// @f4 0x142572740
namespace f4m_142572740 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* manager, void* state);

struct PlatformServices {
    uint8_t unk00[0xa0];
    void* accountManager;
    void* modsManager;
    void* contentManager;
    void* coreServices;
    uint8_t eventManager[8];
};

void FUN_1425b0f90(void* eventManager);
void FUN_1425da120(void* manager);
void FUN_1425c3fd0(void* manager);
void FUN_14257cc60(void* manager);
void FUN_1425b2850(void* manager);
void FUN_1425b0ba0();
void FUN_1425da0a0(void* manager);
void FUN_1425c3fb0(void* manager);
void FUN_14257cc20(void* manager);
void FUN_1425b27b0(void* manager);

// Shuts down the platform services, then destroys and frees each manager.
void FUN_142572740(PlatformServices* services)
{
    FUN_1425b0f90(services->eventManager);
    if (services->coreServices) {
        FUN_1425da120(services->coreServices);
    }
    if (services->contentManager) {
        FUN_1425c3fd0(services->contentManager);
    }
    if (services->modsManager) {
        FUN_14257cc60(services->modsManager);
    }
    if (services->accountManager) {
        FUN_1425b2850(services->accountManager);
    }
    FUN_1425b0ba0();

    void* coreServices = services->coreServices;
    if (coreServices) {
        FUN_1425da0a0(coreServices);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(coreServices, false);
    }
    void* contentManager = services->contentManager;
    services->coreServices = 0;
    if (contentManager) {
        FUN_1425c3fb0(contentManager);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(contentManager, false);
    }
    void* modsManager = services->modsManager;
    services->contentManager = 0;
    if (modsManager) {
        FUN_14257cc20(modsManager);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(modsManager, false);
    }
    void* accountManager = services->accountManager;
    services->modsManager = 0;
    if (accountManager) {
        FUN_1425b27b0(accountManager);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(accountManager, false);
    }
    services->accountManager = 0;
}
}   // namespace f4m_142572740

// @f4 0x1425728f0
namespace f4m_1425728f0 {
struct Object;

struct Object
{
	char pad00[0x9];
	unsigned char u9;
	unsigned char ua;
	char pad0b[0x95];
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
};

void FUN_1425b0830();
void FUN_1425b28a0(unsigned __int64);
void FUN_14257cc70(unsigned __int64);
void FUN_1425c3fe0(unsigned __int64);
void FUN_1425da130(unsigned __int64);

void FUN_1425728f0(Object* apThis)
{
	if (apThis->u9)
	{
	if (apThis->ua)
	{
	FUN_1425b0830();
	unsigned __int64 v0 = apThis->ua0;
	if (v0)
	{
	FUN_1425b28a0(v0);
	}
	unsigned __int64 v1 = apThis->ua8;
	if (v1)
	{
	FUN_14257cc70(v1);
	}
	unsigned __int64 v2 = apThis->ub0;
	if (v2)
	{
	FUN_1425c3fe0(v2);
	}
	unsigned __int64 v3 = apThis->ub8;
	if (v3)
	{
	FUN_1425da130(v3);
	return;
	}
	}
	}
}
}   // namespace f4m_1425728f0

// @f4 0x142572960
namespace f4m_142572960 {
struct UpdateHandler;

struct UpdateState
{
    void* dispatch;
    bool active;
    bool attached;
    bool ready;
    uint8_t instanceData[0x95];
    UpdateHandler* handler;
};

bool FUN_1425b28d0(UpdateHandler* handler, bool advance);

bool FUN_142572960(const UpdateState* state, bool advance)
{
    if (state->attached && state->ready)
    {
        UpdateHandler* handler = state->handler;
        if (handler)
        {
            return FUN_1425b28d0(handler, advance);
        }
    }
    return false;
}
}   // namespace f4m_142572960

// @f4 0x142572990
namespace f4m_142572990 {
extern int FUN_1425b29b0(void* object);

class Object
{
public:
    int FUN_142572990();

    uint8_t unknown000[0x9];
    uint8_t unknown009;
    uint8_t unknown00a[0x96];
    void* unknown0a0;
};

int Object::FUN_142572990()
{
    if (unknown009 != 0) {
        if (unknown0a0 != NULL)
            return FUN_1425b29b0(unknown0a0);
        return 6;
    }
    return 5;
}
}   // namespace f4m_142572990

// @f4 0x1425729c0
namespace f4m_1425729c0 {
namespace BSPlatform
{
    enum BNetResult { BNET_OK = 0 };

    typedef std::function<void (BNetResult, uint64_t)> LoginCallback;

    class BSBNetAccountManager
    {
    public:
        uint64_t LoginAsync(const char* apUsername, const char* apPassword, LoginCallback aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();
        uint64_t LoginAsync(const char* apUsername, const char* apPassword, LoginCallback aCallback);

        char pad08[1];
        bool bEnablePlatform;                   // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;  // 0xa0
    };

    // src: PC_PDB_2019 0x1425729c0
    uint64_t BSBethesdaPlatform::LoginAsync(const char* apUsername, const char* apPassword, LoginCallback aCallback)
    {
        uint64_t result = (uint64_t)-1;
        if (bEnablePlatform && pAccountManager)
            result = pAccountManager->LoginAsync(apUsername, apPassword, aCallback);
        return result;
    }
}
}   // namespace f4m_1425729c0

// @f4 0x142572ae0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142572ae0 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142572ae0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142572ae0 Fn_t;
extern uint64_t FUN_1425b2e70(void* apMgr, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr_142572ae0 {
    uint8_t dummy;
};

struct Platform_142572ae0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142572ae0* pMgr;

    uint64_t LoginSteamAsync(void* apData, uint64_t uSize, Fn_t cb);
};

// Forwards LoginSteamAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142572ae0
uint64_t Platform_142572ae0::LoginSteamAsync(void* apData, uint64_t uSize, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425b2e70(pMgr, apData, uSize, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142572ae0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142572c00
namespace f4m_142572c00 {
// src: PDB 1.10.155


namespace BSPlatform
{
enum BNetResult
{
    BNET_RESULT_OK = 0
};

class BSBNetAccountManager;

class BSBethesdaPlatform
{
public:
    uint64_t LoginPS4Async(std::function<void(BNetResult, uint64_t)> callback);

private:
    uint8_t m_unk00[0x09];                    // 0x000
    bool m_bReady;                            // 0x009
    uint8_t m_unk0A[0x96];                    // 0x00A
    BSBNetAccountManager* m_pAccountManager;  // 0x0A0
};

class BSBNetAccountManager
{
public:
    uint64_t LoginPS4Async(std::function<void(BNetResult, uint64_t)> callback);
};

uint64_t BSBethesdaPlatform::LoginPS4Async(std::function<void(BNetResult, uint64_t)> callback)
{
    uint64_t result = (uint64_t)-1;
    if (m_bReady && m_pAccountManager)
        result = m_pAccountManager->LoginPS4Async(callback);
    return result;
}
}  // namespace BSPlatform
}   // namespace f4m_142572c00

// @f4 0x142572d00
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142572d00 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142572d00;

} // namespace BSPlatform

typedef BSPlatform::Fn_142572d00 Fn_t;
extern uint64_t FUN_1425b3410(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142572d00 {
    uint8_t dummy;
};

struct Platform_142572d00 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142572d00* pMgr;

    uint64_t LoginXboxOneAsync(Fn_t cb);
};

// Forwards LoginXboxOneAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142572d00
uint64_t Platform_142572d00::LoginXboxOneAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425b3410(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142572d00
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142572dd0
namespace f4m_142572dd0 {
struct FUN_142572dd0_Target
{
    uint8_t unk00[0x9];
    uint8_t flag;
    uint8_t unk0a[0x90];
    void* unk0a0;
};

extern "C" int32_t FUN_1425b34a0(void* self);

extern "C" int32_t FUN_142572dd0(FUN_142572dd0_Target* self)
{
    if (self->flag != 0)
    {
        if (self->unk0a0 != nullptr)
        {
            return FUN_1425b34a0(self->unk0a0);
        }

        return 6;
    }

    return 5;
}
}   // namespace f4m_142572dd0

// @f4 0x142572e00
namespace f4m_142572e00 {
extern const char DAT_142c4bb83;
extern const char* FUN_1425abaa0(uint32_t id);

struct LocalizedForm_142572e00
{
    uint8_t unk00[0x80];
    const char* name;
    uint16_t nameLength;
};

static inline const char* nameOf_142572e00(LocalizedForm_142572e00* form)
{
    return form->name != 0 ? form->name : &DAT_142c4bb83;
}

bool FUN_142572e00(LocalizedForm_142572e00* form)
{
    bool result = false;
    if (form->nameLength != 0) {
        if (_stricmp(nameOf_142572e00(form), FUN_1425abaa0(0xe2)) == 0 || _stricmp(nameOf_142572e00(form), FUN_1425abaa0(0x1d)) == 0 || _stricmp(nameOf_142572e00(form), FUN_1425abaa0(0xaf)) == 0 || _stricmp(nameOf_142572e00(form), FUN_1425abaa0(0xd9)) == 0)
            result = true;
    }
    return result;
}
}   // namespace f4m_142572e00

// @f4 0x142572f40
namespace f4m_142572f40 {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSBNetAccountInfo;

    class BSBNetAccountManager
    {
    public:
        unsigned __int64 CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142572f40
        unsigned __int64 CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa0 - 0x0a];
        BSBNetAccountManager* pAccountManager;        // 0xa0
    };

    unsigned __int64 BSBethesdaPlatform::CreateQuickAccountAsync(const BSBNetAccountInfo& arAccountInfo, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pAccountManager)
            id = pAccountManager->CreateQuickAccountAsync(arAccountInfo, aCallback);
        return id;
    }
}
}   // namespace f4m_142572f40
