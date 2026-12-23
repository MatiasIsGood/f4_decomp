// src/f4staging/f4blk_141170000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14117a1e0
namespace f4m_14117a1e0 {
// src: reasoned name

void* FUN_141179d00(void*, void*);

void* FUN_14117a1e0(char* rcx)
{
    return FUN_141179d00(rcx + 208, rcx);
}
}   // namespace f4m_14117a1e0

// @f4 0x14117a1f0
namespace f4m_14117a1f0 {
// src: reasoned name

void* FUN_141179e70(void*, void*);

void* FUN_14117a1f0(char* rcx)
{
    return FUN_141179e70(rcx + 208, rcx);
}
}   // namespace f4m_14117a1f0

// @f4 0x14117a200
namespace f4m_14117a200 {
// src: reasoned name

void* FUN_141179d00(void*, void*);

void* FUN_14117a200(char* rcx)
{
    return FUN_141179d00(rcx + 152, rcx);
}
}   // namespace f4m_14117a200

// @f4 0x14117a210
namespace f4m_14117a210 {
// src: reasoned name

void* FUN_141179e70(void*, void*);

void* FUN_14117a210(char* rcx)
{
    return FUN_141179e70(rcx + 152, rcx);
}
}   // namespace f4m_14117a210

// @f4 0x14117a220
namespace f4m_14117a220 {
// src: reasoned name

void* FUN_141179d00(void*, void*);

void* FUN_14117a220(char* rcx)
{
    return FUN_141179d00(rcx + 120, rcx);
}
}   // namespace f4m_14117a220

// @f4 0x14117a230
namespace f4m_14117a230 {
// src: reasoned name

void* FUN_141179e70(void*, void*);

void* FUN_14117a230(char* rcx)
{
    return FUN_141179e70(rcx + 120, rcx);
}
}   // namespace f4m_14117a230

// @f4 0x14117a240
namespace f4m_14117a240 {
// src: reasoned name

void* FUN_141179d00(void*, void*);

void* FUN_14117a240(char* rcx)
{
    return FUN_141179d00(rcx + 64, rcx);
}
}   // namespace f4m_14117a240

// @f4 0x14117a250
namespace f4m_14117a250 {
// src: reasoned name

void* FUN_141179e70(void*, void*);

void* FUN_14117a250(char* rcx)
{
    return FUN_141179e70(rcx + 64, rcx);
}
}   // namespace f4m_14117a250

// @f4 0x14117a260
namespace f4m_14117a260 {
float FUN_1410b6740(uint64_t, uint64_t, float, float);

uint64_t FUN_14117a260(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4, float arg5)
{
    const float callResult271 = FUN_1410b6740(arg2, arg3, arg4, arg5);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0;
    *reinterpret_cast<float*>(arg1) = callResult271;
    return arg1;
}
}   // namespace f4m_14117a260

// @f4 0x14117a2a0
namespace f4m_14117a2a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* FUN_141175250(void* mem);
}

struct _14117a2a0_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_14117a2a0_Ref* other);
    long refCount;
};

