// src/f4staging/f4blk_141120000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14112c010
namespace f4m_14112c010 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141122ea0(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x168, 0, false);
    if (memory) {
        return FUN_141122ea0(memory);
    }
    return 0;
}
}   // namespace f4m_14112c010

// @f4 0x14112c060
namespace f4m_14112c060 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141123070(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x170, 0, false);
    if (memory) {
        return FUN_141123070(memory);
    }
    return 0;
}
}   // namespace f4m_14112c060

// @f4 0x14112c0b0
namespace f4m_14112c0b0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141123270(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x100, 0, false);
    if (memory) {
        return FUN_141123270(memory);
    }
    return 0;
}
}   // namespace f4m_14112c0b0

// @f4 0x14112c100
namespace f4m_14112c100 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411233e0(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x148, 0, false);
    if (memory) {
        return FUN_1411233e0(memory);
    }
    return 0;
}
}   // namespace f4m_14112c100

// @f4 0x14112c150
namespace f4m_14112c150 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411235b0(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x150, 0, false);
    if (memory) {
        return FUN_1411235b0(memory);
    }
    return 0;
}
}   // namespace f4m_14112c150

// @f4 0x14112c1a0
namespace f4m_14112c1a0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411237a0(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xe0, 0, false);
    if (memory) {
        return FUN_1411237a0(memory);
    }
    return 0;
}
}   // namespace f4m_14112c1a0

// @f4 0x14112c1f0
namespace f4m_14112c1f0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411238f0(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x110, 0, false);
    if (memory) {
        return FUN_1411238f0(memory);
    }
    return 0;
}
}   // namespace f4m_14112c1f0

// @f4 0x14112c240
namespace f4m_14112c240 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141123ab0(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x118, 0, false);
    if (memory) {
        return FUN_141123ab0(memory);
    }
    return 0;
}
}   // namespace f4m_14112c240

// @f4 0x14112c290
namespace f4m_14112c290 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathingGoalPolicyFlankDistant;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141123ca0(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xa8, 0, false);
    if (memory) {
        return FUN_141123ca0(memory);
    }
    return 0;
}
}   // namespace f4m_14112c290

// @f4 0x14112c2e0
namespace f4m_14112c2e0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyDistract;

class CombatPathingSearchPolicyDistract;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* FUN_141123e10(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1f0, 0, false);
    if (memory) {
        return FUN_141123e10(memory);
    }
    return 0;
}
}   // namespace f4m_14112c2e0

// @f4 0x14112c330
namespace f4m_14112c330 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFlank;

class CombatPathingSearchPolicyFlank;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* FUN_141123f60(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSPathingRequest>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1f8, 0, false);
    if (memory) {
        return FUN_141123f60(memory);
    }
    return 0;
}
}   // namespace f4m_14112c330

// @f4 0x14112c380
namespace f4m_14112c380 {
extern uint8_t DAT_142d6cb88[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_1411ed6e0(uint64_t);

uint64_t * FUN_14112c380(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)FUN_141b0efd0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0x1a8),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    FUN_1411ed6e0((uint64_t)(destination1));
    *destination1 = (uint64_t)DAT_142d6cb88;
    destination1[0x2d] = 0;
    destination1[0x32] = 0;
    destination1[0x33] = 0;
    *(uint8_t *)((int64_t)destination1 + 0x1a4) = 0;
    *(uint32_t *)(destination1 + 0x34) = 0x10000;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_14112c380

// @f4 0x14112c410
namespace f4m_14112c410 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

extern volatile long DAT_145c08e70;

class NiRefObject {
public:
    __forceinline NiRefObject() : refCount(0) {
        _InterlockedIncrement(&DAT_145c08e70);
    }
    virtual ~NiRefObject();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    uint32_t refCount;
};

class CombatFlankingSearchData : public NiRefObject {
public:
    virtual ~CombatFlankingSearchData();

    uint8_t unk10[0x50];
};

// Allocates a new flanking search record.
CombatFlankingSearchData* FUN_14112c410() {
    return new CombatFlankingSearchData();
}
}   // namespace f4m_14112c410

// @f4 0x14112c480
namespace f4m_14112c480 {
class CombatPathingGoalPolicyCharge
{
};

class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* FUN_14112c480(void* arg1);
};

void* FUN_14111e2d0(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::FUN_14112c480(void* arg1)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return FUN_14111e2d0(this, arg1);
    return FUN_14111e2d0(this, arg1);
}
}   // namespace f4m_14112c480

