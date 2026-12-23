// src/f4staging/f4blk_141140000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1411480a0
namespace f4m_1411480a0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_141147fd0(void*);

void FUN_1411480a0(Object* apArg1)
{
    FUN_141147fd0(&apArg1->md0);
}
}   // namespace f4m_1411480a0

// @f4 0x1411480b0
namespace f4m_1411480b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141147fd0(void*);

void FUN_1411480b0(Object* apArg1)
{
    FUN_141147fd0(&apArg1->m98);
}
}   // namespace f4m_1411480b0

// @f4 0x1411480c0
namespace f4m_1411480c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_141147fd0(void*);

void FUN_1411480c0(Object* apArg1)
{
    FUN_141147fd0(&apArg1->m78);
}
}   // namespace f4m_1411480c0

// @f4 0x1411480d0
namespace f4m_1411480d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_141147fd0(void*);

void FUN_1411480d0(Object* apArg1)
{
    FUN_141147fd0(&apArg1->m40);
}
}   // namespace f4m_1411480d0

// @f4 0x1411480e0
namespace f4m_1411480e0 {
extern "C" void FUN_1411edc80(void* self, void* other);

struct FUN_141101310_Struct
{
    uint8_t unk000[0x168];
    uint64_t unk168;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17c;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
};

extern "C" void FUN_1411480e0(FUN_141101310_Struct* self, FUN_141101310_Struct* other)
{
    FUN_1411edc80(self, other);
    other->unk168 = self->unk168;
    other->unk170 = self->unk170;
    other->unk174 = self->unk174;
    other->unk178 = self->unk178;
    other->unk17c = self->unk17c;
    other->unk180 = self->unk180;
    other->unk188 = self->unk188;
    other->unk190 = self->unk190;
}
}   // namespace f4m_1411480e0

// @f4 0x141148170
namespace f4m_141148170 {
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

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141143ee0(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x108, 0, false);
    if (memory) {
        return FUN_141143ee0(memory);
    }
    return 0;
}
}   // namespace f4m_141148170

// @f4 0x1411481c0
namespace f4m_1411481c0 {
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

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1411440b0(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xd0, 0, false);
    if (memory) {
        return FUN_1411440b0(memory);
    }
    return 0;
}
}   // namespace f4m_1411481c0

// @f4 0x141148210
namespace f4m_141148210 {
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

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_141144270(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    if (memory) {
        return FUN_141144270(memory);
    }
    return 0;
}
}   // namespace f4m_141148210

// @f4 0x141148260
namespace f4m_141148260 {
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

class CombatPathingGoalPolicyFlee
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
    uint32_t field5c;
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
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> FleePath_141148260;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* FUN_141148260();
};

template <>
CombatObjectBase* BSTDerivedCreator<FleePath_141148260, CombatObjectBase>::FUN_141148260()
{
    return (CombatObjectBase*)new FleePath_141148260();
}
}   // namespace f4m_141148260

// @f4 0x141148350
namespace f4m_141148350 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* FUN_141144530(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x198, 0, false);
    if (memory) {
        return FUN_141144530(memory);
    }
    return 0;
}
}   // namespace f4m_141148350

