// src/f4staging/f4blk_1411a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include <stdint.h>

// @f4 0x1411ab2c0
namespace f4m_1411ab2c0 {
// src: reasoned name

void* FUN_1411aab70(void*, void*);

void* FUN_1411ab2c0(char* rcx)
{
    return FUN_1411aab70(rcx + 208, rcx);
}
}   // namespace f4m_1411ab2c0

// @f4 0x1411ab2d0
namespace f4m_1411ab2d0 {
// src: reasoned name

void* FUN_1411aace0(void*, void*);

void* FUN_1411ab2d0(char* rcx)
{
    return FUN_1411aace0(rcx + 208, rcx);
}
}   // namespace f4m_1411ab2d0

// @f4 0x1411ab2e0
namespace f4m_1411ab2e0 {
// src: reasoned name

void* FUN_1411aae50(void*, void*);

void* FUN_1411ab2e0(char* rcx)
{
    return FUN_1411aae50(rcx + 208, rcx);
}
}   // namespace f4m_1411ab2e0

// @f4 0x1411ab2f0
namespace f4m_1411ab2f0 {
// src: reasoned name

void* FUN_1411aab70(void*, void*);

void* FUN_1411ab2f0(char* rcx)
{
    return FUN_1411aab70(rcx + 152, rcx);
}
}   // namespace f4m_1411ab2f0

// @f4 0x1411ab300
namespace f4m_1411ab300 {
// src: reasoned name

void* FUN_1411aace0(void*, void*);

void* FUN_1411ab300(char* rcx)
{
    return FUN_1411aace0(rcx + 152, rcx);
}
}   // namespace f4m_1411ab300

// @f4 0x1411ab310
namespace f4m_1411ab310 {
// src: reasoned name

void* FUN_1411aae50(void*, void*);

void* FUN_1411ab310(char* rcx)
{
    return FUN_1411aae50(rcx + 152, rcx);
}
}   // namespace f4m_1411ab310

// @f4 0x1411ab320
namespace f4m_1411ab320 {
// src: reasoned name

void* FUN_1411aab70(void*, void*);

void* FUN_1411ab320(char* rcx)
{
    return FUN_1411aab70(rcx + 120, rcx);
}
}   // namespace f4m_1411ab320

// @f4 0x1411ab330
namespace f4m_1411ab330 {
// src: reasoned name

void* FUN_1411aace0(void*, void*);

void* FUN_1411ab330(char* rcx)
{
    return FUN_1411aace0(rcx + 120, rcx);
}
}   // namespace f4m_1411ab330

// @f4 0x1411ab340
namespace f4m_1411ab340 {
// src: reasoned name

void* FUN_1411aae50(void*, void*);

void* FUN_1411ab340(char* rcx)
{
    return FUN_1411aae50(rcx + 120, rcx);
}
}   // namespace f4m_1411ab340

// @f4 0x1411ab350
namespace f4m_1411ab350 {
// src: reasoned name

void* FUN_1411aab70(void*, void*);

void* FUN_1411ab350(char* rcx)
{
    return FUN_1411aab70(rcx + 64, rcx);
}
}   // namespace f4m_1411ab350

// @f4 0x1411ab360
namespace f4m_1411ab360 {
// src: reasoned name

void* FUN_1411aace0(void*, void*);

void* FUN_1411ab360(char* rcx)
{
    return FUN_1411aace0(rcx + 64, rcx);
}
}   // namespace f4m_1411ab360

// @f4 0x1411ab370
namespace f4m_1411ab370 {
// src: reasoned name

void* FUN_1411aae50(void*, void*);

void* FUN_1411ab370(char* rcx)
{
    return FUN_1411aae50(rcx + 64, rcx);
}
}   // namespace f4m_1411ab370

// @f4 0x1411ab380
namespace f4m_1411ab380 {
extern NiPoint3 DAT_145c08da0;

class CombatSearchLocation
{
public:
    CombatSearchLocation() : kLocation(DAT_145c08da0), pData(0), iIndex(0), fScore(-3.402823466e+38F), iFlags(0) {}
    NiPoint3 kLocation;
    uint32_t pad0c;
    void* pData;
    uint32_t iIndex;
    uint32_t pad1c;
    float fScore;
    uint32_t pad24;
    uint32_t iFlags;
    uint32_t pad2c;
};

class CombatBehaviorContextSearch
{
public:
    bool CheckForNewSearchLocation();
    bool FindSearchLocation(CombatSearchLocation& arLocation);
};

// src: PC_PDB_2019 0x1411ab380
bool CombatBehaviorContextSearch::CheckForNewSearchLocation()
{
    CombatSearchLocation kLocation;
    return FindSearchLocation(kLocation);
}
}   // namespace f4m_1411ab380

