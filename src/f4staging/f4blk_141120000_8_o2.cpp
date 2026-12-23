// src/f4staging/f4blk_141120000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141128000
namespace f4m_141128000 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchTunnel;

void FUN_1408638f0(CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>* object);  // CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatNavmeshSearchTunnel@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    FUN_1408638f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141128000

// @f4 0x141128060
namespace f4m_141128060 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member80
{
	char data[0x8];
};

struct Object
{
	char pad00[0x80];
	Member80 k80;
};
void FUN_140863bd0(void* apThis);
void FUN_1411e36f0(Object* apThis);

Object* FUN_141128060(Object* apThis, unsigned int auiFlags)
{
	FUN_140863bd0(&apThis->k80);
	FUN_1411e36f0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141128060

// @f4 0x1411280d0
namespace f4m_1411280d0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member80
{
	char data[0x8];
};

struct Object
{
	char pad00[0x80];
	Member80 k80;
};
void FUN_140863bd0(void* apThis);
void FUN_1411e36f0(Object* apThis);

Object* FUN_1411280d0(Object* apThis, unsigned int auiFlags)
{
	FUN_140863bd0(&apThis->k80);
	FUN_1411e36f0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1411280d0

// @f4 0x141128140
namespace f4m_141128140 {
extern "C" void FUN_140863bd0(void* self);
extern "C" void FUN_1424891c0(void* self);
extern "C" void FUN_1411e36f0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141128140 {
    uint8_t unk00[0x80];
    uint8_t unk80[0x150];
};

extern "C" Cls_141128140* FUN_141128140(Cls_141128140* self, uint32_t flags)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x1D0;
    int edi = 1;
    do {
        rbx -= 0x88;
        FUN_140863bd0(rbx);
        --edi;
    } while (edi >= 0);
    FUN_1424891c0(reinterpret_cast<uint8_t*>(self) + 0x80);
    FUN_1411e36f0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141128140

// @f4 0x1411281f0
namespace f4m_1411281f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6d3f8[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const DAT_142d6d4f0[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);
void FUN_1411251e0(void* request);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d6d3f8;
    path->destinationVtable = DAT_142d6d4f0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1411251e0(path->request);
    FUN_140862cd0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1411281f0

// @f4 0x141128280
namespace f4m_141128280 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6ca78[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const DAT_142d6cb70[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);
void FUN_141125260(void* request);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d6ca78;
    path->destinationVtable = DAT_142d6cb70;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_141125260(path->request);
    FUN_140862cd0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141128280

// @f4 0x141128310
namespace f4m_141128310 {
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

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d6cf28[];
void FUN_1411d9840(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* path);
void FUN_140862cd0(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d6cf28;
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
}   // namespace f4m_141128310

// @f4 0x1411283a0
namespace f4m_1411283a0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6d2e8[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const DAT_142d6d3e0[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);
void FUN_1411251e0(void* request);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d6d2e8;
    path->destinationVtable = DAT_142d6d3e0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1411251e0(path->request);
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1411283a0

// @f4 0x141128430
namespace f4m_141128430 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6c968[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const DAT_142d6ca60[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);
void FUN_141125260(void* request);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d6c968;
    path->destinationVtable = DAT_142d6ca60;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_141125260(path->request);
    FUN_140862e70(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141128430

// @f4 0x1411284c0
namespace f4m_1411284c0 {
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

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d6ce28[];
void FUN_1411d9840(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* path);
void FUN_140862e70(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d6ce28;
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
}   // namespace f4m_1411284c0

// @f4 0x141128550
namespace f4m_141128550 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6d1d8[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x78)
extern const void* const DAT_142d6d2d0[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);
void FUN_1411251e0(void* request);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d6d1d8;
    path->destinationVtable = DAT_142d6d2d0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1411251e0(path->request);
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141128550

// @f4 0x1411285e0
namespace f4m_1411285e0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6c858[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x78)
extern const void* const DAT_142d6c950[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);
void FUN_141125260(void* request);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d6c858;
    path->destinationVtable = DAT_142d6c950;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_141125260(path->request);
    FUN_1408ab4f0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_1411285e0

// @f4 0x141128670
namespace f4m_141128670 {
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

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d6cd28[];
void FUN_1411d9840(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* path);
void FUN_1408ab4f0(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d6cd28;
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
}   // namespace f4m_141128670

// @f4 0x141128700
namespace f4m_141128700 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6d0c8[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const DAT_142d6d1c0[];
void FUN_1411d9840(CombatPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);
void FUN_1411251e0(void* request);
void FUN_1411d8ee0(CombatPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* CombatPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicyDistract_SearchPolicyDistract_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d6d0c8;
    path->destinationVtable = DAT_142d6d1c0;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_1411251e0(path->request);
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141128700

// @f4 0x141128790
namespace f4m_141128790 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const DAT_142d6c748[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const DAT_142d6c840[];
void FUN_1411d9840(CombatPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);
void FUN_141125260(void* request);
void FUN_1411d8ee0(CombatPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* CombatPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicyFlank_SearchPolicyFlank_DestinationActor* path, uint32_t flags)
{
    path->vtable = DAT_142d6c748;
    path->destinationVtable = DAT_142d6c840;
    if (path->state - 1 <= 3)
        FUN_1411d9840(path);
    FUN_141125260(path->request);
    FUN_1411d8ee0(path);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, path, 0);
    }
    return path;
}
}   // namespace f4m_141128790

// @f4 0x141128820
namespace f4m_141128820 {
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

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const DAT_142d6cc28[];
void FUN_1411d9840(CombatPathT_Path_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* path);
void FUN_1411d8ee0(CombatPathT_Path_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* CombatPathT_Path_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicyFlankDistant_SearchPolicyStandard_DestinationLocation* path, uint32_t flags)
{
    path->vtable = DAT_142d6cc28;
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
}   // namespace f4m_141128820

// @f4 0x1411288b0
namespace f4m_1411288b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class T0, class T1> class CombatPathingRequestGeneric;

void FUN_1411256d0(CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>* object);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>'s destructor

// src: RTTI (slot 0 of CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>'s vtable, .?AV?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyDistract@@VCombatPathingSearchPolicyDistract@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>* object, unsigned int flags)
{
    FUN_1411256d0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1411288b0

// @f4 0x141128910
namespace f4m_141128910 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class T0, class T1> class CombatPathingRequestGeneric;

void FUN_141125750(CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>* object);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>'s destructor

// src: RTTI (slot 0 of CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>'s vtable, .?AV?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>* object, unsigned int flags)
{
    FUN_141125750(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141128910

// @f4 0x141128970
namespace f4m_141128970 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathingRequestGeneric;

void FUN_1411ed740(CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>* object);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlankDistant@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathingRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    FUN_1411ed740(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141128970

// @f4 0x1411289d0
namespace f4m_1411289d0 {
struct ReferenceBundle;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141125950(ReferenceBundle* bundle);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

ReferenceBundle* FUN_1411289d0(ReferenceBundle* bundle, uint32_t flags)
{
    FUN_141125950(bundle);
    const uint32_t releaseStorage = 1;
    if (flags & releaseStorage)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, bundle, false);
    }
    return bundle;
}
}   // namespace f4m_1411289d0

// @f4 0x141128a30
namespace f4m_141128a30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1411259c0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141128a30(void* apArg1, int apArg2)
{
    FUN_1411259c0(apArg1, apArg2);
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
}   // namespace f4m_141128a30

// @f4 0x141128a90
namespace f4m_141128a90 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141128a90(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf1();
        }
    }
    if (apArg1->m0 != 0)
    {
        Object4* value3 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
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
}   // namespace f4m_141128a90

// @f4 0x141128b30
namespace f4m_141128b30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141125a90(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141128b30(void* apArg1, int apArg2)
{
    FUN_141125a90(apArg1, apArg2);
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
}   // namespace f4m_141128b30

// @f4 0x141128b90
namespace f4m_141128b90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141128b90(Object* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_141128b90

// @f4 0x141128c20
namespace f4m_141128c20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141128c20(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        long count0 = _InterlockedDecrement((long*)&apArg1->m10->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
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
}   // namespace f4m_141128c20

// @f4 0x141128cb0
namespace f4m_141128cb0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x8];
	NiRefObject* p8;
};


Object* FUN_141128cb0(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p8 = apThis->p8)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141128cb0

// @f4 0x141128d20
namespace f4m_141128d20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFlankingSearchData;

void FUN_14108a530(CombatFlankingSearchData* object);  // CombatFlankingSearchData's destructor

// src: RTTI (slot 0 of CombatFlankingSearchData's vtable, .?AVCombatFlankingSearchData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatFlankingSearchData* object, unsigned int flags)
{
    FUN_14108a530(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141128d20

// @f4 0x141128d80
namespace f4m_141128d80 {
// src: PC_PDB_2019 0x141128d80

typedef struct {
    char pad0[0x148];
    int state;
    int pad1;
    uint32_t flags;
    char pad2[12];
    void* parent;
} CombatBehaviorThread;

extern "C" __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextFlankingMovement;

template <class T>
class CombatBehaviorContext {
public:
    void Abort();
    void Fail();
};

template <>
void CombatBehaviorContext<CombatBehaviorContextFlankingMovement>::Abort() {
    CombatBehaviorThread* thread = DAT_146a8c8f0;
    if (thread->state == 2) {
        bool active = (thread->flags >> 3) & 1;
        if (active) {
            CombatBehaviorThread* parent = (CombatBehaviorThread*)thread->parent;
            if (!parent || parent->state != 2) {
                thread->flags &= ~8;
                thread->state = 0;
            }
        }
    }
    Fail();
}
}   // namespace f4m_141128d80

// @f4 0x141128df0
namespace f4m_141128df0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread141128df0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141128d80(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode141128df0 {
    void FUN_141128df0(BehaviorThread141128df0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode141128df0::FUN_141128df0(BehaviorThread141128df0* thread)
{
    FUN_141128d80(thread->stack + thread->frameOffset);
}
}   // namespace f4m_141128df0

// @f4 0x141128e00
namespace f4m_141128e00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorChase;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChase>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChase>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141128e00

// @f4 0x141128e30
namespace f4m_141128e30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorDistract;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDistract>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDistract>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141128e30

// @f4 0x141128e60
namespace f4m_141128e60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFlank;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlank>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlank>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141128e60

// @f4 0x141128e90
namespace f4m_141128e90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorFlankDistant;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlankDistant>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlankDistant>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141128e90

// @f4 0x141128ec0
namespace f4m_141128ec0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorStalk;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorStalk>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorStalk>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141128ec0

// @f4 0x141128ef0
namespace f4m_141128ef0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorWatchTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWatchTarget>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWatchTarget>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_141128ef0

// @f4 0x141128f20
namespace f4m_141128f20 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* FUN_141128f20(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_141128f20

// @f4 0x141128f30
namespace f4m_141128f30 {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* FUN_141128f30(Obj* self) { if (self) _InterlockedIncrement(&self->m_refs); return self; }
}   // namespace f4m_141128f30

// @f4 0x141128f40
namespace f4m_141128f40 {
// Takes a reference on a reference-counted object (count at +8, after the vtable) and returns it; null is passed through.
// src: reasoned name unknown; kept as the placeholder.

struct RefCounted141128f40 {
    void* vtable;
    volatile long refCount;
};

RefCounted141128f40* FUN_141128f40(RefCounted141128f40* object)
{
    if (object)
        _InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace f4m_141128f40

// @f4 0x141128f50
namespace f4m_141128f50 {
extern "C" long _InterlockedIncrement(long* addend);

struct Counted
{
    uint8_t unknown000[8];
    long unknown008;
};

Counted* FUN_141128f50(void* context, Counted* object)
{
    if (object != NULL)
        _InterlockedIncrement(&object->unknown008);
    return object;
}
}   // namespace f4m_141128f50