struct _14117a2a0_Ptr {
    _14117a2a0_Ref* ptr;
    _14117a2a0_Ref* Assign(_14117a2a0_Ref* rhs) {
        _14117a2a0_Ref* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->refCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x198, attaches it, and updates the pointer.
// src: reasoned name
_14117a2a0_Ref* AttachNewChild_14117a2a0(_14117a2a0_Ptr* self) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x198, 0, false);
    _14117a2a0_Ref* obj = mem ? (_14117a2a0_Ref*)FUN_141175250(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace f4m_14117a2a0

// @f4 0x14117a360
namespace f4m_14117a360 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatPathingRequest (src: RTTI); its constructor is FUN_1411ed6e0.
class CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequest_FUN_1411ed6e0() throw();
    virtual ~CombatPathingRequest_FUN_1411ed6e0();
    virtual void Slot1();
    virtual void Slot2(CombatPathingRequest_FUN_1411ed6e0* request);

    uint32_t refCount;          // 0x08
    char pad0C[0x168 - 0xC];
};

class CombatPathingGoalPolicyReturnToCombatArea
{
public:
    CombatPathingGoalPolicyReturnToCombatArea() : target(0) {}
    void* target;           // 0x168
    char pad[0x190 - 0x170];
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard()
        : a(0), b(0), c(0), flags(0x10000), flag(0)
    {
    }
    void* a;                // 0x190
    char pad198[0x10];
    void* b;                // 0x1a8
    void* c;                // 0x1b0
    uint32_t flags;         // 0x1b8
    uint8_t flag;           // 0x1bc
    char pad1bd[3];
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequestGeneric() {}
    virtual ~CombatPathingRequestGeneric();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    GoalPolicy goalPolicy;
    SearchPolicy searchPolicy;
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> Request_14117a360;

struct Holder_14117a360
{
    CombatPathingRequest_FUN_1411ed6e0* request;
};

CombatPathingRequest_FUN_1411ed6e0* FUN_14117a360(Holder_14117a360* holder)
{
    CombatPathingRequest_FUN_1411ed6e0* created = new Request_14117a360();
    holder->request->Slot2(created);
    CombatPathingRequest_FUN_1411ed6e0* old = holder->request;
    if (created != old)
    {
        if (created)
            _InterlockedIncrement((long*)&created->refCount);
        holder->request = created;
        if (old && _InterlockedDecrement((long*)&old->refCount) == 0)
            delete old;
    }
    return holder->request;
}
}   // namespace f4m_14117a360

// @f4 0x14117a470
namespace f4m_14117a470 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14117a2a0(void*);

void FUN_14117a470(Object* apArg1)
{
    FUN_14117a2a0(&apArg1->md0);
}
}   // namespace f4m_14117a470

// @f4 0x14117a480
namespace f4m_14117a480 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14117a360(void*);

void FUN_14117a480(Object* apArg1)
{
    FUN_14117a360(&apArg1->md0);
}
}   // namespace f4m_14117a480

// @f4 0x14117a490
namespace f4m_14117a490 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14117a2a0(void*);

void FUN_14117a490(Object* apArg1)
{
    FUN_14117a2a0(&apArg1->m98);
}
}   // namespace f4m_14117a490

// @f4 0x14117a4a0
namespace f4m_14117a4a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14117a360(void*);

void FUN_14117a4a0(Object* apArg1)
{
    FUN_14117a360(&apArg1->m98);
}
}   // namespace f4m_14117a4a0

// @f4 0x14117a4b0
namespace f4m_14117a4b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14117a2a0(void*);

void FUN_14117a4b0(Object* apArg1)
{
    FUN_14117a2a0(&apArg1->m78);
}
}   // namespace f4m_14117a4b0

// @f4 0x14117a4c0
namespace f4m_14117a4c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14117a360(void*);

void FUN_14117a4c0(Object* apArg1)
{
    FUN_14117a360(&apArg1->m78);
}
}   // namespace f4m_14117a4c0

// @f4 0x14117a4d0
namespace f4m_14117a4d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14117a2a0(void*);

void FUN_14117a4d0(Object* apArg1)
{
    FUN_14117a2a0(&apArg1->m40);
}
}   // namespace f4m_14117a4d0

// @f4 0x14117a4e0
namespace f4m_14117a4e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14117a360(void*);

void FUN_14117a4e0(Object* apArg1)
{
    FUN_14117a360(&apArg1->m40);
}
}   // namespace f4m_14117a4e0

// @f4 0x14117a4f0
namespace f4m_14117a4f0 {
struct PairEntry
{
    uint32_t first;
    uint32_t second;
    uint64_t data;
};

void FUN_14117a4f0(PairEntry* dest, uint64_t data, uint32_t* srcFirst, uint32_t* srcSecond)
{
    if (dest == 0)
        return;
    dest->first = *srcFirst;
    dest->second = *srcSecond;
    dest->data = data;
}
}   // namespace f4m_14117a4f0