// @f4 0x1411ab3e0
namespace f4m_1411ab3e0 {
// The pathing request that is created.  src: RTTI
// (CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
//  CombatPathingSearchPolicyStandard>)
struct CombatPathingRequest;

struct RequestVtable {
    void (*destroy)(CombatPathingRequest* self, uint32_t flags);        // +0x00
    void* unknown08;                                                    // +0x08
    void (*init)(CombatPathingRequest* self, CombatPathingRequest* other);  // +0x10
};

struct CombatPathingRequest {
    RequestVtable* vtable;  // +0x000
    long refCount;          // +0x008
    char pad0C[0x15C];
    void* field168;         // +0x168
    void* field170;         // +0x170
    void* field178;         // +0x178
    char pad180[0x28];
    void* field1A8;         // +0x1A8
    void* field1B0;         // +0x1B0
    volatile uint32_t field1B8;  // +0x1B8
    volatile uint8_t field1BC;  // +0x1BC
};

// The owning pointer.  src: reasoned name
struct RequestOwner {
    CombatPathingRequest* request;  // +0x00
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;

// Prepares the memory manager before its first use.  src: reasoned name
extern "C" void FUN_141b0f450(void* manager, void* state);

// Constructs the request's base part.  src: reasoned name
extern "C" void FUN_1411ed6e0(CombatPathingRequest* request);

// The request's vtable.  src: RTTI
extern "C" char DAT_142d765c8[];

// Creates a new request, initialises it from the current one and installs it.
// src: RTTI
CombatPathingRequest* FUN_1411ab3e0(RequestOwner* self)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    CombatPathingRequest* request =
        static_cast<CombatPathingRequest*>(DAT_1438cc980.Allocate(0x1C0, 0, false));

    if (request != NULL)
    {
        FUN_1411ed6e0(request);
        request->vtable = reinterpret_cast<RequestVtable*>(DAT_142d765c8);
        request->field168 = 0;
        request->field170 = 0;
        request->field178 = 0;
        request->field1A8 = 0;
        request->field1B0 = 0;
        request->field1B8 = 0x10000;
        request->field1BC = 0;
    }
    else
    {
        request = NULL;
    }

    CombatPathingRequest* current = self->request;
    current->vtable->init(current, request);

    current = self->request;
    if (request != current)
    {
        if (request != NULL)
            _InterlockedIncrement(&request->refCount);

        self->request = request;

        if (current != NULL && _InterlockedDecrement(&current->refCount) == 0)
            current->vtable->destroy(current, 1);
    }

    return self->request;
}
}   // namespace f4m_1411ab3e0

// @f4 0x1411ab4e0
namespace f4m_1411ab4e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* FUN_1411a34a0(void* mem);
}

struct _1411ab4e0_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_1411ab4e0_Ref* other);
    long refCount;
};