// @f4 0x1411483a0
namespace f4m_1411483a0 {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyFlee;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* FUN_141140480(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x1411483a0
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& solution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return FUN_141140480(this, solution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>(this, solution);
}
}   // namespace f4m_1411483a0

// @f4 0x1411483c0
namespace f4m_1411483c0 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>
extern char DAT_142d6f7a8;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1411483c0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1411483c0
{
    void* vtbl;
    Owner_FUN_1411483c0* owner;
};

struct Search_FUN_1411483c0
{
    void* vtbl;
};

void FUN_1411439d0(void* memory, PathBuilder_FUN_1411483c0* builder, Owner_FUN_1411483c0** owner);
Search_FUN_1411483c0* FUN_141143aa0(void* memory, PathBuilder_FUN_1411483c0* builder, Owner_FUN_1411483c0** owner);

Search_FUN_1411483c0* FUN_1411483c0(PathBuilder_FUN_1411483c0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x200, 0, false);
            if (memory)
                return FUN_141143aa0(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1411483c0* search = (Search_FUN_1411483c0*)FUN_141b0efd0(&DAT_1438cc980, 0x208, 0, false);
            if (search)
            {
                FUN_1411439d0(search, self, &self->owner);
                search->vtbl = &DAT_142d6f7a8;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1411483c0

// @f4 0x141148be0
namespace f4m_141148be0 {
// A 12-byte record (a pointer and a value).
struct FUN_141148be0_Record
{
    FUN_141148be0_Record(const FUN_141148be0_Record& o) throw() : object(o.object), value(o.value) {}
    void*    object;
    uint32_t value;
};

// Reasoned: an allocator's construct for records (the storage may be NULL; the allocator is not used).
struct FUN_141148be0_Allocator
{
    void FUN_141148be0(FUN_141148be0_Record* storage, const FUN_141148be0_Record* value);
};

void FUN_141148be0_Allocator::FUN_141148be0(FUN_141148be0_Record* storage, const FUN_141148be0_Record* value)
{
    new (storage) FUN_141148be0_Record(*value);
}
}   // namespace f4m_141148be0

// @f4 0x141148c00
namespace f4m_141148c00 {
struct FUN_141148c00_Record
{
    uint64_t unk00;
    float    best; // 0x08
};

// Reasoned: resets a record's best value to -FLT_MAX (the record may be NULL).
struct FUN_141148c00_Owner
{
    void FUN_141148c00(FUN_141148c00_Record* record);
};

void FUN_141148c00_Owner::FUN_141148c00(FUN_141148c00_Record* record)
{
    if (record)
        record->best = -3.402823466e+38f;
}
}   // namespace f4m_141148c00

// @f4 0x141148c10
namespace f4m_141148c10 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* flag);
extern "C" void* __fastcall FUN_141b0efd0(void* mgr, size_t sz, uint32_t align, bool b);

struct _141148c10_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _141148c10_Ref* __fastcall FUN_1411444a0(void* mem, void* a, void* b);

struct _141148c10_Ptr {
    _141148c10_Ref* p;
    void operator=(_141148c10_Ref* rhs) {
        _141148c10_Ref* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->refCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->refCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct _141148c10_Obj {
    _141148c10_Ptr ptr;
    uint8_t pad8[0x18];
    uint8_t end40[8];

    // src: reasoned name
    _141148c10_Ref* __fastcall InitPtr();
};

_141148c10_Ref* __fastcall _141148c10_Obj::InitPtr() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x198, 0, false);
    _141148c10_Ref* res = mem ? FUN_1411444a0(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace f4m_141148c10

// @f4 0x141148ca0
namespace f4m_141148ca0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_141148c10(void*);

void FUN_141148ca0(Object* apArg1)
{
    FUN_141148c10(&apArg1->md0);
}
}   // namespace f4m_141148ca0

// @f4 0x141148cb0
namespace f4m_141148cb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_141148c10(void*);

void FUN_141148cb0(Object* apArg1)
{
    FUN_141148c10(&apArg1->m98);
}
}   // namespace f4m_141148cb0

// @f4 0x141148cc0
namespace f4m_141148cc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_141148c10(void*);

void FUN_141148cc0(Object* apArg1)
{
    FUN_141148c10(&apArg1->m78);
}
}   // namespace f4m_141148cc0

// @f4 0x141148cd0
namespace f4m_141148cd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_141148c10(void*);

void FUN_141148cd0(Object* apArg1)
{
    FUN_141148c10(&apArg1->m40);
}
}   // namespace f4m_141148cd0

// @f4 0x141148ce0
namespace f4m_141148ce0 {
// Does nothing (an empty override or callback).
void FUN_141148ce0()
{
}
}   // namespace f4m_141148ce0