// @f4 0x14117a510
namespace f4m_14117a510 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x168];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned char u17c;
	char pad17d[0x3];
	unsigned __int64 u180;
	unsigned __int64 u188;
	unsigned __int64 u190;
};

struct Arg1
{
	char pad00[0x168];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned char u17c;
	char pad17d[0x3];
	unsigned __int64 u180;
	unsigned __int64 u188;
	unsigned __int64 u190;
};

void FUN_1411edc80();

void FUN_14117a510(Object* apThis, Arg1* apArg1)
{
	FUN_1411edc80();
	apArg1->u168 = apThis->u168;
	apArg1->u170 = apThis->u170;
	apArg1->u174 = apThis->u174;
	apArg1->u178 = apThis->u178;
	apArg1->u17c = (unsigned char)apThis->u17c;
	apArg1->u180 = apThis->u180;
	apArg1->u188 = apThis->u188;
	unsigned __int64 v0 = apThis->u190;
	apArg1->u190 = v0;
}
}   // namespace f4m_14117a510

// @f4 0x14117a5a0
namespace f4m_14117a5a0 {
struct Object;
struct Arg1;

struct Member168_Object
{
	char data[0x40];
};

struct Object
{
	char pad00[0x168];
	Member168_Object k168;
	unsigned __int64 u1a8;
	unsigned __int64 u1b0;
	unsigned __int64 u1b8;
};

struct Member168_Arg1
{
	char data[0x40];
};

struct Arg1
{
	char pad00[0x168];
	Member168_Arg1 k168;
	unsigned __int64 u1a8;
	unsigned __int64 u1b0;
	unsigned __int64 u1b8;
};

void FUN_1411edc80();
void FUN_1411763a0(void*, void*);

void FUN_14117a5a0(Object* apThis, Arg1* apArg1)
{
	FUN_1411edc80();
	FUN_1411763a0(&apArg1->k168, &apThis->k168);
	apArg1->u1a8 = apThis->u1a8;
	apArg1->u1b0 = apThis->u1b0;
	unsigned __int64 v0 = apThis->u1b8;
	apArg1->u1b8 = v0;
}
}   // namespace f4m_14117a5a0

// @f4 0x14117a600
namespace f4m_14117a600 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindValidLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141174900(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x108, 0, false);
    if (memory) {
        return FUN_141174900(memory);
    }
    return 0;
}
}   // namespace f4m_14117a600

// @f4 0x14117a650
namespace f4m_14117a650 {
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

class CombatPathingGoalPolicyReturnToCombatArea;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141174a10(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x150, 0, false);
    if (memory) {
        return FUN_141174a10(memory);
    }
    return 0;
}
}   // namespace f4m_14117a650

// @f4 0x14117a6a0
namespace f4m_14117a6a0 {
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

class CombatPathingGoalPolicyFindValidLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141174b50(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xd0, 0, false);
    if (memory) {
        return FUN_141174b50(memory);
    }
    return 0;
}
}   // namespace f4m_14117a6a0

// @f4 0x14117a6f0
namespace f4m_14117a6f0 {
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

class CombatPathingGoalPolicyReturnToCombatArea;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141174c60(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x118, 0, false);
    if (memory) {
        return FUN_141174c60(memory);
    }
    return 0;
}
}   // namespace f4m_14117a6f0

// @f4 0x14117a740
namespace f4m_14117a740 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFindValidLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141174da0(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    if (memory) {
        return FUN_141174da0(memory);
    }
    return 0;
}
}   // namespace f4m_14117a740

// @f4 0x14117a790
namespace f4m_14117a790 {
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

class CombatPathingGoalPolicyReturnToCombatArea;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141174eb0(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xf8, 0, false);
    if (memory) {
        return FUN_141174eb0(memory);
    }
    return 0;
}
}   // namespace f4m_14117a790

