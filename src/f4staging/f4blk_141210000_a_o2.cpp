// src/f4staging/f4blk_141210000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x14121a010
namespace f4m_14121a010 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d81dd8[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone* CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestFlyingAttack_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d81dd8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a010

// @f4 0x14121a0a0
namespace f4m_14121a0a0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_CoveredPath_RequestHover_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d819d8[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestHover_DestinationNone* path);
void FUN_1407945b0(void* request);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestHover_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestHover_DestinationNone* CombatPathT_CoveredPath_RequestHover_DestinationNone_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestHover_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d819d8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1407945b0(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a0a0

// @f4 0x14121a140
namespace f4m_14121a140 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestLanding_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d815d8[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestLanding_DestinationLocation* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestLanding_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestLanding_DestinationLocation* CombatPathT_CoveredPath_RequestLanding_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestLanding_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d815d8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a140

// @f4 0x14121a1d0
namespace f4m_14121a1d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141210cd0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14121a1d0(void* apArg1, int apArg2)
{
    FUN_141210cd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14121a1d0

// @f4 0x14121a230
namespace f4m_14121a230 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141210d60(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14121a230(void* apArg1, int apArg2)
{
    FUN_141210d60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14121a230

// @f4 0x14121a290
namespace f4m_14121a290 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestOrbit_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d811d8[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestOrbit_DestinationLocation* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestOrbit_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestOrbit_DestinationLocation* CombatPathT_CoveredPath_RequestOrbit_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestOrbit_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d811d8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a290

// @f4 0x14121a320
namespace f4m_14121a320 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d80158[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation* CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestRotatePath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d80158;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a320

// @f4 0x14121a3b0
namespace f4m_14121a3b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_CoveredPath_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d7e8a8[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x78)
extern const void* const DAT_142d7e9a0[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestStandard_DestinationActor* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestStandard_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestStandard_DestinationActor* CombatPathT_CoveredPath_RequestStandard_DestinationActor_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestStandard_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d7e8a8;
    path->destinationVtable = DAT_142d7e9a0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a3b0

// @f4 0x14121a450
namespace f4m_14121a450 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d7e058[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestStandard_DestinationLocation* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestStandard_DestinationLocation* CombatPathT_CoveredPath_RequestStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d7e058;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a450

// @f4 0x14121a4e0
namespace f4m_14121a4e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_CoveredPath_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const DAT_142d7e468[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x78)
extern const void* const DAT_142d7e560[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestStandard_DestinationRef* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestStandard_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestStandard_DestinationRef* CombatPathT_CoveredPath_RequestStandard_DestinationRef_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestStandard_DestinationRef* path, uint32_t flags)
{
    path->vtable = DAT_142d7e468;
    path->destinationVtable = DAT_142d7e560;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a4e0

// @f4 0x14121a580
namespace f4m_14121a580 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d7fd58[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation* CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestStraightPath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d7fd58;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a580

// @f4 0x14121a610
namespace f4m_14121a610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141211000(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14121a610(void* apArg1, int apArg2)
{
    FUN_141211000(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14121a610

// @f4 0x14121a670
namespace f4m_14121a670 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412110d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14121a670(void* apArg1, int apArg2)
{
    FUN_1412110d0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14121a670

// @f4 0x14121a6d0
namespace f4m_14121a6d0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x40];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6B@
extern const void* const DAT_142d82178[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6BCombatPathDestinationFollowActor@@@ (offset 0x40)
extern const void* const DAT_142d82270[];
void FUN_1411d9840(CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);
void FUN_141211b30(void* request);
void FUN_1411d8ee0(CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path, uint32_t flags)
{
    path->vtable = DAT_142d82178;
    path->destinationVtable = DAT_142d82270;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_141211b30(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a6d0

// @f4 0x14121a780
namespace f4m_14121a780 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_Path_RequestFlight_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d80c98[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const DAT_142d80d90[];
void FUN_1411d9840(CombatPathT_Path_RequestFlight_DestinationActor* path);
void FUN_1411d8ee0(CombatPathT_Path_RequestFlight_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestFlight_DestinationActor* CombatPathT_Path_RequestFlight_DestinationActor_ScalarDeletingDestructor(CombatPathT_Path_RequestFlight_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d80c98;
    path->destinationVtable = DAT_142d80d90;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a780

// @f4 0x14121a820
namespace f4m_14121a820 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestFlight_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d80458[];
void FUN_1411d9840(CombatPathT_Path_RequestFlight_DestinationLocation* path);
void FUN_1411d8ee0(CombatPathT_Path_RequestFlight_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestFlight_DestinationLocation* CombatPathT_Path_RequestFlight_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestFlight_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d80458;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a820

// @f4 0x14121a8b0
namespace f4m_14121a8b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_Path_RequestFlight_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const DAT_142d80858[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x40)
extern const void* const DAT_142d80950[];
void FUN_1411d9840(CombatPathT_Path_RequestFlight_DestinationRef* path);
void FUN_1411d8ee0(CombatPathT_Path_RequestFlight_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestFlight_DestinationRef* CombatPathT_Path_RequestFlight_DestinationRef_ScalarDeletingDestructor(CombatPathT_Path_RequestFlight_DestinationRef* path, uint32_t flags)
{
    path->vtable = DAT_142d80858;
    path->destinationVtable = DAT_142d80950;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a8b0

// @f4 0x14121a950
namespace f4m_14121a950 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_Path_RequestFlyingAttack_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d81cd8[];
void FUN_1411d9840(CombatPathT_Path_RequestFlyingAttack_DestinationNone* path);
void FUN_1411d8ee0(CombatPathT_Path_RequestFlyingAttack_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestFlyingAttack_DestinationNone* CombatPathT_Path_RequestFlyingAttack_DestinationNone_ScalarDeletingDestructor(CombatPathT_Path_RequestFlyingAttack_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d81cd8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121a950

// @f4 0x14121a9e0
namespace f4m_14121a9e0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Intrusively counted object deleted through its first virtual (the deleting destructor).
class RefObject
{
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;  // 0x08
};

// Counted pointer released on destruction.
struct RefPointer
{
    ~RefPointer()
    {
        RefObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->DeleteThis(1);
    }

    RefObject* object;
};

struct PathSmoother;

void FUN_1407945b0(PathSmoother* smoother) throw();

// Path smoothing state torn down by its own routine.
struct PathSmoother
{
    ~PathSmoother() { FUN_1407945b0(this); }

    uint8_t data[0x10];
};

// Base combat path; its teardown runs out of line.  src: RTTI
class CombatPath
{
public:
    virtual void Update();

    uint8_t pad08[0xc];
    uint32_t state;  // 0x14
    uint8_t pad18[0x28];
};

void FUN_1411d9840(CombatPath* path) throw();
void FUN_1411d8ee0(CombatPath* path) throw();

class CombatPathRequestHover;
class CombatPathDestinationNone;

// Combat path specialised by request and destination type; cancels a running request on destruction.  src: RTTI
template <class Base, class Request, class Destination>
class CombatPathT : public Base
{
public:
    virtual ~CombatPathT()
    {
        if (this->state >= 1 && this->state <= 4)
            FUN_1411d9840(this);
    }

    RefPointer target;      // 0x40
    PathSmoother smoother;  // 0x48
};

// Hover path with no destination.
class HoverPath : public CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>
{
public:
    HoverPath* FUN_14121a9e0(uint32_t flags);
};

// Deleting destructor: tears the path down to its base and frees it when asked to.
HoverPath* HoverPath::FUN_14121a9e0(uint32_t flags)
{
    this->CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::~CombatPathT();
    FUN_1411d8ee0(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14121a9e0

// @f4 0x14121aa80
namespace f4m_14121aa80 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestLanding_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d814d8[];
void FUN_1411d9840(CombatPathT_Path_RequestLanding_DestinationLocation* path);
void FUN_1411d8ee0(CombatPathT_Path_RequestLanding_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestLanding_DestinationLocation* CombatPathT_Path_RequestLanding_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestLanding_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d814d8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121aa80

// @f4 0x14121ab10
namespace f4m_14121ab10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141211420(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14121ab10(void* apArg1, int apArg2)
{
    FUN_141211420(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14121ab10

// @f4 0x14121ab70
namespace f4m_14121ab70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412114a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14121ab70(void* apArg1, int apArg2)
{
    FUN_1412114a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14121ab70

// @f4 0x14121abd0
namespace f4m_14121abd0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestOrbit_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d810d8[];
void FUN_1411d9840(CombatPathT_Path_RequestOrbit_DestinationLocation* path);
void FUN_1411d8ee0(CombatPathT_Path_RequestOrbit_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestOrbit_DestinationLocation* CombatPathT_Path_RequestOrbit_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestOrbit_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d810d8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121abd0

// @f4 0x14121ac60
namespace f4m_14121ac60 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestRotatePath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d80058[];
void FUN_1411d9840(CombatPathT_Path_RequestRotatePath_DestinationLocation* path);
void FUN_1411d8ee0(CombatPathT_Path_RequestRotatePath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestRotatePath_DestinationLocation* CombatPathT_Path_RequestRotatePath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestRotatePath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d80058;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121ac60

// @f4 0x14121acf0
namespace f4m_14121acf0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_Path_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d7e798[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const DAT_142d7e890[];
void FUN_1411d9840(CombatPathT_Path_RequestStandard_DestinationActor* path);
void FUN_1411d8ee0(CombatPathT_Path_RequestStandard_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestStandard_DestinationActor* CombatPathT_Path_RequestStandard_DestinationActor_ScalarDeletingDestructor(CombatPathT_Path_RequestStandard_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d7e798;
    path->destinationVtable = DAT_142d7e890;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121acf0

// @f4 0x14121ad90
namespace f4m_14121ad90 {
struct MemoryManager;

struct PathDestination
{
    virtual void Destroy(uint32_t flags);
    volatile long references;
};

struct LocationCombatPath
{
    const void* vtable;
    std::aligned_storage<0xc, 4>::type baseState;
    uint32_t status;
    std::aligned_storage<0x28, 8>::type requestState;
    PathDestination* destination;
};

extern const void* DAT_142d7df58[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1411d9840(LocationCombatPath* path);
void FUN_1411d8ee0(LocationCombatPath* path);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

LocationCombatPath* FUN_14121ad90(LocationCombatPath* path, uint32_t flags)
{
    path->vtable = DAT_142d7df58;
    if (path->status - 1u <= 3u)
        FUN_1411d9840(path);

    PathDestination* destination = path->destination;
    if (destination && _InterlockedDecrement(&destination->references) == 0)
        destination->Destroy(1);

    FUN_1411d8ee0(path);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, path, false);
    }
    return path;
}
}   // namespace f4m_14121ad90

// @f4 0x14121ae20
namespace f4m_14121ae20 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_Path_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const DAT_142d7e358[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x40)
extern const void* const DAT_142d7e450[];
void FUN_1411d9840(CombatPathT_Path_RequestStandard_DestinationRef* path);
void FUN_1411d8ee0(CombatPathT_Path_RequestStandard_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestStandard_DestinationRef* CombatPathT_Path_RequestStandard_DestinationRef_ScalarDeletingDestructor(CombatPathT_Path_RequestStandard_DestinationRef* path, uint32_t flags)
{
    path->vtable = DAT_142d7e358;
    path->destinationVtable = DAT_142d7e450;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121ae20

// @f4 0x14121aec0
namespace f4m_14121aec0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// A reference-counted object released through its virtual destructor.
class CombatPathRefObject {
public:
    virtual ~CombatPathRefObject();

    volatile long refCount;
};

// CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestStraightPath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d7fc58[];
void FUN_1411d9840(CombatPathT_Path_RequestStraightPath_DestinationLocation* path);
void FUN_1411d8ee0(CombatPathT_Path_RequestStraightPath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestStraightPath_DestinationLocation* CombatPathT_Path_RequestStraightPath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestStraightPath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d7fc58;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_14121aec0

// @f4 0x14121af50
namespace f4m_14121af50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141211730(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14121af50(void* apArg1, int apArg2)
{
    FUN_141211730(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14121af50

// @f4 0x14121afb0
namespace f4m_14121afb0 {
// FUN_14121afb0: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class CombatValueNode
{
public:
    virtual CombatValueNode* FUN_14121afb0(unsigned int a_flags);

    void FUN_1412117e0();
};

CombatValueNode* CombatValueNode::FUN_14121afb0(unsigned int a_flags)
{
    FUN_1412117e0();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14121afb0
