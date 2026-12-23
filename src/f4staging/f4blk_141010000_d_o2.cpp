// src/f4staging/f4blk_141010000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x14101d000
namespace f4m_14101d000 {
void* FUN_141b0efd0(void* pool, size_t size, size_t alignment, int flags);
void FUN_141b0f450(void* pool, void* flag);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern long DAT_145c08e70;

struct ZeroWord {
    ZeroWord()
    {
        value = 0;
    }
    uint16_t value;
};

struct ZeroDword {
    ZeroDword()
    {
        value = 0;
    }
    uint32_t value;
};

class NiRefObject {
public:
    NiRefObject()
    {
        refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }

    virtual void Slot0();

    uint32_t refCount;
};

class CombatCoverLocation : public NiRefObject {
public:
    CombatCoverLocation()
    {
    }

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, 0);
    }

    virtual void Slot1();

    char unknown10[0x5e];
    ZeroWord unknown6E;
    char unknown70[0x34];
    ZeroDword unknownA4;
    uint32_t unknownA8;
    ZeroDword unknownAC;
    char unknownB0[0x10];
};

// Creates an empty cover location from the pool, or returns null when the allocation fails.
CombatCoverLocation* FUN_14101d000()
{
    return new CombatCoverLocation;
}
}   // namespace f4m_14101d000

// @f4 0x14101d080
namespace f4m_14101d080 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCoverSearch;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_14100a900(void* memory);  // CombatCoverSearch's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatCoverSearch on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatCoverSearch, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x178, 0, false);
    if (memory) {
        return FUN_14100a900(memory);
    }
    return 0;
}
}   // namespace f4m_14101d080

// @f4 0x14101d170
namespace f4m_14101d170 {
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

// The cover a combat search found.  src: RTTI (vtable name); layout src: reasoned
class CombatCoverSearchResult : public CombatObjectBase {
public:
    CombatCoverSearchResult()
    {
    }
    ~CombatCoverSearchResult();

    NiPointer<void> cover;
    NiPointer<void> location;
};

// Allocates and constructs a new CombatCoverSearchResult.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatCoverSearchResult, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x20, 0, false);  // sizeof(CombatCoverSearchResult)
    return memory ? new (memory) CombatCoverSearchResult : 0;
}
}   // namespace f4m_14101d170

// @f4 0x14101d1f0
namespace f4m_14101d1f0 {
struct MemoryManager;
struct CombatPath;
struct CoverLocation;
struct CoverReservation;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern long DAT_145c08e70;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject();

    NiRefObject() throw() : referenceCount(0)
    {
        _InterlockedIncrement(&DAT_145c08e70);
    }

private:
    long referenceCount;
};

class CombatPathController : public NiRefObject
{
protected:
    CombatPathController() throw() : activePath(0) {}

private:
    CombatPath* activePath;
};

template <class Object>
struct Reference
{
    Object* pointer;
    Reference() throw() : pointer(0) {}
};

class CombatEnterCoverPathController : public CombatPathController
{
public:
    CombatEnterCoverPathController() throw() {}

private:
    Reference<CoverLocation> cover;
    Reference<CombatPath> approach;
    Reference<CoverReservation> reservation;
    float targetPosition[3];
    uint32_t pathFlags;
};

CombatEnterCoverPathController* FUN_14101d1f0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(CombatEnterCoverPathController), 0, false);
    return memory ? new (memory) CombatEnterCoverPathController() : 0;
}
}   // namespace f4m_14101d1f0

