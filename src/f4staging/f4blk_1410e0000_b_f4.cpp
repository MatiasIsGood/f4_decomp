// src/f4staging/f4blk_1410e0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1410eb600
namespace f4m_1410eb600 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject;

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared_1410eb600 {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&unk08)) == 0)
            Unk00(1);
    }

    uint32_t unk08;                 // 0x08  reference count
};

// Owning reference to a Shared_1410eb600.
struct SharedRef_1410eb600 {
    SharedRef_1410eb600(Shared_1410eb600* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef_1410eb600()
    {
        if (object)
            object->DecRef();
    }

    Shared_1410eb600* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request_1410eb600 {
    uint32_t unk00;                 // 0x00  reference count
};

Request_1410eb600* FUN_14249c410(void* memory);         // constructs the request in memory
void FUN_14249c4f0(Request_1410eb600* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_1410eb600 {
    RequestRef_1410eb600(Request_1410eb600* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef_1410eb600()
    {
        Request_1410eb600* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            FUN_14249c4f0(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request_1410eb600* request;
};

// The object whose first field the request is made for.
struct Source_1410eb600 {
    Shared_1410eb600* target;       // 0x00
};

struct Queue_1410eb600;
struct Handler_1410eb600;

extern Queue_1410eb600* DAT_1458ceb18;
extern Handler_1410eb600* DAT_145a5c770;

bool FUN_14248c870(Queue_1410eb600* queue, const SharedRef_1410eb600& target, const RequestRef_1410eb600& request);
bool FUN_1411debe0(Handler_1410eb600* handler, void* argument, const SharedRef_1410eb600& target,
                   const RequestRef_1410eb600& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool FUN_1410eb600(Source_1410eb600* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    RequestRef_1410eb600 request(memory ? FUN_14249c410(memory) : 0);
    bool queued = FUN_14248c870(DAT_1458ceb18, source->target, request);
    return queued ? FUN_1411debe0(DAT_145a5c770, argument, source->target, request) : false;
}
}   // namespace f4m_1410eb600

// @f4 0x1410eb770
namespace f4m_1410eb770 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, size_t flags);

struct SharedObject {
    int refCount;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) == 0) {
            Destroy();
        }
    }
    void Destroy();
};

void FUN_14249c4f0(SharedObject* object);

inline void SharedObject::Destroy()
{
    FUN_14249c4f0(this);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, this, 0);
}

struct SharedPointer {
    SharedObject* object;
    void Release() {
        if (object) {
            object->Release();
        }
    }
};

struct CountedBase {
    virtual void* DeleteThis(uint32_t flags);
    virtual int GetType();
    int field_08;
    void Release() {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&field_08)) == 0) {
            DeleteThis(1);
        }
    }
};

struct CountedPointer {
    CountedBase* object;
    CountedPointer(const CountedPointer& other) {
        object = other.object;
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->field_08));
        }
    }
    ~CountedPointer() {
        if (object) {
            object->Release();
        }
    }
};

struct Owner {
    int field_00;
    int field_04;
    char member[8];
};

int FUN_1410ed720();
bool FUN_1411ef000(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool FUN_1410eb770(Owner* owner, const CountedPointer& holder, SharedPointer& shared)
{
    bool result;
    if (holder.object && holder.object->GetType() == FUN_1410ed720()) {
        CountedPointer local(holder);
        result = FUN_1411ef000(owner->member, CountedPointer(local), shared);
    } else {
        result = false;
    }
    shared.Release();
    return result;
}
}   // namespace f4m_1410eb770

// @f4 0x1410eba60
namespace f4m_1410eba60 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class __declspec(novtable) CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    unsigned refCount;
};
struct AITimer {
    float fStartTime;
    float fTargetTime;
};
class __declspec(novtable) CombatPath : public CombatObjectBase {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    void* spPathController;
    int Flags;
};
class __declspec(novtable) CombatCoveredPath : public CombatPath {
    int eInternalState;
    CombatPath* spCoveredPath;
    void* spCoverLocation;
    void* spCoverSearchResult;
    void* spAimController;
    void* spSuppressiveFireBehavior;
    AITimer CoverTimer;
};
extern void FUN_1408602c0(void*);
template<class Path> class __declspec(novtable) CombatSharedPathT : public Path {
    void* spPath;
    Path* spMeetPartnerPath;
    Path* spPartnerPath;
    Path* spPartnerFollowPath;
    void* spMovementRequest;
    struct { BSTArrayHeapAllocator storage; BSTArrayBase count; } PartnerArray;
    int eInternalState, InternalFlags;
    AITimer UpdateTimer;
    float fPathLength, fFollowPathLength;
public:
    CombatSharedPathT() { FUN_1408602c0(this); }
    virtual ~CombatSharedPathT();
};
class CombatPathingRequest;
class CombatPathingGoalPolicyAvoidThreat {
    CombatPathingRequest* pRequest;
    float fCurrentThreatScore, fActorHealth;
public:
    CombatPathingGoalPolicyAvoidThreat() : pRequest(nullptr) {}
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
typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> SharedPath;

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
// src: PC_PDB_2019 0x1410eba60
CombatObjectBase* BSTDerivedCreator<SharedPath, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(SharedPath), 0, false);
    return new (storage) SharedPath;
}
}   // namespace f4m_1410eba60

// @f4 0x1410ebaf0
namespace f4m_1410ebaf0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class __declspec(novtable) CombatObjectBase {
public:
    virtual ~CombatObjectBase();
    unsigned refCount;
};
struct AITimer {
    float fStartTime;
    float fTargetTime;
};
class __declspec(novtable) CombatPath : public CombatObjectBase {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    void* spPathController;
    int Flags;
};
extern void FUN_1408603e0(void*);
template<class Path> class __declspec(novtable) CombatSharedPathT : public Path {
    void* spPath;
    Path* spMeetPartnerPath;
    Path* spPartnerPath;
    Path* spPartnerFollowPath;
    void* spMovementRequest;
    struct { BSTArrayHeapAllocator storage; BSTArrayBase count; } PartnerArray;
    int eInternalState, InternalFlags;
    AITimer UpdateTimer;
    float fPathLength, fFollowPathLength;
public:
    CombatSharedPathT() { FUN_1408603e0(this); }
    virtual ~CombatSharedPathT();
};
class CombatPathingRequest;
class CombatPathingGoalPolicyAvoidThreat {
    CombatPathingRequest* pRequest;
    float fCurrentThreatScore, fActorHealth;
public:
    CombatPathingGoalPolicyAvoidThreat() : pRequest(nullptr) {}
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
typedef CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> SharedPath;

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
// src: PC_PDB_2019 0x1410ebaf0
CombatObjectBase* BSTDerivedCreator<SharedPath, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(SharedPath), 0, false);
    return new (storage) SharedPath;
}
}   // namespace f4m_1410ebaf0
