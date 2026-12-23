// src/f4staging/f4blk_141210000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <float.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14121f000
namespace f4m_14121f000 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120c8f0(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x110, 0, false);
    if (memory) {
        return FUN_14120c8f0(memory);
    }
    return 0;
}
}   // namespace f4m_14121f000

// @f4 0x14121f050
namespace f4m_14121f050 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long DAT_145c08e70;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatPathController;

class AITimer {
    float fStartTime, fTargetTime;
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

class Actor;
template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
template<class T, class Handle> class BSPointerHandle {
    Handle handle;
};
template<class T> class CombatFlagsT {
    T flags;
public:
    CombatFlagsT() : flags(0) {}
};
class CombatPath : public CombatObject {
public:
    virtual ~CombatPath();
    enum STATE : int;
    enum SPEED : int;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState, eLastState;
    SPEED eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatPathingRequest;
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 DAT_145c08da0;
class CombatPathingGoalPolicy {
    CombatPathingRequest* pRequest;
public:
    CombatPathingGoalPolicy() : pRequest(0) {}
};
class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
    NiPoint3 Location;
    float fMinDistance;
public:
    CombatPathingGoalPolicyRetreat() : Location(DAT_145c08da0), fMinDistance(0) {}
};
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    void* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

template<class Goal, class Search>
class CombatPathRequestGeneric {
    CombatPathingRequest* pRequest;
    Goal GoalData;
    Search SearchData;
public:
    CombatPathRequestGeneric() : pRequest(nullptr) {}
};
class CombatPathDestinationNone {};

template<class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
typedef CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> RetreatPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x14121f050
CombatObjectBase* BSTDerivedCreator<RetreatPath, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(RetreatPath), 0, false);
    return new (storage) RetreatPath;
}
}   // namespace f4m_14121f050

// @f4 0x14121f140
namespace f4m_14121f140 {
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

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120cb10(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x88, 0, false);
    if (memory) {
        return FUN_14120cb10(memory);
    }
    return 0;
}
}   // namespace f4m_14121f140

// @f4 0x14121f190
namespace f4m_14121f190 {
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

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120cc40(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x68, 0, false);
    if (memory) {
        return FUN_14120cc40(memory);
    }
    return 0;
}
}   // namespace f4m_14121f190

// @f4 0x14121f1e0
namespace f4m_14121f1e0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120cd80(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x80, 0, false);
    if (memory) {
        return FUN_14120cd80(memory);
    }
    return 0;
}
}   // namespace f4m_14121f1e0

// @f4 0x14121f230
namespace f4m_14121f230 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestFlyingAttack;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120cea0(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, false);
    if (memory) {
        return FUN_14120cea0(memory);
    }
    return 0;
}
}   // namespace f4m_14121f230

// @f4 0x14121f280
namespace f4m_14121f280 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestHover;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120cf60(void* memory);  // CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false);
    if (memory) {
        return FUN_14120cf60(memory);
    }
    return 0;
}
}   // namespace f4m_14121f280

// @f4 0x14121f2d0
namespace f4m_14121f2d0 {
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

class CombatPathRequestLanding;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120d060(void* memory);  // CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x78, 0, false);
    if (memory) {
        return FUN_14120d060(memory);
    }
    return 0;
}
}   // namespace f4m_14121f2d0

// @f4 0x14121f320
namespace f4m_14121f320 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestMultiGoal;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120d160(void* memory);  // CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false);
    if (memory) {
        return FUN_14120d160(memory);
    }
    return 0;
}
}   // namespace f4m_14121f320

// @f4 0x14121f370
namespace f4m_14121f370 {
struct MemoryManager;

// A 0x98-byte object built in place by FUN_14120d250.
struct ManagedObject
{
    uint8_t contents[0x98];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

ManagedObject* FUN_14120d250(void* memory);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateObject(size_t size)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Allocates and constructs a managed object; returns null when the allocation fails.
ManagedObject* FUN_14121f370()
{
    void* memory = AllocateObject(sizeof(ManagedObject));
    return memory ? FUN_14120d250(memory) : 0;
}
}   // namespace f4m_14121f370

// @f4 0x14121f3c0
namespace f4m_14121f3c0 {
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

class CombatPathRequestOrbit;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120d360(void* memory);  // CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x70, 0, false);
    if (memory) {
        return FUN_14120d360(memory);
    }
    return 0;
}
}   // namespace f4m_14121f3c0

// @f4 0x14121f410
namespace f4m_14121f410 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