// @f4 0x14101d310
namespace f4m_14101d310 {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyFindCover;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* FUN_141015210(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x14101d310
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& solution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return FUN_141015210(this, solution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>(this, solution);
}
}   // namespace f4m_14101d310

// @f4 0x14101d330
namespace f4m_14101d330 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>
extern char DAT_142d5b378;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_14101d330
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_14101d330
{
    void* vtbl;
    Owner_FUN_14101d330* owner;
};

struct Search_FUN_14101d330
{
    void* vtbl;
};

void FUN_141018430(void* memory, PathBuilder_FUN_14101d330* builder, Owner_FUN_14101d330** owner);
Search_FUN_14101d330* FUN_1410184f0(void* memory, PathBuilder_FUN_14101d330* builder, Owner_FUN_14101d330** owner);

Search_FUN_14101d330* FUN_14101d330(PathBuilder_FUN_14101d330* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1f8, 0, false);
            if (memory)
                return FUN_1410184f0(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_14101d330* search = (Search_FUN_14101d330*)FUN_141b0efd0(&DAT_1438cc980, 0x200, 0, false);
            if (search)
            {
                FUN_141018430(search, self, &self->owner);
                search->vtbl = &DAT_142d5b378;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_14101d330

// @f4 0x14101db50
namespace f4m_14101db50 {
// The intrusively reference-counted object being copied.  src: reasoned name
class RefObject
{
public:
    virtual void Unknown00();   // +0x00
    virtual void DeleteThis();  // +0x08

    long m_iRefCount;           // +0x08

    void AddRef()
    {
        _InterlockedIncrement(&m_iRefCount);
    }
};

// Copies a reference-counted pointer into the destination slot.
// src: reasoned name
void FUN_14101db50(void* unused, RefObject** ppDest, RefObject** ppSource)
{
    if (ppDest != NULL)
    {
        *ppDest = *ppSource;

        RefObject* pObject = *ppSource;
        if (pObject != NULL)
            pObject->AddRef();

        *ppDest = pObject;
    }
}
}   // namespace f4m_14101db50

// @f4 0x14101db70
namespace f4m_14101db70 {
void FUN_14101db70(void *, void **value)
{
    if (value)
        *value = 0;
}
}   // namespace f4m_14101db70

// @f4 0x14101db80
namespace f4m_14101db80 {
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];
extern "C" void __fastcall FUN_141b0f450(void* mgr, uint32_t* flag);
extern "C" void* __fastcall FUN_141b0efd0(void* mgr, size_t sz, uint32_t align, bool b);

struct _14101db80_Ref {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t refCount;
};

extern "C" _14101db80_Ref* __fastcall FUN_1410187c0(void* mem, void* a, void* b);

struct _14101db80_Ptr {
    _14101db80_Ref* p;
    void operator=(_14101db80_Ref* rhs) {
        _14101db80_Ref* old = p;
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

struct _14101db80_Obj {
    _14101db80_Ptr ptr;
    uint8_t pad8[0x10];
    uint8_t end40[8];

    // src: reasoned name
    _14101db80_Ref* __fastcall InitPtr();
};

_14101db80_Ref* __fastcall _14101db80_Obj::InitPtr() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 0x190, 0, false);
    _14101db80_Ref* res = mem ? FUN_1410187c0(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace f4m_14101db80

// @f4 0x14101dc10
namespace f4m_14101dc10 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_14101db80(void*);

void FUN_14101dc10(Object* apArg1)
{
    FUN_14101db80(&apArg1->md0);
}
}   // namespace f4m_14101dc10

// @f4 0x14101dc20
namespace f4m_14101dc20 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_14101db80(void*);

void FUN_14101dc20(Object* apArg1)
{
    FUN_14101db80(&apArg1->m98);
}
}   // namespace f4m_14101dc20

// @f4 0x14101dc30
namespace f4m_14101dc30 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_14101db80(void*);

void FUN_14101dc30(Object* apArg1)
{
    FUN_14101db80(&apArg1->m78);
}
}   // namespace f4m_14101dc30

// @f4 0x14101dc40
namespace f4m_14101dc40 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_14101db80(void*);

void FUN_14101dc40(Object* apArg1)
{
    FUN_14101db80(&apArg1->m40);
}
}   // namespace f4m_14101dc40

// @f4 0x14101dc50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14101dc50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14101dc50(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14101dc50
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dc70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14101dc70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14101dc70(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14101dc70
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dc90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14101dc90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14101dc90(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14101dc90
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dcb0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14101dcb0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14101dcb0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14101dcb0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dcd0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_14101dcd0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_14101dcd0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_14101dcd0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14101dcf0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14101dcf0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14101dcf0(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14101dcf0
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dd10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14101dd10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14101dd10(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14101dd10
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dd30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14101dd30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14101dd30(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14101dd30
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dd50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14101dd50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14101dd50(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14101dd50
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dd70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14101dd70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14101dd70(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14101dd70
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101dd90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14101dd90 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14101dd90(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14101dd90
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14101ddb0
namespace f4m_14101ddb0 {
// The object's table: the second slot destroys it.
// src: reasoned name
struct RefVTable {
    void* unknown00;
    void (*Destroy)(void* self);  // 0x08
};

// A reference-counted object: its table, a pad and the count at 0x08.
// src: reasoned name
struct RefObject {
    RefVTable* vtable;      // 0x00
    volatile long refCount; // 0x08
};

// Drops the reference held by the slot and destroys the object when it was the
// last one.
// src: reasoned name
void RefSlot_Release(void* unused, RefObject** slot)
{
    RefObject* object = *slot;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
        object->vtable->Destroy(object);
}
}   // namespace f4m_14101ddb0

// @f4 0x14101ddd0
namespace f4m_14101ddd0 {
// Does nothing (an empty override or callback).
void FUN_14101ddd0()
{
}
}   // namespace f4m_14101ddd0

// @f4 0x14101dde0
namespace f4m_14101dde0 {
// Does nothing (an empty override or callback).
void FUN_14101dde0()
{
}
}   // namespace f4m_14101dde0

// @f4 0x14101ddf0
namespace f4m_14101ddf0 {
// Does nothing (an empty override or callback).
void FUN_14101ddf0()
{
}
}   // namespace f4m_14101ddf0

// @f4 0x14101de00
namespace f4m_14101de00 {
// Does nothing (an empty override or callback).
void FUN_14101de00()
{
}
}   // namespace f4m_14101de00

// @f4 0x14101de10
namespace f4m_14101de10 {
// Does nothing (an empty override or callback).
void FUN_14101de10()
{
}
}   // namespace f4m_14101de10

// @f4 0x14101de20
namespace f4m_14101de20 {
class PinnedArrayAllocator;
void FUN_14100ade0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_14101de20();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_14101de20()
{
    FUN_14100ade0(allocator);
}
}   // namespace f4m_14101de20

// @f4 0x14101de30
namespace f4m_14101de30 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void FUN_14101de30(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_14101de30

// @f4 0x14101de60
namespace f4m_14101de60 {
// Interface whose eleventh virtual slot reports whether an operation succeeded.
struct OperationResult {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual bool tryOperation(void* owner) = 0;
};

struct OperationOwner {
    uint8_t reserved0[0x170];
    OperationResult* operation;
    uint8_t reserved1[0x50];
    uint32_t state;
};

// Runs the owner's operation and records a failed result as state 2.
void FUN_14101de60(OperationOwner* owner) {
    if (!owner->operation->tryOperation(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_14101de60

// @f4 0x14101dea0
namespace f4m_14101dea0 {
struct Object;

struct Object
{
	char pad00[0x170];
	unsigned __int64 u170;
};

void FUN_1411edae0();
void FUN_14100ade0(unsigned __int64);

void FUN_14101dea0(Object* apThis)
{
	FUN_1411edae0();
	FUN_14100ade0(apThis->u170);
}
}   // namespace f4m_14101dea0

// @f4 0x14101df10
namespace f4m_14101df10 {
void FUN_141016050();

void FUN_14101df10(void)
{
    FUN_141016050();
    return;
}
}   // namespace f4m_14101df10

// @f4 0x14101df20
namespace f4m_14101df20 {
struct Point3
{
    float x, y, z;

    Point3 operator-(const Point3& origin) const
    {
        const Point3 offset = { x - origin.x, y - origin.y, z - origin.z };
        return offset;
    }

    float Dot(const Point3& direction) const
    {
        return x * direction.x + y * direction.y + z * direction.z;
    }
};

struct Projection
{
    Point3 endpoints[2];
    Point3 origin;
    Point3 bounds[2];
    Point3 direction;
    float length;
};

float FUN_14101df20(const Projection* projection, const Point3& position)
{
    const Point3 offset = position - projection->origin;
    const float distance = offset.Dot(projection->direction);
    float clamped = projection->length;
    if (!(distance > clamped))
    {
        clamped = 0.0f;
        if (distance >= clamped)
            clamped = distance;
    }
    return clamped;
}
}   // namespace f4m_14101df20

// @f4 0x14101df70
namespace f4m_14101df70 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t DAT_145ad7524;
extern uint32_t DAT_145ad7520;
extern uint32_t DAT_145ad74dc;
extern uint32_t DAT_145ad74d8;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId_14101df70()
{
    if (!(DAT_145ad7524 & 1)) {
        DAT_145ad7524 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(DAT_145ad74dc & 1)) {
            DAT_145ad74dc |= 1;
            goalHash = 0;
            FUN_141b10470(&goalHash, "CombatPathingGoalPolicyFindCover", 0, 0);
            DAT_145ad74d8 = goalHash;
        }
        uint32_t goalPolicy = DAT_145ad74d8;
        if (!(DAT_145a5ce5c & 1)) {
            DAT_145a5ce5c |= 1;
            searchHash = 0;
            FUN_141b10470(&searchHash, "CombatPathingSearchPolicyStandard", 0, 0);
            DAT_145a5ce58 = searchHash;
        }
        uint32_t searchPolicy = DAT_145a5ce58;
        DAT_145ad7520 = FUN_14108a550("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return DAT_145ad7520;
}
}   // namespace f4m_14101df70