struct _1411ab4e0_Ptr {
    _1411ab4e0_Ref* ptr;
    _1411ab4e0_Ref* Assign(_1411ab4e0_Ref* rhs) {
        _1411ab4e0_Ref* old = ptr;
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

// Allocates a child object of size 0x1d0, attaches it, and updates the pointer.
// src: reasoned name
_1411ab4e0_Ref* AttachNewChild_1411ab4e0(_1411ab4e0_Ptr* self) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1d0, 0, false);
    _1411ab4e0_Ref* obj = mem ? (_1411ab4e0_Ref*)FUN_1411a34a0(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace f4m_1411ab4e0

// @f4 0x1411ab5a0
namespace f4m_1411ab5a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* mgr, uint32_t* state);
void* __fastcall FUN_141b0efd0(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* FUN_1411a35f0(void* mem);
}

struct _1411ab5a0_Ref {
    virtual void DeleteThis(uint32_t flags);
    virtual void v1();
    virtual void Attach(_1411ab5a0_Ref* other);
    long refCount;
};

struct _1411ab5a0_Ptr {
    _1411ab5a0_Ref* ptr;
    _1411ab5a0_Ref* Assign(_1411ab5a0_Ref* rhs) {
        _1411ab5a0_Ref* old = ptr;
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

// Allocates a child object of size 0x1b0, attaches it, and updates the pointer.
// src: reasoned name
_1411ab5a0_Ref* AttachNewChild_1411ab5a0(_1411ab5a0_Ptr* self) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x1b0, 0, false);
    _1411ab5a0_Ref* obj = mem ? (_1411ab5a0_Ref*)FUN_1411a35f0(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace f4m_1411ab5a0

// @f4 0x1411ab690
namespace f4m_1411ab690 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1411ab3e0(void*);

void FUN_1411ab690(Object* apArg1)
{
    FUN_1411ab3e0(&apArg1->md0);
}
}   // namespace f4m_1411ab690

// @f4 0x1411ab6a0
namespace f4m_1411ab6a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1411ab4e0(void*);

void FUN_1411ab6a0(Object* apArg1)
{
    FUN_1411ab4e0(&apArg1->md0);
}
}   // namespace f4m_1411ab6a0

// @f4 0x1411ab6b0
namespace f4m_1411ab6b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1411ab5a0(void*);

void FUN_1411ab6b0(Object* apArg1)
{
    FUN_1411ab5a0(&apArg1->md0);
}
}   // namespace f4m_1411ab6b0

// @f4 0x1411ab6c0
namespace f4m_1411ab6c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1411ab3e0(void*);

void FUN_1411ab6c0(Object* apArg1)
{
    FUN_1411ab3e0(&apArg1->m98);
}
}   // namespace f4m_1411ab6c0

// @f4 0x1411ab6d0
namespace f4m_1411ab6d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1411ab4e0(void*);

void FUN_1411ab6d0(Object* apArg1)
{
    FUN_1411ab4e0(&apArg1->m98);
}
}   // namespace f4m_1411ab6d0

// @f4 0x1411ab6e0
namespace f4m_1411ab6e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1411ab5a0(void*);

void FUN_1411ab6e0(Object* apArg1)
{
    FUN_1411ab5a0(&apArg1->m98);
}
}   // namespace f4m_1411ab6e0

// @f4 0x1411ab6f0
namespace f4m_1411ab6f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1411ab3e0(void*);

void FUN_1411ab6f0(Object* apArg1)
{
    FUN_1411ab3e0(&apArg1->m78);
}
}   // namespace f4m_1411ab6f0

// @f4 0x1411ab700
namespace f4m_1411ab700 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1411ab4e0(void*);

void FUN_1411ab700(Object* apArg1)
{
    FUN_1411ab4e0(&apArg1->m78);
}
}   // namespace f4m_1411ab700

// @f4 0x1411ab710
namespace f4m_1411ab710 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1411ab5a0(void*);

void FUN_1411ab710(Object* apArg1)
{
    FUN_1411ab5a0(&apArg1->m78);
}
}   // namespace f4m_1411ab710

// @f4 0x1411ab720
namespace f4m_1411ab720 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1411ab3e0(void*);

void FUN_1411ab720(Object* apArg1)
{
    FUN_1411ab3e0(&apArg1->m40);
}
}   // namespace f4m_1411ab720

// @f4 0x1411ab730
namespace f4m_1411ab730 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1411ab4e0(void*);

void FUN_1411ab730(Object* apArg1)
{
    FUN_1411ab4e0(&apArg1->m40);
}
}   // namespace f4m_1411ab730

// @f4 0x1411ab740
namespace f4m_1411ab740 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1411ab5a0(void*);

void FUN_1411ab740(Object* apArg1)
{
    FUN_1411ab5a0(&apArg1->m40);
}
}   // namespace f4m_1411ab740

// @f4 0x1411ab750
namespace f4m_1411ab750 {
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
void FUN_1411a5370(void*, void*);

void FUN_1411ab750(Object* apThis, Arg1* apArg1)
{
	FUN_1411edc80();
	FUN_1411a5370(&apArg1->k168, &apThis->k168);
	apArg1->u1a8 = apThis->u1a8;
	apArg1->u1b0 = apThis->u1b0;
	unsigned __int64 v0 = apThis->u1b8;
	apArg1->u1b8 = v0;
}
}   // namespace f4m_1411ab750

