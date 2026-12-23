// src/f4staging/f4blk_142570000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x1425740e0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425740e0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_1425740e0;

} // namespace BSPlatform

typedef BSPlatform::Fn_1425740e0 Fn_t;
extern uint64_t FUN_14257e010(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_1425740e0 {
    uint8_t dummy;
};

struct Platform_1425740e0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_1425740e0* pMgr;

    uint64_t GetUGCAsync(const void* apArg, Fn_t cb);
};

// Forwards GetUGCAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x1425740e0
uint64_t Platform_1425740e0::GetUGCAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_14257e010(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_1425740e0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425741f0
namespace f4m_1425741f0 {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSModsManager
    {
    public:
        unsigned __int64 DeleteUGCAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x1425741f0
        unsigned __int64 DeleteUGCAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa8 - 0x0a];
        BSModsManager* pModsManager;        // 0xa8
    };

    unsigned __int64 BSBethesdaPlatform::DeleteUGCAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            id = pModsManager->DeleteUGCAsync(apContentId, aCallback);
        return id;
    }
}
}   // namespace f4m_1425741f0

// @f4 0x142574300
namespace f4m_142574300 {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSModsManager
    {
    public:
        unsigned __int64 SubscribeAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142574300
        unsigned __int64 SubscribeAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa8 - 0x0a];
        BSModsManager* pModsManager;        // 0xa8
    };

    unsigned __int64 BSBethesdaPlatform::SubscribeAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            id = pModsManager->SubscribeAsync(apContentId, aCallback);
        return id;
    }
}
}   // namespace f4m_142574300

// @f4 0x142574410
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574410 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142574410;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574410 Fn_t;
extern uint64_t FUN_14257f650(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142574410 {
    uint8_t dummy;
};

struct Platform_142574410 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574410* pMgr;

    uint64_t UnsubscribeAsync(const void* apArg, Fn_t cb);
};

// Forwards UnsubscribeAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574410
uint64_t Platform_142574410::UnsubscribeAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_14257f650(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574410
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574520
namespace f4m_142574520 {
namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    class BSModsManager
    {
    public:
        unsigned __int64 FollowAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);
    };

    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        // src: PC_PDB_2019 0x142574520
        unsigned __int64 FollowAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback);

        char pad08;
        bool bEnablePlatform;               // 0x09
        char pad0a[0xa8 - 0x0a];
        BSModsManager* pModsManager;        // 0xa8
    };

    unsigned __int64 BSBethesdaPlatform::FollowAsync(const char* apContentId, std::function<void (BNetResult, unsigned __int64)> aCallback)
    {
        unsigned __int64 id = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            id = pModsManager->FollowAsync(apContentId, aCallback);
        return id;
    }
}
}   // namespace f4m_142574520

// @f4 0x142574630
namespace f4m_142574630 {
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

class BSModsManager
{
public:
    unsigned __int64 UnfollowAsync(const char* apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback);
};

class BSBethesdaPlatform : public BSTSingletonSDM<BSBethesdaPlatform, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSBethesdaPlatform();

    unsigned __int64 UnfollowAsync(const char* apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback);

    bool bEnablePlatform;  // +0x09
    bool bInitialized;     // +0x0a
    bool bEditor;          // +0x0b
    char m_pad0c[0xa8 - 0x0c];
    BSModsManager* pModsManager;  // +0xa8
};

// src: PC_PDB_2019 0x142574630
unsigned __int64 BSBethesdaPlatform::UnfollowAsync(const char* apContentId, std::function<void(BNetResult, unsigned __int64)> aCallback)
{
    unsigned __int64 uiRequestID = (unsigned __int64)-1;
    if (bEnablePlatform && pModsManager)
    {
        uiRequestID = pModsManager->UnfollowAsync(apContentId, aCallback);
    }
    return uiRequestID;
}

}  // namespace BSPlatform
}   // namespace f4m_142574630

// @f4 0x142574740
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574740 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142574740;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574740 Fn_t;
extern uint64_t FUN_14257fff0(void* apMgr, const char*, int32_t, Fn_t);

namespace BSPlatform {

struct SubMgr_142574740 {
    uint8_t dummy;
};

struct Platform_142574740 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574740* pMgr;

    uint64_t RateContentAsync(const char* apStr, int32_t iVal, Fn_t cb);
};

