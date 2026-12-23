// src/f4staging/f4blk_1411c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include "MemoryManager.h"
#include <new>
#include <float.h>

// @f4 0x1411cf170
namespace f4m_1411cf170 {
// src: reasoned name

void* FUN_1411cef00(void*, void*);

void* FUN_1411cf170(char* rcx)
{
    return FUN_1411cef00(rcx + 208, rcx);
}
}   // namespace f4m_1411cf170

// @f4 0x1411cf180
namespace f4m_1411cf180 {
// src: reasoned name

void* FUN_1411cef00(void*, void*);

void* FUN_1411cf180(char* rcx)
{
    return FUN_1411cef00(rcx + 152, rcx);
}
}   // namespace f4m_1411cf180

// @f4 0x1411cf190
namespace f4m_1411cf190 {
// src: reasoned name

void* FUN_1411cef00(void*, void*);

void* FUN_1411cf190(char* rcx)
{
    return FUN_1411cef00(rcx + 120, rcx);
}
}   // namespace f4m_1411cf190

// @f4 0x1411cf1a0
namespace f4m_1411cf1a0 {
void FUN_1411cef00(void *adjusted, void *original);

void FUN_1411cf1a0(void *object) {
  FUN_1411cef00(static_cast<char *>(object) + 0x40, object);
}
}   // namespace f4m_1411cf1a0

// @f4 0x1411cf1b0
namespace f4m_1411cf1b0 {
// FUN_1411cf1b0: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1411cf1b0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

struct SmallArray_1411cf1b0 {
    void FUN_1411cf1b0(bool a_freeMemory);

    SmallArrayAllocator_1411cf1b0 allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray_1411cf1b0::FUN_1411cf1b0(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1411cf1b0

// @f4 0x1411cf1f0
namespace f4m_1411cf1f0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_1411cf1f0(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Stand-in for CombatPathingRequest (src: RTTI); its constructor is FUN_1411ed6e0.
class CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequest_FUN_1411ed6e0() throw();
    virtual ~CombatPathingRequest_FUN_1411ed6e0();
    virtual void Unk08();
    virtual void CopyTo(CombatPathingRequest_FUN_1411ed6e0* other);

    void IncRef() { _InterlockedIncrement((long*)&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&refCount) == 0)
            delete this;
    }

    uint32_t refCount;              // 0x08
    char pad010[0x168 - 0x10];
};

// src: RTTI (class names)
class CombatPathingGoalPolicyFindFlankCover
{
public:
    CombatPathingGoalPolicyFindFlankCover() : a(0), b(0), c(0), d(0) {}

    void* a;                        // 0x168
    void* b;                        // 0x170
    char pad178[8];
    void* c;                        // 0x180
    void* d;                        // 0x188
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : flags(0x10000), flag(0) {}

    uint32_t flags;                 // 0x190
    uint8_t flag;                   // 0x194
};

// src: RTTI (vtable ??_7?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@6B@)
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequestGeneric() {}
    virtual ~CombatPathingRequestGeneric();

    static void* operator new(size_t size) { return Allocate_1411cf1f0(size); }

    GoalPolicy goalPolicy;          // 0x168
    SearchPolicy searchPolicy;      // 0x190
};

template <class T>
class SmartPointer_1411cf1f0
{
public:
    SmartPointer_1411cf1f0& operator=(T* const& object)
    {
        T* old = pointer;
        if (object != old)
        {
            if (object)
                object->IncRef();
            pointer = object;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    T* pointer;
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> FlankRequest;

// src: PC_PDB_2019 0x1411cf1f0
template <class Request>
class CombatPathRequest
{
public:
    Request* CloneRequest();

    SmartPointer_1411cf1f0<CombatPathingRequest_FUN_1411ed6e0> spRequest;
};

template <class Request>
Request* CombatPathRequest<Request>::CloneRequest()
{
    Request* clone = new Request();
    spRequest.pointer->CopyTo(clone);
    spRequest = clone;
    return (Request*)spRequest.pointer;
}

template FlankRequest* CombatPathRequest<FlankRequest>::CloneRequest();
}   // namespace f4m_1411cf1f0

// @f4 0x1411cf2f0
namespace f4m_1411cf2f0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1411cf1f0(void*);

void FUN_1411cf2f0(Object* apArg1)
{
    FUN_1411cf1f0(&apArg1->md0);
}
}   // namespace f4m_1411cf2f0

// @f4 0x1411cf300
namespace f4m_1411cf300 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1411cf1f0(void*);

void FUN_1411cf300(Object* apArg1)
{
    FUN_1411cf1f0(&apArg1->m98);
}
}   // namespace f4m_1411cf300

// @f4 0x1411cf310
namespace f4m_1411cf310 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1411cf1f0(void*);

void FUN_1411cf310(Object* apArg1)
{
    FUN_1411cf1f0(&apArg1->m78);
}
}   // namespace f4m_1411cf310

