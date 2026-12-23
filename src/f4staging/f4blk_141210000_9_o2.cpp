// src/f4staging/f4blk_141210000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141219000
namespace f4m_141219000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14120fea0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141219000(void* apArg1, int apArg2)
{
    FUN_14120fea0(apArg1, apArg2);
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
}   // namespace f4m_141219000

// @f4 0x141219060
namespace f4m_141219060 {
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

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d813d8[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation* path);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestOrbit_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d813d8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862cd0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141219060

// @f4 0x1412190f0
namespace f4m_1412190f0 {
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

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d80358[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation* path);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestRotatePath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d80358;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862cd0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1412190f0

// @f4 0x141219180
namespace f4m_141219180 {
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

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d7eac8[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const DAT_142d7ebc0[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* path);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d7eac8;
    path->destinationVtable = DAT_142d7ebc0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862cd0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141219180

// @f4 0x141219220
namespace f4m_141219220 {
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

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d7e258[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation* path);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d7e258;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862cd0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141219220

// @f4 0x1412192b0
namespace f4m_1412192b0 {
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

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const DAT_142d7e688[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0xd0)
extern const void* const DAT_142d7e780[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* path);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestStandard_DestinationRef* path, uint32_t flags)
{
    path->vtable = DAT_142d7e688;
    path->destinationVtable = DAT_142d7e780;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862cd0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1412192b0

// @f4 0x141219350
namespace f4m_141219350 {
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

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@VCombatPathRequestStraightPath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d7ff58[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation* path);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestStraightPath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d7ff58;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862cd0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141219350

// @f4 0x1412193e0
namespace f4m_1412193e0 {
struct CombatPath;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141210140(CombatPath* path);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

CombatPath* FUN_1412193e0(CombatPath* path, uint32_t flags)
{
    FUN_141210140(path);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, path, false);
    }
    return path;
}
}   // namespace f4m_1412193e0

// @f4 0x141219440
namespace f4m_141219440 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141210210(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141219440(void* apArg1, int apArg2)
{
    FUN_141210210(apArg1, apArg2);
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
}   // namespace f4m_141219440

// @f4 0x1412194a0
namespace f4m_1412194a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412102f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412194a0(void* apArg1, int apArg2)
{
    FUN_1412102f0(apArg1, apArg2);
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
}   // namespace f4m_1412194a0

// @f4 0x141219500
namespace f4m_141219500 {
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

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d80eb8[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const DAT_142d80fb0[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestFlight_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d80eb8;
    path->destinationVtable = DAT_142d80fb0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141219500

// @f4 0x1412195a0
namespace f4m_1412195a0 {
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

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d80658[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation* CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestFlight_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d80658;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1412195a0

// @f4 0x141219630
namespace f4m_141219630 {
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

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const DAT_142d80a78[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x98)
extern const void* const DAT_142d80b70[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestFlight_DestinationRef* path, uint32_t flags)
{
    path->vtable = DAT_142d80a78;
    path->destinationVtable = DAT_142d80b70;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141219630

// @f4 0x1412196d0
namespace f4m_1412196d0 {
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

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestFlyingAttack@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d81ed8[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone* CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestFlyingAttack_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d81ed8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1412196d0

// @f4 0x141219760
namespace f4m_141219760 {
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

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestHover_DestinationNone {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestHover@@VCombatPathDestinationNone@@@@6B@
extern const void* const DAT_142d81ad8[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestHover_DestinationNone* path);
void FUN_1407945b0(void* request);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestHover_DestinationNone* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestHover_DestinationNone* CombatPathT_SharedPathT_Path_RequestHover_DestinationNone_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestHover_DestinationNone* path, uint32_t flags)
{
    path->vtable = DAT_142d81ad8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1407945b0(path->request);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141219760

// @f4 0x141219800
namespace f4m_141219800 {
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

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestLanding@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d816d8[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation* CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestLanding_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d816d8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141219800

// @f4 0x141219890
namespace f4m_141219890 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141210570(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141219890(void* apArg1, int apArg2)
{
    FUN_141210570(apArg1, apArg2);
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
}   // namespace f4m_141219890

// @f4 0x1412198f0
namespace f4m_1412198f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141210600(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1412198f0(void* apArg1, int apArg2)
{
    FUN_141210600(apArg1, apArg2);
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
}   // namespace f4m_1412198f0

// @f4 0x141219950
namespace f4m_141219950 {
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

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestOrbit@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d812d8[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation* CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestOrbit_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d812d8;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141219950

// @f4 0x1412199e0
namespace f4m_1412199e0 {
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

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestRotatePath@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d80258[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation* CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestRotatePath_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d80258;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1412199e0

// @f4 0x141219a70
namespace f4m_141219a70 {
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

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d7e9b8[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const DAT_142d7eab0[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestStandard_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d7e9b8;
    path->destinationVtable = DAT_142d7eab0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141219a70

// @f4 0x141219b10
namespace f4m_141219b10 {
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

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d7e158[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation* CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d7e158;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141219b10

// @f4 0x141219ba0
namespace f4m_141219ba0 {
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

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6B@
extern const void* const DAT_142d7e578[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@VCombatPathRequestStandard@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x98)
extern const void* const DAT_142d7e670[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestStandard_DestinationRef* path, uint32_t flags)
{
    path->vtable = DAT_142d7e578;
    path->destinationVtable = DAT_142d7e670;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141219ba0

// @f4 0x141219c40
namespace f4m_141219c40 {
struct StraightCombatPath;
struct PathRequest;
struct MemoryManager;

struct PathRequestDispatch
{
    void (*destroy)(PathRequest*, unsigned);
};

struct PathRequest
{
    PathRequestDispatch* dispatch;
    long referenceCount;

    void Release()
    {
        if (_InterlockedDecrement(&referenceCount) == 0)
            dispatch->destroy(this, 1);
    }
};

extern void* DAT_142d7fe58;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1411d9840(StraightCombatPath* path);
void FUN_140862e70(StraightCombatPath* path);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct StraightCombatPath
{
    void** dispatch;
    uint64_t pathData08;
    uint32_t actorHandle;
    uint32_t state;
    uint64_t pathData18;
    float lastUpdateTime;
    uint32_t pathData24;
    uint64_t pathData28;
    void* listeners;
    uint32_t flags;
    uint32_t pathData3c;
    uint64_t pathData40;
    uint64_t pathData48;
    uint64_t pathData50;
    uint64_t pathData58;
    uint64_t pathData60;
    uint64_t pathData68;
    uint64_t pathData70;
    uint64_t pathData78;
    uint64_t pathData80;
    uint64_t pathData88;
    uint64_t pathData90;
    PathRequest* request;

    StraightCombatPath* FUN_141219c40(unsigned deleteFlags);
};

StraightCombatPath* StraightCombatPath::FUN_141219c40(unsigned deleteFlags)
{
    dispatch = &DAT_142d7fe58;
    if (state - 1 <= 3)
        FUN_1411d9840(this);

    if (request)
        request->Release();
    FUN_140862e70(this);

    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141219c40

// @f4 0x141219cd0
namespace f4m_141219cd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412108a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141219cd0(void* apArg1, int apArg2)
{
    FUN_1412108a0(apArg1, apArg2);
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
}   // namespace f4m_141219cd0

// @f4 0x141219d30
namespace f4m_141219d30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141210970(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141219d30(void* apArg1, int apArg2)
{
    FUN_141210970(apArg1, apArg2);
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
}   // namespace f4m_141219d30

// @f4 0x141219d90
namespace f4m_141219d90 {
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

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x40];
    CombatPathRefObject* sharedData;
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6B@
extern const void* const DAT_142d82288[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFollow@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationFollowActor@@@@6BCombatPathDestinationFollowActor@@@ (offset 0x78)
extern const void* const DAT_142d82380[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);
void FUN_141211b30(void* request);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFollow_SearchPolicyStandard_DestinationFollowActor* path, uint32_t flags)
{
    path->vtable = DAT_142d82288;
    path->destinationVtable = DAT_142d82380;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_141211b30(path->request);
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
}   // namespace f4m_141219d90

// @f4 0x141219e40
namespace f4m_141219e40 {
struct MemoryManager;

struct PathDestination
{
    virtual void Destroy(uint32_t flags);
    volatile long references;
};

struct FlightRequest
{
    const void* dispatch;
    uint8_t requestState[0x38];
    PathDestination* destination;
};

struct FlightCombatPath
{
    const void* dispatch;
    uint64_t pathData;
    uint32_t actorHandle;
    uint32_t state;
    uint8_t coveredPathState[0x60];
    FlightRequest request;
};

extern const void* DAT_142d80da8[];
extern const void* DAT_142d80ea0[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1411d9840(FlightCombatPath* path);
void FUN_1408ab4f0(FlightCombatPath* path);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

FlightCombatPath* FUN_141219e40(FlightCombatPath* path, uint32_t deletionFlags)
{
    path->dispatch = DAT_142d80da8;
    path->request.dispatch = DAT_142d80ea0;
    if (path->state - 1u <= 3u)
        FUN_1411d9840(path);

    PathDestination* destination = path->request.destination;
    if (destination && !_InterlockedDecrement(&destination->references))
        destination->Destroy(1);

    FUN_1408ab4f0(path);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, path, false);
    }
    return path;
}
}   // namespace f4m_141219e40

// @f4 0x141219ee0
namespace f4m_141219ee0 {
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

// CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestFlight_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d80558[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestFlight_DestinationLocation* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestFlight_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestFlight_DestinationLocation* CombatPathT_CoveredPath_RequestFlight_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestFlight_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d80558;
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
}   // namespace f4m_141219ee0

// @f4 0x141219f70
namespace f4m_141219f70 {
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

// CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>.  src: RTTI
struct CombatPathT_CoveredPath_RequestFlight_DestinationRef {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x30];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6B@
extern const void* const DAT_142d80968[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestFlight@@VCombatPathDestinationRef@@@@6BCombatPathDestinationRef@@@ (offset 0x78)
extern const void* const DAT_142d80a60[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestFlight_DestinationRef* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestFlight_DestinationRef* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestFlight_DestinationRef* CombatPathT_CoveredPath_RequestFlight_DestinationRef_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestFlight_DestinationRef* path, uint32_t flags)
{
    path->vtable = DAT_142d80968;
    path->destinationVtable = DAT_142d80a60;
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
}   // namespace f4m_141219f70