// Forwards RateContentAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574740
uint64_t Platform_142574740::RateContentAsync(const char* apStr, int32_t iVal, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_14257fff0(pMgr, apStr, iVal, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574740
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574860
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574860 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142574860;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574860 Fn_t;
extern uint64_t FUN_142580360(void* apMgr, const char*, int32_t, const char*, Fn_t);

namespace BSPlatform {

struct SubMgr_142574860 {
    uint8_t dummy;
};

struct Platform_142574860 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574860* pMgr;

    uint64_t FlagContentAsync(const char* apStr, int32_t eType, const char* apReason, Fn_t cb);
};

// Forwards FlagContentAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574860
uint64_t Platform_142574860::FlagContentAsync(const char* apStr, int32_t eType, const char* apReason, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_142580360(pMgr, apStr, eType, apReason, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574860
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574990
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574990 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574990;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574990 Fn_t;
extern uint64_t FUN_142580720(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142574990 {
    uint8_t dummy;
};

struct Platform_142574990 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574990* pMgr;

    uint64_t GetAuthoredContentListAsync(Fn_t cb);
};

// Forwards GetAuthoredContentListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574990
uint64_t Platform_142574990::GetAuthoredContentListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_142580720(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574990
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574a90
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574a90 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574a90;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574a90 Fn_t;
extern uint64_t FUN_142580c20(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142574a90 {
    uint8_t dummy;
};

struct Platform_142574a90 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574a90* pMgr;

    uint64_t GetSubscribedContentListAsync(Fn_t cb);
};

// Forwards GetSubscribedContentListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574a90
uint64_t Platform_142574a90::GetSubscribedContentListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_142580c20(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574a90
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574b90
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574b90 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574b90;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574b90 Fn_t;
extern uint64_t FUN_1425811a0(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142574b90 {
    uint8_t dummy;
};

struct Platform_142574b90 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574b90* pMgr;

    uint64_t GetFollowedContentListAsync(Fn_t cb);
};

// Forwards GetFollowedContentListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574b90
uint64_t Platform_142574b90::GetFollowedContentListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425811a0(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574b90
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574c90
namespace f4m_142574c90 {
// src: PC_PDB_2019 0x142574c90
// unsigned __int64 BSPlatform::BSBethesdaPlatform::GetFeaturedContentListAsync(std::function<...> aCallback):
// hands the request to the mods manager when the platform is enabled; returns the request id, or -1.

class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray;

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BNetResult)
    enum BNetResult
    {
        kSuccess = 0
    };

    class BSUserContent;

    typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)>
        FeaturedContentCallback;

    // src: PC_PDB_2019 (BSPlatform::BSModsManager)
    class BSModsManager
    {
    public:
        unsigned __int64 GetFeaturedContentListAsync(FeaturedContentCallback aCallback);
    };

    // src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform, reduced)
    class BSBethesdaPlatform
    {
    public:
        virtual ~BSBethesdaPlatform();

        unsigned __int64 GetFeaturedContentListAsync(FeaturedContentCallback aCallback);

        char unk08;                      // 08 (BSTSingletonSDM base)
        bool bEnablePlatform;            // 09
        bool bInitialized;               // 0A
        bool bEditor;                    // 0B
        char unk0C[0xA8 - 0x0C];
        BSModsManager* pModsManager;     // A8
    };

    unsigned __int64 BSBethesdaPlatform::GetFeaturedContentListAsync(FeaturedContentCallback aCallback)
    {
        unsigned __int64 uiRequestID = (unsigned __int64)-1;
        if (bEnablePlatform && pModsManager)
            uiRequestID = pModsManager->GetFeaturedContentListAsync(aCallback);
        return uiRequestID;
    }
}
}   // namespace f4m_142574c90

// @f4 0x142574d90
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574d90 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574d90;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574d90 Fn_t;
extern uint64_t FUN_142581ac0(void* apMgr, const void*, Fn_t);

namespace BSPlatform {

struct SubMgr_142574d90 {
    uint8_t dummy;
};

struct Platform_142574d90 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574d90* pMgr;

    uint64_t SearchContentAsync(const void* apArg, Fn_t cb);
};

// Forwards SearchContentAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574d90
uint64_t Platform_142574d90::SearchContentAsync(const void* apArg, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_142581ac0(pMgr, apArg, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574d90
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574e70
namespace f4m_142574e70 {
struct FUN_142574e70_Part;
int32_t FUN_1425820c0(FUN_142574e70_Part* part);

// Reasoned: state: 5 when inactive (0x09), else from the part (0xa8), 6 without one.
struct FUN_142574e70_Object
{
    int32_t FUN_142574e70() const;

    uint8_t        unk00[9];
    bool           active; // 0x09
    uint8_t        unk0a[0xa8 - 0xa];
    FUN_142574e70_Part*   part;   // 0xa8
};

int32_t FUN_142574e70_Object::FUN_142574e70() const
{
    if (active)
    {
        if (part)
            return FUN_1425820c0(part);
        return 6;
    }
    return 5;
}
}   // namespace f4m_142574e70

// @f4 0x142574ea0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574ea0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574ea0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574ea0 Fn_t;
extern uint64_t FUN_142582250(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142574ea0 {
    uint8_t dummy;
};

struct Platform_142574ea0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574ea0* pMgr;

    uint64_t GetCategoriesListAsync(Fn_t cb);
};

// Forwards GetCategoriesListAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574ea0
uint64_t Platform_142574ea0::GetCategoriesListAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_142582250(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574ea0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142574ff0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142574ff0 {
enum BNetResult {};
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(BNetResult, uint64_t)> Fn_142574ff0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142574ff0 Fn_t;
extern uint64_t FUN_1425826c0(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142574ff0 {
    uint8_t dummy;
};

struct Platform_142574ff0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x9e];
    SubMgr_142574ff0* pMgr;

    uint64_t GetBlacklistAsync(Fn_t cb);
};

// Forwards GetBlacklistAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142574ff0
uint64_t Platform_142574ff0::GetBlacklistAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = FUN_1425826c0(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142574ff0
#pragma pop_macro("_VARIADIC_MAX")