// @f4 0x1411ab7b0
namespace f4m_1411ab7b0 {
struct Object;
struct Arg1;

struct Member168_Object
{
	char data[0x50];
};

struct Object
{
	char pad00[0x168];
	Member168_Object k168;
	unsigned __int64 u1b8;
	unsigned __int64 u1c0;
	unsigned __int64 u1c8;
};

struct Member168_Arg1
{
	char data[0x50];
};

struct Arg1
{
	char pad00[0x168];
	Member168_Arg1 k168;
	unsigned __int64 u1b8;
	unsigned __int64 u1c0;
	unsigned __int64 u1c8;
};

void FUN_1411edc80();
void FUN_14119b9d0(void*, void*);

void FUN_1411ab7b0(Object* apThis, Arg1* apArg1)
{
	FUN_1411edc80();
	FUN_14119b9d0(&apArg1->k168, &apThis->k168);
	apArg1->u1b8 = apThis->u1b8;
	apArg1->u1c0 = apThis->u1c0;
	unsigned __int64 v0 = apThis->u1c8;
	apArg1->u1c8 = v0;
}
}   // namespace f4m_1411ab7b0

// @f4 0x1411ab810
namespace f4m_1411ab810 {
struct Object;
struct Arg1;

struct Member168_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x168];
	Member168_Object k168;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
	unsigned __int64 u1a8;
};

struct Member168_Arg1
{
	char data[0x30];
};

struct Arg1
{
	char pad00[0x168];
	Member168_Arg1 k168;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
	unsigned __int64 u1a8;
};

void FUN_1411edc80();
void FUN_1411a53f0(void*, void*);

void FUN_1411ab810(Object* apThis, Arg1* apArg1)
{
	FUN_1411edc80();
	FUN_1411a53f0(&apArg1->k168, &apThis->k168);
	apArg1->u198 = apThis->u198;
	apArg1->u1a0 = apThis->u1a0;
	unsigned __int64 v0 = apThis->u1a8;
	apArg1->u1a8 = v0;
}
}   // namespace f4m_1411ab810

// @f4 0x1411ab870
namespace f4m_1411ab870 {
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

class CombatPathingGoalPolicyInvestigateLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411a2750(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x150, 0, false);
    if (memory) {
        return FUN_1411a2750(memory);
    }
    return 0;
}
}   // namespace f4m_1411ab870

// @f4 0x1411ab8c0
namespace f4m_1411ab8c0 {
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

class CombatPathingGoalPolicySearch;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411a2880(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x140, 0, false);
    if (memory) {
        return FUN_1411a2880(memory);
    }
    return 0;
}
}   // namespace f4m_1411ab8c0

// @f4 0x1411ab910
namespace f4m_1411ab910 {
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

class CombatPathingGoalPolicySearchWander;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411a2960(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x120, 0, false);
    if (memory) {
        return FUN_1411a2960(memory);
    }
    return 0;
}
}   // namespace f4m_1411ab910

// @f4 0x1411ab960
namespace f4m_1411ab960 {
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

class CombatPathingGoalPolicyInvestigateLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411a2a50(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x118, 0, false);
    if (memory) {
        return FUN_1411a2a50(memory);
    }
    return 0;
}
}   // namespace f4m_1411ab960

// @f4 0x1411ab9b0
namespace f4m_1411ab9b0 {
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

class CombatPathingGoalPolicySearch;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411a2b80(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x108, 0, false);
    if (memory) {
        return FUN_1411a2b80(memory);
    }
    return 0;
}
}   // namespace f4m_1411ab9b0

// @f4 0x1411aba00
namespace f4m_1411aba00 {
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

class CombatPathingGoalPolicySearchWander;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411a2c60(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xe8, 0, false);
    if (memory) {
        return FUN_1411a2c60(memory);
    }
    return 0;
}
}   // namespace f4m_1411aba00

// @f4 0x1411aba50
namespace f4m_1411aba50 {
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

class CombatPathingGoalPolicyInvestigateLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411a2d50(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xf8, 0, false);
    if (memory) {
        return FUN_1411a2d50(memory);
    }
    return 0;
}
}   // namespace f4m_1411aba50