// @f4 0x14117a7e0
namespace f4m_14117a7e0 {
struct NiPoint3
{
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};


extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern long DAT_145c08e70;

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class NiRefObject
{
public:
    NiRefObject() throw() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

extern NiPoint3 DAT_145c08da0;

class CombatObjectBase
{
};

class CombatPathingGoalPolicyFindValidLocation
{
};

class CombatPathingSearchPolicyStandard
{
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
};

class CombatPathDestinationNone
{
};

class CombatPath : public NiRefObject
{
public:
    virtual void DummyPath();
    CombatPath() throw()
    {
        bounds[0] = -3.402823466e+38f;
        bounds[1] = -3.402823466e+38f;
        bounds[2] = -3.402823466e+38f;
        bounds[3] = -3.402823466e+38f;
        field30 = 0;
        field38 = 0;
        field40 = 0;
        field48 = 0;
        field50 = DAT_145c08da0;
        field5c = 0;
        field60 = 0;
        field68 = 0;
        field74 = 0;
    }

    struct Field10 { uint32_t value; Field10() : value(0) {} } field10;
    uint32_t pad14[3];
    float bounds[4];
    void* field30;
    uint32_t field38;
    uint32_t pad3c;
    void* field40;
    void* field48;
    NiPoint3 field50;
    uint8_t field5c;
    void* field60;
    void* field68;
    uint32_t flags;
    uint8_t field74;
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPath
{
public:
    CombatPathT() throw() { flags = 0x10000; }

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    virtual void Dummy();
};

typedef CombatPathT<CombatPath,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> Path_14117a7e0;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* FUN_14117a7e0();
};

template <>
CombatObjectBase* BSTDerivedCreator<Path_14117a7e0, CombatObjectBase>::FUN_14117a7e0()
{
    return (CombatObjectBase*)new Path_14117a7e0();
}
}   // namespace f4m_14117a7e0

// @f4 0x14117a8d0
namespace f4m_14117a8d0 {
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

class CombatPathingGoalPolicyReturnToCombatArea;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411750f0(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xc0, 0, false);
    if (memory) {
        return FUN_1411750f0(memory);
    }
    return 0;
}
}   // namespace f4m_14117a8d0

// @f4 0x14117a920
namespace f4m_14117a920 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindValidLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* FUN_141175250(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x198, 0, false);
    if (memory) {
        return FUN_141175250(memory);
    }
    return 0;
}
}   // namespace f4m_14117a920

// @f4 0x14117a970
namespace f4m_14117a970 {
struct Request {
    void* vtable;
    uint8_t pad8[0x160];
    uint64_t a;
    uint8_t pad170[0x20];
    uint64_t b;
    uint8_t pad198[0x10];
    uint64_t c;
    uint64_t d;
    volatile uint32_t flags;
    volatile uint8_t flag;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142d726b8[];
void FUN_1411ed6e0(void*);
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, size_t, int, bool);

void* FUN_14117a970()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Request* obj = (Request*)FUN_141b0efd0(DAT_1438cc980, 0x1c0, 0, false);
    if (obj)
    {
        FUN_1411ed6e0(obj);
        ((void**)obj)[0] = (void*)DAT_142d726b8;
        obj->a = 0;
        obj->b = 0;
        obj->c = 0;
        obj->d = 0;
        obj->flag = 0;
        obj->flags = 0x10000;
        return obj;
    }
    return obj;
}
}   // namespace f4m_14117a970

// @f4 0x14117aa00
namespace f4m_14117aa00 {
// src: RTTI. BSTDerivedCreator<CombatDisableActionController, CombatObjectBase>, virtual slot 1: creates a new
// disable-action controller (MemoryManager-allocated NiRefObject, counted in the live-object total, fields cleared).

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
extern volatile long DAT_145c08e70;     // NiRefObject live object count
void FUN_141b0f450(MemoryManager* singleton, int* state);

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    uint32_t m_uiRefCount;   // 08
};