extern long DAT_145c08e70;

// The engine heap, set up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: modding community (NiPoint3)
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

// Four bounds that start at the lowest float.
struct CombatPathBounds_14121f410 {
    CombatPathBounds_14121f410()
        : minX(-3.402823466e+38f), minY(-3.402823466e+38f), maxX(-3.402823466e+38f), maxY(-3.402823466e+38f)
    {
    }

    float minX;
    float minY;
    float maxX;
    float maxY;
};

extern NiPoint3 DAT_145c08da0;
extern float DAT_142d79a04;

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
    static void operator delete(void* block);

    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

// A counted reference to an engine object.  src: modding community (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : object(object)
    {
        if (object) {
            _InterlockedIncrement((long*)&object->refCount);
        }
    }

    T* object;
};

// A time that starts unset.
struct CombatPathTimer_14121f410 {
    CombatPathTimer_14121f410() : seconds(DAT_142d79a04) {}

    float seconds;
};

// The first block of a combat path; only its first word is set up front.
struct CombatPathHeader_14121f410 {
    CombatPathHeader_14121f410() : count(0) {}

    uint32_t count;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
};

// src: RTTI (CombatPath)
class CombatPath : public NiRefObject {
public:
    CombatPath()
        : unk30(0), unk38(0), unk40(0), unk48(DAT_145c08da0)
    {
    }
    virtual ~CombatPath();

    CombatPathHeader_14121f410 unk10;
    CombatPathBounds_14121f410 unk20;
    uint64_t unk30;
    uint32_t unk38;
    uint64_t unk40;
    NiPoint3 unk48;
    NiPointer<NiRefObject> unk58;
    CombatPathTimer_14121f410 unk60;
};

class CombatPathRequestRotatePath;
class CombatPathDestinationLocation;

// src: RTTI (CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>)
template <class Base, class Request, class Destination>
class CombatPathT : public Base {
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

typedef CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation> RotateCombatPath;

RotateCombatPath* FUN_14121f410()
{
    return new RotateCombatPath();
}
}   // namespace f4m_14121f410

// @f4 0x14121f4f0
namespace f4m_14121f4f0 {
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

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120d5a0(void* memory);  // CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x88, 0, false);
    if (memory) {
        return FUN_14120d5a0(memory);
    }
    return 0;
}
}   // namespace f4m_14121f4f0

// @f4 0x14121f540
namespace f4m_14121f540 {
// BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard,
// CombatPathDestinationLocation>, CombatObjectBase>::Create
// Virtual slot 1 of the creator the pack names from the executable's type
// information.  src: RTTI
//
// The created object is taken out of the memory manager's own block and built in
// place: the reference-counted root, then the path, then the specialised derived
// class.  A failed allocation yields nothing.

// Named by the creator's type: CombatObjectBase is the base it deals in, and the two
// arguments specialise the path.  Only the names are evidence here.
class CombatObjectBase;
class CombatPathRequestStandard;
class CombatPathDestinationLocation;

extern long DAT_145c08e70;  // live reference-counted objects

// Reference-counted root; every construction counts itself.
class NiRefObject
{
public:
    __forceinline NiRefObject()
    {
        referenceCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }

    virtual ~NiRefObject();

    uint32_t referenceCount;  // 0x08
};

// What the path's floats start at: data globals, so each one is read from memory
// rather than written as a literal of its own.
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_142d79a04;

// The path's first words, built as an object of its own so its initialisation
// happens once the path answers as itself.  Only its first word is written while
// the object is built; the rest of the space is left as it was found.
class CombatPathHead
{
public:
    __forceinline CombatPathHead()
    {
        field10 = 0;
    }

    uint32_t field10;     // 0x00
    uint32_t gap04[3];    // 0x04  left alone while the object is built
};

// The path's four pattern words.  Nothing here says what the pattern means, only
// that these four are written first and all to the same value.
class CombatPathPattern
{
public:
    __forceinline CombatPathPattern()
    {
        field20[0] = 0xff7fffff;
        field20[1] = 0xff7fffff;
        field20[2] = 0xff7fffff;
        field20[3] = 0xff7fffff;
    }

    uint32_t field20[4];  // 0x00
};

// The path's cleared words, written after the pattern ones.
class CombatPathCleared
{
public:
    __forceinline CombatPathCleared()
    {
        field30 = 0;
        field38 = 0;
        field40 = 0;
    }