// @f4 0x1411abaa0
namespace f4m_1411abaa0 {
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

class CombatPathingGoalPolicySearch;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411a2e80(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xe8, 0, false);
    if (memory) {
        return FUN_1411a2e80(memory);
    }
    return 0;
}
}   // namespace f4m_1411abaa0

// @f4 0x1411abaf0
namespace f4m_1411abaf0 {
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

class CombatPathingGoalPolicySearchWander;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411a2f50(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xc8, 0, false);
    if (memory) {
        return FUN_1411a2f50(memory);
    }
    return 0;
}
}   // namespace f4m_1411abaf0

// @f4 0x1411abb40
namespace f4m_1411abb40 {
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

class CombatPathingGoalPolicyInvestigateLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411a3030(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xc0, 0, false);
    if (memory) {
        return FUN_1411a3030(memory);
    }
    return 0;
}
}   // namespace f4m_1411abb40

// @f4 0x1411abb90
namespace f4m_1411abb90 {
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

class CombatPathingGoalPolicySearch;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411a3180(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    if (memory) {
        return FUN_1411a3180(memory);
    }
    return 0;
}
}   // namespace f4m_1411abb90

// @f4 0x1411abbe0
namespace f4m_1411abbe0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char * apInstanceBuffer, unsigned int * apuiInitFence);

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

struct AITimer {
    float fStartTime;
    float fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};
template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(nullptr) {}
};
class Actor;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
template<class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer() : ptr(nullptr) {}
};
class CombatPathController;
class CombatPath : public CombatObject {
    ActorHandle hActor;
    unsigned eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    unsigned Flags;
public:
    CombatPath() : Flags(0) {}
};

class CombatPathingRequest;
class BSPathingLOSGridMap;
class BSPathingLOSMap;
class CombatPathingGoalPolicySearchWander {
    CombatPathingRequest* pRequest;
    ActorHandle hActor;
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;
    NiPoint3 WanderLocation;
    BSTSmartPointer<BSPathingLOSMap> spLOSMap;
public:
    CombatPathingGoalPolicySearchWander()
        : pRequest(0) {}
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
    BSTSmartPointer<CombatPathingRequest> spRequest;
    Goal GoalData;
    Search SearchData;

};
class CombatPathDestinationNone {};

template<class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
typedef CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> SearchWanderPath;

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
// src: PC_PDB_2019 0x1411abbe0
CombatObjectBase* BSTDerivedCreator<SearchWanderPath, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    void* storage = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(sizeof(SearchWanderPath), 0, false);
    return new (storage) SearchWanderPath;
}
}   // namespace f4m_1411abbe0

// @f4 0x1411abca0
namespace f4m_1411abca0 {
extern uint8_t DAT_142d765c8[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_1411ed6e0(uint64_t);

uint64_t * FUN_1411abca0(void)

{
  uint64_t *destination1;
  
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  destination1 = (uint64_t *)FUN_141b0efd0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(0x1c0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != (uint64_t *)0x0) {
    FUN_1411ed6e0((uint64_t)(destination1));
    *destination1 = (uint64_t)DAT_142d765c8;
    destination1[0x2d] = 0;
    destination1[0x2e] = 0;
    destination1[0x2f] = 0;
    destination1[0x35] = 0;
    destination1[0x36] = 0;
    *(uint8_t *)((int64_t)destination1 + 0x1bc) = 0;
    *(uint32_t *)(destination1 + 0x37) = 0x10000;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace f4m_1411abca0

// @f4 0x1411abd40
namespace f4m_1411abd40 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicySearch;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* FUN_1411a34a0(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1d0, 0, false);
    if (memory) {
        return FUN_1411a34a0(memory);
    }
    return 0;
}
}   // namespace f4m_1411abd40

// @f4 0x1411abd90
namespace f4m_1411abd90 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicySearchWander;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* FUN_1411a35f0(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1b0, 0, false);
    if (memory) {
        return FUN_1411a35f0(memory);
    }
    return 0;
}
}   // namespace f4m_1411abd90

// @f4 0x1411abde0
namespace f4m_1411abde0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d753c8[];
void FUN_141b0f450(void*, void*);
void FUN_140779cb0(Result1*);