// @f4 0x1411cf320
namespace f4m_1411cf320 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1411cf1f0(void*);

void FUN_1411cf320(Object* apArg1)
{
    FUN_1411cf1f0(&apArg1->m40);
}
}   // namespace f4m_1411cf320

// @f4 0x1411cf330
namespace f4m_1411cf330 {
extern "C" void FUN_1411edc80(void* self, void* other);

struct Cls_1411cf330 {
    uint8_t unk00[0x168];
    void* unk168;
    void* unk170;
    uint32_t unk178;
    uint8_t unk17c[4];
    void* unk180;
    void* unk188;
    void* unk190;
};

struct RefCounted_1411cf330 {
    volatile long refCount;
};

extern "C" void FUN_1411cf330(Cls_1411cf330* self, Cls_1411cf330* other)
{
    FUN_1411edc80(self, other);
    void* rax = self->unk168;
    other->unk168 = rax;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* rcx = other->unk170;
    rax = self->unk170;
    if (rcx != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_1411cf330*>(reinterpret_cast<uint8_t*>(rax) + 8)->refCount);
        }
        other->unk170 = rax;
        if (rcx != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted_1411cf330*>(reinterpret_cast<uint8_t*>(rcx) + 8)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx);
            }
        }
    }
    other->unk178 = self->unk178;
    other->unk180 = self->unk180;
    other->unk188 = self->unk188;
    other->unk190 = self->unk190;
}
}   // namespace f4m_1411cf330

// @f4 0x1411cf470
namespace f4m_1411cf470 {
// src: RTTI. BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<
// CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>,
// CombatObjectBase>, virtual slot 1: creates the flank-cover path object (shared-path base, request fields cleared,
// flags 0/1).

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void FUN_141b0f450(MemoryManager* singleton, int* state);

class CombatObjectBase;
class CombatPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void FUN_1408603e0(CombatSharedPathT<CombatPath>* path) throw();   // CombatSharedPathT<CombatPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { FUN_1408603e0(this); }
    virtual ~CombatSharedPathT();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    char unk08[0x98 - 0x08];
};

class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric()
        : target(0), targetObject(0), unk20(0), unk28(0), flagA(0), flagB(1), done(false) {}

    void* target;          // +00
    void* targetObject;    // +08
    struct Cover { Cover() : p(0) {} void* p; } cover;   // +10
    char unk18[0x20 - 0x18];
    void* unk20;           // +20
    void* unk28;           // +28
    uint16_t flagA;        // +30
    uint16_t flagB;        // +32
    bool done;             // +34
};

// src: RTTI (CombatPathDestinationNone)
class CombatPathDestinationNone
{
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual ~CombatPathT();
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
    return (Base*)new Derived;
}

template class BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>,
                                             CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover,
                                                                      CombatPathingSearchPolicyStandard>,
                                             CombatPathDestinationNone>,
                                 CombatObjectBase>;
}   // namespace f4m_1411cf470

// @f4 0x1411cf510
namespace f4m_1411cf510 {
// Creates a CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<FindFlankCover,
// Standard>, DestinationNone> through its BSTDerivedCreator virtual slot 1.
// src: RTTI (BSTDerivedCreator for CoveredPath/FindFlankCover), virtual slot 1 (Create)

extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern void* DAT_142d78298;   // src: RTTI (CombatPathT FindFlankCover vtable)

extern "C" void FUN_141b0f450(void* allocator, void* state);
extern "C" void* FUN_141b0efd0(void* allocator, size_t bytes, uint32_t a3, uint32_t a4);
extern "C" void FUN_1408ab420(void* object);

struct CombatPathFlankCover {
    void* vtable;              // 0x00
    uint8_t reserved[0x70];    // 0x08
    uint64_t pathNodes;        // 0x78
    uint64_t pathPoints;       // 0x80
    uint64_t coveredData;      // 0x88
    uint64_t unused;           // 0x90
    uint64_t goalData;         // 0x98
    uint64_t searchData;       // 0xa0
    volatile uint32_t pathFlags;        // 0xa8
    uint8_t state;             // 0xac
};

void* CreateFindFlankCoverPath()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* allocated = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, 0);
    if (allocated) {
        FUN_1408ab420(allocated);
        CombatPathFlankCover* path = (CombatPathFlankCover*)allocated;
        path->pathNodes = 0;
        path->pathPoints = 0;
        path->coveredData = 0;
        path->goalData = 0;
        path->searchData = 0;
        path->state = 0;
        path->pathFlags = 0x10000;
        path->vtable = &DAT_142d78298;
        return path;
    }
    return nullptr;
}
}   // namespace f4m_1411cf510

