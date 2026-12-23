// src/f4staging/f4blk_142570000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stddef.h>
#include <functional>
#include <utility>
#include "BSTArray.h"

// @f4 0x1425750c0
namespace f4m_1425750c0 {
extern int FUN_1425c4050(void* object);

class Object
{
public:
    int FUN_1425750c0();

    uint8_t unknown000[0x9];
    uint8_t unknown009;
    uint8_t unknown00a[0xa6];
    void* unknown0b0;
};

int Object::FUN_1425750c0()
{
    if (unknown009 != 0) {
        if (unknown0b0 != NULL)
            return FUN_1425c4050(unknown0b0);
        return 6;
    }
    return 5;
}
}   // namespace f4m_1425750c0

// @f4 0x1425750f0
namespace f4m_1425750f0 {
// BSPlatform::BSBethesdaPlatform::GetCreationAsync
// src: PDB 1.10.155 (name only; the body is reconstructed from the listing)


namespace BSPlatform
{
    enum BNetResult
    {
    };

    class BSCreation;

    class BSCreationClubManager
    {
    public:
        uint64_t GetCreationAsync(
            const char* name,
            std::function<void(BNetResult, uint64_t, const BSCreation&)> callback);
    };
}

// Stand-in for the platform object: only the two fields the function reads.
struct BSBethesdaPlatform
{
    uint8_t gap0000[9];                                  // +0x00
    uint8_t creationClubReady;                           // +0x09
    uint8_t gap000a[0xa6];                               // +0x0a
    BSPlatform::BSCreationClubManager* creationManager;  // +0xb0
};

uint64_t FUN_1425750f0(
    BSBethesdaPlatform* platform,
    const char* name,
    std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&)> callback)
{
    uint64_t result = static_cast<uint64_t>(-1);
    if (platform->creationClubReady && platform->creationManager)
        result = platform->creationManager->GetCreationAsync(name, callback);
    return result;
}
}   // namespace f4m_1425750f0