// @f4 0x141148cf0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141148cf0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141148cf0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141148cf0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141148d10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141148d10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141148d10(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141148d10
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141148d30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141148d30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141148d30(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141148d30
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141148d50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_141148d50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_141148d50(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_141148d50
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141148d70
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_141148d70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_141148d70(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_141148d70
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x141148d90
namespace f4m_141148d90 {
// Does nothing (an empty override or callback).
void FUN_141148d90()
{
}
}   // namespace f4m_141148d90

// @f4 0x141148da0
namespace f4m_141148da0 {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback1V)(uint64_t);
extern void FUN_1410c7be0(uint64_t);
extern void FUN_1410c7c40(uint64_t, uint64_t);

void FUN_141148da0(int64_t argument1,int64_t argument2)
{
  char value1;

  ((Callback1V)(*(uint64_t *)(argument1 + 0x30)))((uint64_t)(*(uint64_t *)(argument1 + 0x38)));
  value1 = (char)(((Callback0R)(*(uint64_t *)(argument1 + 0x28)))());
  if (value1 != '\0') {
    FUN_1410c7c40((uint64_t)(argument2), (uint64_t)(0));
    return;
  }
  if (*(char *)(argument1 + 0x40) != '\0') {
    *(uint32_t *)(argument2 + 0x148) = 1;
  }
  FUN_1410c7be0((uint64_t)(argument2));
  return;
}
}   // namespace f4m_141148da0

// @f4 0x141148e00
namespace f4m_141148e00 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t FUN_1410c0ca0(void);
extern void FUN_1410c7be0(uint64_t);
extern void FUN_1410c7c40(uint64_t, uint64_t);

void FUN_141148e00(int64_t argument1,int64_t argument2)
{
  int64_t value1;
  char value2;

  value1 = FUN_1410c0ca0();
  value2 = (char)(((Callback1R)(*(uint64_t *)(argument1 + 0x28)))((uint64_t)(*(int *)(argument1 + 0x30) + value1)));
  if (value2 != '\0') {
    FUN_1410c7c40((uint64_t)(argument2), (uint64_t)(0));
    return;
  }
  if (*(char *)(argument1 + 0x38) != '\0') {
    *(uint32_t *)(argument2 + 0x148) = 1;
  }
  FUN_1410c7be0((uint64_t)(argument2));
  return;
}
}   // namespace f4m_141148e00

// @f4 0x141148e60
namespace f4m_141148e60 {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t DAT_146a8c8f0;
void FUN_1410c7be0(int64_t a1);
void FUN_1410c7c40(int64_t a1,uint32_t a2);

void FUN_141148e60(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;
  
  l1 = *(int64_t *) ((int64_t)&DAT_146a8c8f0);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    FUN_1410c7c40(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  FUN_1410c7be0(a2);
  return;
}
}   // namespace f4m_141148e60

// @f4 0x141148f80
namespace f4m_141148f80 {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(const NiPoint3& p) throw() : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) throw() { x = p.x; y = p.y; z = p.z; return *this; }
    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;

struct SingletonArray_14114d0e0
{
    char pad00[0x18];
    uint32_t count;             // 0x18
};

SingletonArray_14114d0e0* GetSingletonArray_14114d0e0() throw();

class CombatBehaviorContextBase;
class CombatBehaviorContextFlee;

template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase
{
};

template <class T>
class CombatStaticBlackboard
{
public:
    CombatStaticBlackboard() throw();
};

template <class T>
class Ptr_14113f870
{
public:
    Ptr_14113f870() throw() : p(0) {}
    T* p;
};

class CombatBehaviorContextHide
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee, CombatBehaviorContextBase> >
{
public:
    CombatBehaviorContextHide() throw()
        : kPoint(DAT_145c08da0), uiFlags(0)
    {
    }
    static void* operator new(size_t, void* p) throw() { return p; }

    NiPoint3 kPoint;            // 0x00
    Ptr_14113f870<void> spTarget;   // 0x10
    uint32_t uiFlags;           // 0x18
};

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    template <class T>
    ObjectPtr Allocate();
    void CheckBuffer(uint32_t size) throw();

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextHide>()
{
    uint32_t size = (((GetSingletonArray_14114d0e0()->count + 3) & ~3u) + 0x20 + 3) & ~3u;
    uint32_t newSize = uiSize + size;
    CheckBuffer(newSize);
    uint32_t position = uiSize;
    uiSize = newSize;
    ObjectPtr result;
    result.pStack = this;
    result.uiPosition = position;
    new (pBuffer + position) CombatBehaviorContextHide();
    return result;
}

class CombatBehaviorThread
{
public:
    CombatBehaviorStack Stack;      // 0x00
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual ~CombatBehaviorTreeCreateContextNodeBase();
    char pad08[0x20];
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;
protected:
    void EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr) const;
};

// src: PC_PDB_2019 0x141148f80
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextHide>::Enter(CombatBehaviorThread* apThread) const
{
    CombatBehaviorStack::ObjectPtr pcontextPtr = apThread->Stack.Allocate<CombatBehaviorContextHide>();
    EnterContext(apThread, pcontextPtr);
}
}   // namespace f4m_141148f80