// @f4 0x14112c490
namespace f4m_14112c490 {
struct Object {
    uint8_t pad0[0x144];
    uint32_t field;
};

extern "C" uint8_t FUN_14111e3d0(Object* obj);

extern "C" uint8_t FUN_14112c490(Object* obj)
{
    uint8_t flag = (uint8_t)((obj->field >> 1) & 1);
    if (flag == 2)
    {
        return FUN_14111e3d0(obj);
    }
    return FUN_14111e3d0(obj);
}
}   // namespace f4m_14112c490

// @f4 0x14112c4a0
namespace f4m_14112c4a0 {
class CombatPathingGoalPolicyCharge
{
};

class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* FUN_14112c4a0(void* arg1);
};

void* FUN_14111e4d0(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::FUN_14112c4a0(void* arg1)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return FUN_14111e4d0(this, arg1);
    return FUN_14111e4d0(this, arg1);
}
}   // namespace f4m_14112c4a0

// @f4 0x14112c4b0
namespace f4m_14112c4b0 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>
extern char DAT_142d6de08;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_14112c4b0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_14112c4b0
{
    void* vtbl;
    Owner_FUN_14112c4b0* owner;
};

struct Search_FUN_14112c4b0
{
    void* vtbl;
};

void FUN_141121e30(void* memory, PathBuilder_FUN_14112c4b0* builder, Owner_FUN_14112c4b0** owner);
Search_FUN_14112c4b0* FUN_141121f00(void* memory, PathBuilder_FUN_14112c4b0* builder, Owner_FUN_14112c4b0** owner);

Search_FUN_14112c4b0* FUN_14112c4b0(PathBuilder_FUN_14112c4b0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x258, 0, false);
            if (memory)
                return FUN_141121f00(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_14112c4b0* search = (Search_FUN_14112c4b0*)FUN_141b0efd0(&DAT_1438cc980, 0x260, 0, false);
            if (search)
            {
                FUN_141121e30(search, self, &self->owner);
                search->vtbl = &DAT_142d6de08;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_14112c4b0

// @f4 0x14112c5c0
namespace f4m_14112c5c0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern void* DAT_142d6dce8;

struct SearchSettings
{
    uint8_t pad[0x144];
    int32_t flags;
};

struct PathBuilder
{
    void* vtable;
    SearchSettings* settings;
};

struct SearchTunnel
{
    void* vtable;
};

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void FUN_1411221a0(void* memory, PathBuilder* builder, void* tail);
SearchTunnel* FUN_141122290(void* memory, PathBuilder* builder, void* tail);

SearchTunnel* FUN_14112c5c0(PathBuilder* builder)
{
    switch ((builder->settings->flags >> 30) & 3)
    {
    case 0:
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x210, 0, false);
        if (memory)
        {
            return FUN_141122290(memory, builder, &builder->settings);
        }
        return 0;
    }
    case 1:
    case 2:
    case 3:
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        SearchTunnel* tunnel = static_cast<SearchTunnel*>(FUN_141b0efd0(&DAT_1438cc980, 0x218, 0, false));
        if (tunnel)
        {
            FUN_1411221a0(tunnel, builder, &builder->settings);
            tunnel->vtable = &DAT_142d6dce8;
            return tunnel;
        }
        return 0;
    }
    default:
        return 0;
    }
}
}   // namespace f4m_14112c5c0

// @f4 0x14112c6d0
namespace f4m_14112c6d0 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>
extern char DAT_142d6dbc8;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_14112c6d0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_14112c6d0
{
    void* vtbl;
    Owner_FUN_14112c6d0* owner;
};

struct Search_FUN_14112c6d0
{
    void* vtbl;
};

void FUN_141122000(void* memory, PathBuilder_FUN_14112c6d0* builder, Owner_FUN_14112c6d0** owner);
Search_FUN_14112c6d0* FUN_1411220e0(void* memory, PathBuilder_FUN_14112c6d0* builder, Owner_FUN_14112c6d0** owner);

Search_FUN_14112c6d0* FUN_14112c6d0(PathBuilder_FUN_14112c6d0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x260, 0, false);
            if (memory)
                return FUN_1411220e0(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_14112c6d0* search = (Search_FUN_14112c6d0*)FUN_141b0efd0(&DAT_1438cc980, 0x268, 0, false);
            if (search)
            {
                FUN_141122000(search, self, &self->owner);
                search->vtbl = &DAT_142d6dbc8;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_14112c6d0