// @f4 0x1411cf5b0
namespace f4m_1411cf5b0 {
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
class CombatPathController;
class CombatPath : public CombatObject {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    unsigned Flags;
public:
    CombatPath() : hActor(0), Flags(0) {}
};

class CombatPathingRequest;
class CombatPathingGoalPolicyFindFlankCover {
public:
    CombatPathingGoalPolicyFindFlankCover() : pRequest(0), pCover(0) {}
    CombatPathingRequest* pRequest;
    void* pCover;
    unsigned char flankState[8];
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
typedef CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> FlankCoverPath;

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
// src: PC_PDB_2019 0x1411cf5b0
CombatObjectBase* BSTDerivedCreator<FlankCoverPath, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(FlankCoverPath), 0, false);
    return new (storage) FlankCoverPath;
}
}   // namespace f4m_1411cf5b0

// @f4 0x1411cf6f0
namespace f4m_1411cf6f0 {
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

class CombatPathController : public CombatObject {
    NiPointer<NiRefObject> path;
};

class CombatChangePositionPathController : public CombatPathController {
    unsigned flags;
public:
    CombatChangePositionPathController() : flags(0) {}
    virtual ~CombatChangePositionPathController();
};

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
// src: PC_PDB_2019 0x1411cf6f0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatChangePositionPathController, CombatObjectBase>::Create() const;
}   // namespace f4m_1411cf6f0

// @f4 0x1411cf760
namespace f4m_1411cf760 {
// vftables (src: RTTI): NiRefObject and CombatFindCoverPathSpeedController.
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d77ae8[];
// NiRefObject::ms_uiObjects, the live object count.
extern long DAT_145c08e70;

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatFindCoverPathSpeedController.
struct MagicCasterScript1411cf760 {
    MagicCasterScript1411cf760()
    {
        refCount = 0;
        vftable = DAT_142c4cc38;
        _InterlockedIncrement(&DAT_145c08e70);
        target = NULL;
        vftable = DAT_142d77ae8;
    }

    const void* const* vftable;  // 00
    uint32_t refCount;           // 08
    char pad0c[4];
    void* target;                // 10
};

struct Creator1411cf760 {
    MagicCasterScript1411cf760* FUN_1411cf760();
};

// src: RTTI - BSTDerivedCreator<CombatFindCoverPathSpeedController, ...>, virtual function slot 1: a new controller.
MagicCasterScript1411cf760* Creator1411cf760::FUN_1411cf760()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(MagicCasterScript1411cf760), 0, false);
    return memory ? new (memory) MagicCasterScript1411cf760 : NULL;
}
}   // namespace f4m_1411cf760

// @f4 0x1411cf7d0
namespace f4m_1411cf7d0 {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyFindFlankCover;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* FUN_1411c6840(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x1411cf7d0
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& solution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return FUN_1411c6840(this, solution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>(this, solution);
}
}   // namespace f4m_1411cf7d0

// @f4 0x1411cf7f0
namespace f4m_1411cf7f0 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>
extern char DAT_142d79538;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1411cf7f0
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1411cf7f0
{
    void* vtbl;
    Owner_FUN_1411cf7f0* owner;
};

struct Search_FUN_1411cf7f0
{
    void* vtbl;
};

void FUN_1411ca420(void* memory, PathBuilder_FUN_1411cf7f0* builder, Owner_FUN_1411cf7f0** owner);
Search_FUN_1411cf7f0* FUN_1411ca4e0(void* memory, PathBuilder_FUN_1411cf7f0* builder, Owner_FUN_1411cf7f0** owner);

Search_FUN_1411cf7f0* FUN_1411cf7f0(PathBuilder_FUN_1411cf7f0* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x200, 0, false);
            if (memory)
                return FUN_1411ca4e0(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1411cf7f0* search = (Search_FUN_1411cf7f0*)FUN_141b0efd0(&DAT_1438cc980, 0x208, 0, false);
            if (search)
            {
                FUN_1411ca420(search, self, &self->owner);
                search->vtbl = &DAT_142d79538;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1411cf7f0