// @f4 0x142575200
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575200 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575200;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575200 Fn_t;
extern uint64_t FUN_1425c4480(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142575200 {
    uint8_t dummy;
};

struct Platform_142575200 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575200* pMgr;

    uint64_t PurchaseCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards PurchaseCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575200
uint64_t Platform_142575200::PurchaseCreationAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425c4480(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575200
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575310
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575310 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575310;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575310 Fn_t;
extern uint64_t FUN_1425c4820(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142575310 {
    uint8_t dummy;
};

struct Platform_142575310 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575310* pMgr;

    uint64_t GetWalletBalanceAsync(Fn_t cb);
};

// Forwards GetWalletBalanceAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575310
uint64_t Platform_142575310::GetWalletBalanceAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425c4820(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575310
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575410
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575410 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575410;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575410 Fn_t;
extern uint64_t FUN_1425c4b20(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142575410 {
    uint8_t dummy;
};

struct Platform_142575410 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575410* pMgr;

    uint64_t RefreshBNetEntitlementsAsync(Fn_t cb);
};

// Forwards RefreshBNetEntitlementsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575410
uint64_t Platform_142575410::RefreshBNetEntitlementsAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425c4b20(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575410
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575510
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575510 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575510;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575510 Fn_t;
extern uint64_t FUN_1425c4e10(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142575510 {
    uint8_t dummy;
};

struct Platform_142575510 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575510* pMgr;

    uint64_t RefreshFirstPartyEntitlementsAsync(Fn_t cb);
};

// Forwards RefreshFirstPartyEntitlementsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575510
uint64_t Platform_142575510::RefreshFirstPartyEntitlementsAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425c4e10(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575510
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575610
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575610 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575610;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575610 Fn_t;
extern uint64_t FUN_1425c5000(void* apMgr, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr_142575610 {
    uint8_t dummy;
};

struct Platform_142575610 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575610* pMgr;

    uint64_t RefreshSteamEntitlementsAsync(void* apData, uint64_t uSize, Fn_t cb);
};

// Forwards RefreshSteamEntitlementsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575610
uint64_t Platform_142575610::RefreshSteamEntitlementsAsync(void* apData, uint64_t uSize, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425c5000(pMgr, apData, uSize, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575610
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575730
namespace f4m_142575730 {
template <class T, class Allocator>
class BSTArray;

namespace BSPlatform {

enum BNetResult {};

class BSCreation;
class BSSearchParams;

typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> PurchasedCreationsCallback;

// src: PC_PDB_2019
class BSCreationClubManager {
public:
    unsigned __int64 GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams, PurchasedCreationsCallback aCallback);
};

// src: PC_PDB_2019
class BSBethesdaPlatform {
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams, PurchasedCreationsCallback aCallback);

    char cSingleton;                                // 08
    bool bEnablePlatform;                           // 09
    bool bInitialized;                              // 0a
    bool bEditor;                                   // 0b
    char pad0C[0xb0 - 0x0c];
    BSCreationClubManager* pCreationClubManager;    // b0
};

// src: PC_PDB_2019 0x142575730
unsigned __int64 BSBethesdaPlatform::GetPurchasedCreationsListAsync(const BSSearchParams& arSearchParams, PurchasedCreationsCallback aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pCreationClubManager)
        uiRequestID = pCreationClubManager->GetPurchasedCreationsListAsync(arSearchParams, aCallback);
    return uiRequestID;
}

}
}   // namespace f4m_142575730

// @f4 0x142575840
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575840 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575840;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575840 Fn_t;
extern uint64_t FUN_1425c5b10(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142575840 {
    uint8_t dummy;
};

struct Platform_142575840 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575840* pMgr;

    uint64_t GetFeaturedCreationsListAsync(Fn_t cb);
};

// Forwards GetFeaturedCreationsListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575840
uint64_t Platform_142575840::GetFeaturedCreationsListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425c5b10(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575840
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575940
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575940 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575940;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575940 Fn_t;
extern uint64_t FUN_1425c5eb0(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142575940 {
    uint8_t dummy;
};

struct Platform_142575940 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575940* pMgr;

    uint64_t SearchCreationsAsync(const void* apArg, Fn_t cb);
};

// Forwards SearchCreationsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575940
uint64_t Platform_142575940::SearchCreationsAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425c5eb0(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575940
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575a50
namespace f4m_142575a50 {
// src: PC_PDB_2019 0x142575a50

class DynamicMemoryManagementPol;

template <class T, int DELTA, class POLICY>
class BSStringT
{
public:
	T* pData;
	unsigned int uiSize;
	unsigned int uiCapacity;
};

template <class T, class ALLOCATOR>
class BSTArray;

namespace BSPlatform
{
	enum BNetResult
	{
		BNET_RESULT_OK = 0,
		BNET_RESULT_FAILED = 1,
		BNET_RESULT_ABORTED = 2,
		BNET_RESULT_TIMED_OUT = 3,
		BNET_RESULT_PENDING = 4,
		BNET_RESULT_INVALID_ARGUMENT = 5,
		BNET_RESULT_SERVICE_UNAVAILABLE = 6,
		BNET_RESULT_NOT_LOGGED_IN = 7,
	};

	enum BSBNetEnvironment
	{
		BNET_ENV_UNKNOWN = 0,
	};

	typedef std::function<void (BNetResult, unsigned __int64,
		BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> const&)> CategoriesListCallback;

	class BSCreationClubManager
	{
	public:
		unsigned __int64 GetCategoriesListAsync(CategoriesListCallback aCallback);
	};

	class BSBethesdaPlatform
	{
	public:
		virtual ~BSBethesdaPlatform();

		unsigned __int64 GetCreationClubCategoriesListAsync(CategoriesListCallback aCallback);

	private:
		bool bUnused08;
		bool bEnablePlatform;
		bool bInitialized;
		bool bEditor;
		char cUnused0C[4];
		BSBNetEnvironment Environment;
		char cUnused14[0x6C];
		BSStringT<char, -1, DynamicMemoryManagementPol> sCountryCode;
		BSStringT<char, -1, DynamicMemoryManagementPol> sLanguageCode;
		class BSBNetAccountManager* pAccountManager;
		class BSModsManager* pModsManager;
		BSCreationClubManager* pCreationClubManager;
	};
}

unsigned __int64 BSPlatform::BSBethesdaPlatform::GetCreationClubCategoriesListAsync(
	BSPlatform::CategoriesListCallback aCallback)
{
	unsigned __int64 uiRequestId = (unsigned __int64)-1;

	if (bEnablePlatform && pCreationClubManager)
		uiRequestId = pCreationClubManager->GetCategoriesListAsync(aCallback);

	return uiRequestId;
}
}   // namespace f4m_142575a50

// @f4 0x142575b40
namespace f4m_142575b40 {
struct TargetStruct
{
    uint8_t unk00[0x09];
    uint8_t flag;
    uint8_t unk0a[0xa1];
    void* unk0b0;
};

extern "C" uint32_t FUN_1425c6800(void* self);

extern "C" uint32_t FUN_142575b40(TargetStruct* self)
{
    if (self->flag != 0)
    {
        if (self->unk0b0 != nullptr)
        {
            return FUN_1425c6800(self->unk0b0);
        }

        return 6;
    }

    return 5;
}
}   // namespace f4m_142575b40

// @f4 0x142575b70
namespace f4m_142575b70 {
struct FUN_142575b70_Part;
int32_t FUN_1425c68d0(FUN_142575b70_Part* part);

// Reasoned: state: 5 when inactive (0x09), else from the part (0xb0), 6 without one.
struct FUN_142575b70_Object
{
    int32_t FUN_142575b70() const;

    uint8_t        unk00[9];
    bool           active; // 0x09
    uint8_t        unk0a[0xb0 - 0xa];
    FUN_142575b70_Part*   part;   // 0xb0
};

int32_t FUN_142575b70_Object::FUN_142575b70() const
{
    if (active)
    {
        if (part)
            return FUN_1425c68d0(part);
        return 6;
    }
    return 5;
}
}   // namespace f4m_142575b70

// @f4 0x142575ba0
namespace f4m_142575ba0 {
template <class T, class Allocator> class BSTArray;

namespace BSPlatform
{
	enum BNetResult {};
	class BSCreation;

	typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator>&)> CreationsCallback;

	class BSCreationClubManager
	{
	public:
		unsigned __int64 GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList, CreationsCallback aCallback);
	};

	class BSBethesdaPlatform
	{
	public:
		unsigned __int64 GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList, CreationsCallback aCallback);

		uint8_t unk00[9];
		bool bInitialized;                       // 09
		uint8_t unk0A[0xA6];
		BSCreationClubManager* pCreationClub;    // B0
	};

	// src: PC_PDB_2019 0x142575ba0
	unsigned __int64 BSBethesdaPlatform::GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int, BSTArrayHeapAllocator>& arEntitlementIdList, CreationsCallback aCallback)
	{
		unsigned __int64 requestId = static_cast<unsigned __int64>(-1);
		if (bInitialized && pCreationClub)
			requestId = pCreationClub->GetCreationsListFromVccsEntitlementsAsync(arEntitlementIdList, aCallback);
		return requestId;
	}
}
}   // namespace f4m_142575ba0

// @f4 0x142575cb0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575cb0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575cb0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575cb0 Fn_t;
extern uint64_t FUN_1425c7040(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142575cb0 {
    uint8_t dummy;
};

struct Platform_142575cb0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575cb0* pMgr;

    uint64_t GetVccsCatalogItemEntitlementListAsync(const void* apArg, Fn_t cb);
};

// Forwards GetVccsCatalogItemEntitlementListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575cb0
uint64_t Platform_142575cb0::GetVccsCatalogItemEntitlementListAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425c7040(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575cb0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575dc0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575dc0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575dc0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575dc0 Fn_t;
extern uint64_t FUN_1425c7470(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142575dc0 {
    uint8_t dummy;
};

struct Platform_142575dc0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575dc0* pMgr;

    uint64_t GetBundleChildCreationsAsync(const void* apArg, Fn_t cb);
};

// Forwards GetBundleChildCreationsAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575dc0
uint64_t Platform_142575dc0::GetBundleChildCreationsAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425c7470(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575dc0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575ed0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575ed0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142575ed0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575ed0 Fn_t;
extern uint64_t FUN_1425c7680(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142575ed0 {
    uint8_t dummy;
};

struct Platform_142575ed0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575ed0* pMgr;

    uint64_t CreateCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards CreateCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575ed0
uint64_t Platform_142575ed0::CreateCreationAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425c7680(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575ed0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142575fe0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142575fe0 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142575fe0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142575fe0 Fn_t;
extern uint64_t FUN_1425c7bd0(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142575fe0 {
    uint8_t dummy;
};

struct Platform_142575fe0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0xa6];
    SubMgr_142575fe0* pMgr;

    uint64_t UpdateCreationAsync(const void* apArg, Fn_t cb);
};

// Forwards UpdateCreationAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142575fe0
uint64_t Platform_142575fe0::UpdateCreationAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425c7bd0(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142575fe0
#pragma pop_macro("_VARIADIC_MAX")
