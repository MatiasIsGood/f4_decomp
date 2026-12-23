// src/f4staging/f4blk_141090000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x14109d0f0
namespace f4m_14109d0f0 {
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

int FUN_14109ea90();
bool FUN_1411ef000(void* member, const CountedPointer& pointer, SharedPointer& shared);

bool FUN_14109d0f0(Owner* owner, const CountedPointer& holder, SharedPointer& shared)
{
    bool result;
    if (holder.object && holder.object->GetType() == FUN_14109ea90()) {
        CountedPointer local(holder);
        result = FUN_1411ef000(owner->member, CountedPointer(local), shared);
    } else {
        result = false;
    }
    shared.Release();
    return result;
}
}   // namespace f4m_14109d0f0

// @f4 0x14109d470
namespace f4m_14109d470 {
// Creates a find-target-location pathing request, hands it to the current request, then makes it the current one.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // Returns the heap, setting it up on first use.  src: reasoned name
    static MemoryManager& Get();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Get()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: RTTI (class key)
class CombatPathingRequest {
public:
    // src: PC_PDB_2019 0x1411ed6e0
    CombatPathingRequest();
    static void* operator new(size_t size) { return MemoryManager::Get().Allocate(size, 0, false); }
    static void operator delete(void* block);
    virtual ~CombatPathingRequest();
    virtual void Unk08();
    virtual void Unk10(CombatPathingRequest* request);

    long refCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
};

// Part of the find-target-location request.
struct Unknown14109d470Data {
    Unknown14109d470Data() : unk00(0), unk08(0), unk10(0), unk18(0x10000), unk1C(false) {}

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    bool unk1C;
};

class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingSearchPolicyStandard;

// src: RTTI (class key)
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    CombatPathingRequestGeneric() : unk168(0) {}

    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    Unknown14109d470Data unk190;
};

// An intrusive reference to a pathing request.
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* object)
    {
        T* old = ptr;
        if (object != old) {
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            ptr = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    T* get() const { return ptr; }

    T* ptr;
};

CombatPathingRequest* FUN_14109d470(BSTSmartPointer<CombatPathingRequest>& current)
{
    CombatPathingRequest* request = new CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>();
    current->Unk10(request);
    current = request;
    return current.get();
}
}   // namespace f4m_14109d470

// @f4 0x14109d810
namespace f4m_14109d810 {
class MemoryManager;
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);

class CombatPathingRequest;
extern void FUN_1411ed6e0(CombatPathingRequest*);

class __declspec(novtable) BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    char pathingState[0x138];
};
class __declspec(novtable) CombatPathingRequest : public BSPathingRequest {
public:
    CombatPathingRequest() { FUN_1411ed6e0(this); }
    char combatState[0x28];
};

struct BSFastNavmeshTriHandle {
    const void* pNavMesh;
    unsigned short usTriangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};
class CombatPathingGoalPolicyLocation {
    CombatPathingRequest* pRequest;
    BSFastNavmeshTriLocation Goal;
public:
    CombatPathingGoalPolicyLocation() : pRequest(nullptr) {}
};
class CombatTargetLocationSearch;
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {};
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
    CombatTargetLocationSearch* spTargetLocationSearch;
public:
    CombatPathingGoalPolicyFindTargetLocation() : spTargetLocationSearch(nullptr) {}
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
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual ~CombatPathingRequestGeneric();
    Goal GoalData;
    Search SearchData;
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation,
                                    CombatPathingSearchPolicyStandard> TargetLocationRequest;
template<class Derived, class Base> class BSTDerivedCreator;
template<> class BSTDerivedCreator<TargetLocationRequest, BSPathingRequest> {
public:
    virtual BSPathingRequest* Create() const;
};

// src: PC_PDB_2019 0x14109d810
BSPathingRequest* BSTDerivedCreator<TargetLocationRequest, BSPathingRequest>::Create() const
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(TargetLocationRequest), 0, false);
    return new (storage) TargetLocationRequest;
}
}   // namespace f4m_14109d810