    uint64_t field30;     // 0x00
    uint32_t field38;     // 0x08
    uint64_t field40;     // 0x10  padded out to the floats
};

// The path's float fields and the space between them, read from the defaults the
// path starts with.  The last of them comes from elsewhere, so it is not part of
// the same set of reads.
class CombatPathFloats
{
public:
    __forceinline CombatPathFloats()
    {
        value48 = DAT_145c08da0;
        value4c = DAT_145c08da4;
        value50 = DAT_145c08da8;
        field58 = 0;
        value60 = DAT_142d79a04;
    }

    float value48;        // 0x00
    float value4c;        // 0x04
    float value50;        // 0x08
    uint32_t gap0c;       // 0x0c
    uint64_t field58;     // 0x10
    float value60;        // 0x18
};

// The path being built: the reference-counted root, then the path's own fields in
// the groups the game initialises them in.
class CombatPath : public NiRefObject
{
public:
    __forceinline CombatPath()
        : NiRefObject()
    {
    }

    virtual ~CombatPath();

    CombatPathHead head;        // 0x10
    CombatPathPattern pattern;  // 0x20
    CombatPathCleared cleared;  // 0x30
    CombatPathFloats floats;    // 0x48
};

// The object this creator makes: a path specialised by a request and a destination.
template <class Path, class Request, class Destination>
class CombatPathT : public Path
{
public:
    __forceinline CombatPathT()
        : Path()
    {
    }

    virtual ~CombatPathT();
};

typedef CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>
    SpecialisedPath;

extern MemoryManager DAT_1438cc980;  // the memory manager
extern uint32_t DAT_1438cce00;       // its readiness state

// Brings the memory manager up, once, and marks that state ready.
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual ~BSTDerivedCreator();

    // The object is handed out as itself: nothing here converts it to the base the
    // creator names, so the pointer the block came back as is the pointer returned.
    virtual Derived* Create();
};

template <>
SpecialisedPath* BSTDerivedCreator<SpecialisedPath, CombatObjectBase>::Create()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* memory = DAT_1438cc980.Allocate(sizeof(SpecialisedPath), 0, false);

    SpecialisedPath* created;
    if (memory != 0) {
        created = new (memory) SpecialisedPath;
    } else {
        created = 0;
    }

    return created;
}
}   // namespace f4m_14121f540

// @f4 0x14121f620
namespace f4m_14121f620 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120d7e0(void* memory);  // CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x80, 0, false);
    if (memory) {
        return FUN_14120d7e0(memory);
    }
    return 0;
}
}   // namespace f4m_14121f620

// @f4 0x14121f670
namespace f4m_14121f670 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long DAT_145c08e70;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatPathController;

class AITimer {
    float fStartTime, fTargetTime;
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

class Actor;
template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
template<class T, class Handle> class BSPointerHandle {
    Handle handle;
};
template<class T> class CombatFlagsT {
    T flags;
public:
    CombatFlagsT() : flags(0) {}
};
class CombatPath : public CombatObject {
public:
    virtual ~CombatPath();
    enum STATE : int;
    enum SPEED : int;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState, eLastState;
    SPEED eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatPathingRequestStandard;
template<class Request> class CombatPathRequest {
    NiPointer<Request> spRequest;
};
class CombatPathRequestStraightPath : public CombatPathRequest<CombatPathingRequestStandard> {};

extern float DAT_142d79a04;
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 DAT_145c08da0;
class TESForm;
class BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
public:
    BGSWorldLocation() : Point(DAT_145c08da0), pSpace(0) {}
};
class CombatPathDestinationLocation {
    BGSWorldLocation Location;
    float fRadius;
public:
    CombatPathDestinationLocation() : fRadius(DAT_142d79a04) {}
};
template<class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
typedef CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation> StraightPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x14121f670
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<StraightPath, CombatObjectBase>::Create() const;
}   // namespace f4m_14121f670

// @f4 0x14121f750
namespace f4m_14121f750 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120d9f0(void* memory);  // CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x78, 0, false);
    if (memory) {
        return FUN_14120d9f0(memory);
    }
    return 0;
}
}   // namespace f4m_14121f750

// @f4 0x14121f7a0
namespace f4m_14121f7a0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRefs;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14120db00(void* memory);  // CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    if (memory) {
        return FUN_14120db00(memory);
    }
    return 0;
}
}   // namespace f4m_14121f7a0

// @f4 0x14121f7f0
namespace f4m_14121f7f0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFollow;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* FUN_14120dc00(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1e8, 0, false);
    if (memory) {
        return FUN_14120dc00(memory);
    }
    return 0;
}
}   // namespace f4m_14121f7f0