// src: RTTI (CombatObjectBase)
class __declspec(novtable) CombatObjectBase : public NiRefObject
{
public:
};

// src: RTTI (CombatDisableActionController)
class CombatDisableActionController : public CombatObjectBase
{
public:
    CombatDisableActionController() {}
    virtual ~CombatDisableActionController();

    struct State { State() : value(0) {} uint32_t value; } unk10;   // 10
};

class CombatObjectCreator
{
public:
    virtual ~CombatObjectCreator();
    virtual CombatObjectBase* CreateObject() = 0;
};

// src: RTTI (BSTDerivedCreator<Derived, Base>)
template <class Derived, class Base>
class BSTDerivedCreator : public CombatObjectCreator
{
public:
    virtual Base* CreateObject();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::CreateObject()
{
    return new Derived;
}

template class BSTDerivedCreator<CombatDisableActionController, CombatObjectBase>;
}   // namespace f4m_14117aa00

// @f4 0x14117aa70
namespace f4m_14117aa70 {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyFindValidLocation;
class CombatPathingGoalPolicyStandard;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x14117aa70
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& solution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(this, solution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>(this, solution);
}
}   // namespace f4m_14117aa70

// @f4 0x14117aa90
namespace f4m_14117aa90 {
struct CombatPathingRequest
{
    char pad144[0x144];
    uint32_t b0 : 1;
    uint32_t b1 : 1;
};

void* FUN_1411710e0(void*, void*);

void* FUN_14117aa90(CombatPathingRequest* self, void* arg2)
{
    bool flag = self->b1;
    if (flag)
        return FUN_1411710e0(self, arg2);
    if (flag)
        return FUN_1411710e0(self, arg2);
    return FUN_1411710e0(self, arg2);
}
}   // namespace f4m_14117aa90

// @f4 0x14117aaa0
namespace f4m_14117aaa0 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>
extern char DAT_142d73738;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_14117aaa0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_14117aaa0
{
    void* vtbl;
    Owner_FUN_14117aaa0* owner;
};

struct Search_FUN_14117aaa0
{
    void* vtbl;
};

void FUN_1411741e0(void* memory, PathBuilder_FUN_14117aaa0* builder, Owner_FUN_14117aaa0** owner);
Search_FUN_14117aaa0* FUN_1411742b0(void* memory, PathBuilder_FUN_14117aaa0* builder, Owner_FUN_14117aaa0** owner);

Search_FUN_14117aaa0* FUN_14117aaa0(PathBuilder_FUN_14117aaa0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x200, 0, false);
            if (memory)
                return FUN_1411742b0(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_14117aaa0* search = (Search_FUN_14117aaa0*)FUN_141b0efd0(&DAT_1438cc980, 0x208, 0, false);
            if (search)
            {
                FUN_1411741e0(search, self, &self->owner);
                search->vtbl = &DAT_142d73738;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_14117aaa0

// @f4 0x14117abb0
namespace f4m_14117abb0 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>
extern char DAT_142d73618;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_14117abb0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_14117abb0
{
    void* vtbl;
    Owner_FUN_14117abb0* owner;
};

struct Search_FUN_14117abb0
{
    void* vtbl;
};

void FUN_141174370(void* memory, PathBuilder_FUN_14117abb0* builder, Owner_FUN_14117abb0** owner);
Search_FUN_14117abb0* FUN_141174450(void* memory, PathBuilder_FUN_14117abb0* builder, Owner_FUN_14117abb0** owner);

Search_FUN_14117abb0* FUN_14117abb0(PathBuilder_FUN_14117abb0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x228, 0, false);
            if (memory)
                return FUN_141174450(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_14117abb0* search = (Search_FUN_14117abb0*)FUN_141b0efd0(&DAT_1438cc980, 0x230, 0, false);
            if (search)
            {
                FUN_141174370(search, self, &self->owner);
                search->vtbl = &DAT_142d73618;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_14117abb0