Result1* FUN_1411abde0()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x48, 0, false));
	if (r1)
	{
	FUN_140779cb0(r1);
	r1->pVtable = DAT_142d753c8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_1411abde0

// @f4 0x1411abe50
namespace f4m_1411abe50 {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric
{
public:
    virtual ~CombatPathingRequestGeneric();
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& arspSolution);

    unsigned char m_pad_0008[0x144 - 0x08];                 // +0x08
    unsigned int uiFlags;                                   // +0x144

    bool UseStandardGoal() const { return (uiFlags >> 1) & 1; }
    bool FinishedBuilding() const { return (uiFlags & 1) != 0; }
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
                                     CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities
{
template <class RequestType, class GoalPolicy, class SearchPolicy>
CombatPathBuilder* CreateBuilder(RequestType* apRequest, const PathingSolutionPtr& arspSolution);
}

extern "C" CombatPathBuilder* FUN_14119d6c0(Request* apRequest, const PathingSolutionPtr& arspSolution);

// src: RTTI (CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
//        CombatPathingSearchPolicyStandard>, virtual function slot 15)
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
                                               CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& arspSolution)
{
    bool bStandard = UseStandardGoal();
    if (bStandard && !FinishedBuilding())
        bStandard = false;
    if (bStandard)
        return FUN_14119d6c0(this, arspSolution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyInvestigateLocation,
                                                     CombatPathingSearchPolicyStandard>(this, arspSolution);
}
}   // namespace f4m_1411abe50

// @f4 0x1411abe70
namespace f4m_1411abe70 {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* FUN_14119d8c0(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: inferred from request vftable slot 15 and its policy-specific builder helper
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& solution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return FUN_14119d8c0(this, solution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>(this, solution);
}
}   // namespace f4m_1411abe70

// @f4 0x1411abe90
namespace f4m_1411abe90 {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* FUN_14119dac0(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x1411abe90
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& solution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return FUN_14119dac0(this, solution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>(this, solution);
}
}   // namespace f4m_1411abe90

// @f4 0x1411abeb0
namespace f4m_1411abeb0 {
// CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyInvestigateLocation,
// CombatPathingSearchPolicyStandard>, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>
extern char DAT_142d77628;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1411abeb0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1411abeb0
{
    void* vtbl;
    Owner_FUN_1411abeb0* owner;
};

struct Search_FUN_1411abeb0
{
    void* vtbl;
};

void FUN_1411a1cf0(void* memory, PathBuilder_FUN_1411abeb0* builder, Owner_FUN_1411abeb0** owner);
Search_FUN_1411abeb0* FUN_1411a1de0(void* memory, PathBuilder_FUN_1411abeb0* builder, Owner_FUN_1411abeb0** owner);

Search_FUN_1411abeb0* FUN_1411abeb0(PathBuilder_FUN_1411abeb0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x228, 0, false);
            if (memory)
                return FUN_1411a1de0(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1411abeb0* search = (Search_FUN_1411abeb0*)FUN_141b0efd0(&DAT_1438cc980, 0x230, 0, false);
            if (search)
            {
                FUN_1411a1cf0(search, self, &self->owner);
                search->vtbl = &DAT_142d77628;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1411abeb0

// @f4 0x1411abfc0
namespace f4m_1411abfc0 {
// CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicySearch,
// CombatPathingSearchPolicyStandard>, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>
extern char DAT_142d773e8;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1411abfc0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1411abfc0
{
    void* vtbl;
    Owner_FUN_1411abfc0* owner;
};

struct Search_FUN_1411abfc0
{
    void* vtbl;
};

void FUN_1411a1eb0(void* memory, PathBuilder_FUN_1411abfc0* builder, Owner_FUN_1411abfc0** owner);
Search_FUN_1411abfc0* FUN_1411a1f90(void* memory, PathBuilder_FUN_1411abfc0* builder, Owner_FUN_1411abfc0** owner);

Search_FUN_1411abfc0* FUN_1411abfc0(PathBuilder_FUN_1411abfc0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x238, 0, false);
            if (memory)
                return FUN_1411a1f90(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1411abfc0* search = (Search_FUN_1411abfc0*)FUN_141b0efd0(&DAT_1438cc980, 0x240, 0, false);
            if (search)
            {
                FUN_1411a1eb0(search, self, &self->owner);
                search->vtbl = &DAT_142d773e8;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1411abfc0