// @f4 0x14121f840
namespace f4m_14121f840 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyRetreat;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* FUN_1410ff3b0(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x198, 0, false);
    if (memory) {
        return FUN_1410ff3b0(memory);
    }
    return 0;
}
}   // namespace f4m_14121f840

// @f4 0x14121f890
namespace f4m_14121f890 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile DAT_145c08e70;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct FloatRange {
    FloatRange() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathController : public CombatObjectBase {
public:
    CombatPathController() : path(0) {}
    virtual ~CombatPathController();

    void* path;
};

// Moves a combat actor toward its target.  src: RTTI (vtable name); layout src: reasoned
class CombatApproachTargetPathController : public CombatPathController {
public:
    CombatApproachTargetPathController()
    {
    }
    ~CombatApproachTargetPathController();

    Counter state;
    uint8_t unknown1c[0x10];
    FloatRange distance;
    Counter count;
};

// Allocates and constructs a new CombatApproachTargetPathController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x38, 0, false);  // sizeof(CombatApproachTargetPathController)
    return memory ? new (memory) CombatApproachTargetPathController : 0;
}
}   // namespace f4m_14121f890

// @f4 0x14121f920
namespace f4m_14121f920 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;


extern long DAT_145c08e70;
void FUN_141b0f450(void* manager, int* state);

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;   // 0x08
};

// src: RTTI
class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() : v10(0) {}
    void* v10;
    virtual ~CombatObjectBase() throw();
};

struct Follow_14121f920
{
    Follow_14121f920() throw() : v18(0), minA(-3.402823466e+38f), minB(-3.402823466e+38f), v28(0), v30(0) {}
    uint32_t v18;
    uint32_t pad1c;
    float minA;
    float minB;
    void* v28;
    uint32_t v30;
};

// src: RTTI (vtable ??_7CombatFollowTargetPathController@@6B@)
class CombatFollowTargetPathController : public CombatObjectBase
{
public:
    CombatFollowTargetPathController() {}
    virtual ~CombatFollowTargetPathController() throw();

    Follow_14121f920 f;
};

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual Base* FUN_14121f920();
};

template <>
CombatObjectBase* BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase>::FUN_14121f920()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x38, 0, false);
    return memory ? new (memory) CombatFollowTargetPathController() : 0;
}
}   // namespace f4m_14121f920

// @f4 0x14121f9b0
namespace f4m_14121f9b0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile DAT_145c08e70;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// Smooths the path of a combat actor.  src: RTTI (vtable name); layout src: reasoned
class CombatPathingTweener : public CombatObjectBase {
public:
    CombatPathingTweener()
    {
    }
    ~CombatPathingTweener();

    Counter state;
    uint8_t unknown14[0x1c];
};

// Allocates and constructs a new CombatPathingTweener.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatPathingTweener, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x30, 0, false);  // sizeof(CombatPathingTweener)
    return memory ? new (memory) CombatPathingTweener : 0;
}
}   // namespace f4m_14121f9b0

// @f4 0x14121fa20
namespace f4m_14121fa20 {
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
    void* FUN_14121fa20(void* arg1);
};

void* FUN_1411fdc20(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::FUN_14121fa20(void* arg1)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return FUN_1411fdc20(this, arg1);
    return FUN_1411fdc20(this, arg1);
}
}   // namespace f4m_14121fa20

// @f4 0x14121fa30
namespace f4m_14121fa30 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>
extern char DAT_142d826b8;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_14121fa30
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_14121fa30
{
    void* vtbl;
    Owner_FUN_14121fa30* owner;
};

struct Search_FUN_14121fa30
{
    void* vtbl;
};

void FUN_141208ff0(void* memory, PathBuilder_FUN_14121fa30* builder, Owner_FUN_14121fa30** owner);
Search_FUN_14121fa30* FUN_1412090d0(void* memory, PathBuilder_FUN_14121fa30* builder, Owner_FUN_14121fa30** owner);

Search_FUN_14121fa30* FUN_14121fa30(PathBuilder_FUN_14121fa30* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x250, 0, false);
            if (memory)
                return FUN_1412090d0(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_14121fa30* search = (Search_FUN_14121fa30*)FUN_141b0efd0(&DAT_1438cc980, 0x258, 0, false);
            if (search)
            {
                FUN_141208ff0(search, self, &self->owner);
                search->vtbl = &DAT_142d826b8;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_14121fa30
