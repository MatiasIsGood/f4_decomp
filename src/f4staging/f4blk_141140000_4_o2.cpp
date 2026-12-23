// src/f4staging/f4blk_141140000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x141144010
namespace f4m_141144010 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone). Empty, and defined by another function of this unit (0x14114b540): only its
// name is needed here, so the empty last base and its copy (no code) are left out of CombatPathT below.
class CombatPathDestinationNone;

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request) {}
};

// src: RTTI (constructor of the CombatPathT whose vtable it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_141144010

// @f4 0x1411440b0
namespace f4m_1411440b0 {
// src: RTTI (CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>). Constructor: the path base, then the request
// part's fields (no target, position from the global default point, flags 0/1), then the final vtable.

struct NiPoint3
{
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;   // default point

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

    char unk08[0x98 - 0x08];
};

class CombatPathingGoalPolicyFlee;
class CombatPathingSearchPolicyStandard;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric()
        : target(0), targetObject(0), position(DAT_145c08da0), unk1c(0), unk20(0), unk28(0), flagA(0), flagB(1),
          done(false) {}

    void* target;          // +00
    void* targetObject;    // +08
    NiPoint3 position;     // +10
    uint32_t unk1c;        // +1c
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
    CombatPathT() {}
    virtual ~CombatPathT();
};

template CombatPathT<CombatSharedPathT<CombatPath>,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>,
                     CombatPathDestinationNone>::CombatPathT();
}   // namespace f4m_1411440b0

// @f4 0x141144140
namespace f4m_141144140 {
uint64_t FUN_1408ab4a0(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142d5af78[];

uint64_t FUN_141144140(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    FUN_1408ab4a0(arg1, arg2, arg5);
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = value261;
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value331 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value331)->value);
    }
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = value451;
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = value561;
    const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    if (!(value671 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value671)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = value671;
    const uint64_t value871 = *reinterpret_cast<const uint64_t*>(arg3 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1 + 0x90) = value871;
    const uint64_t value981 = *reinterpret_cast<const uint64_t*>(arg3 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = value981;
    const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(arg3 + 0x28);
    *reinterpret_cast<uint64_t*>(arg1 + 0xa0) = value1091;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d5af78);
    return arg1;
}
}   // namespace f4m_141144140

// @f4 0x1411441d0
namespace f4m_1411441d0 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone). Empty, and defined by another function of this unit (0x14114b540): only its
// name is needed here, so the empty last base and its copy (no code) are left out of CombatPathT below.
class CombatPathDestinationNone;

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request) {}
};

// src: RTTI (constructor of the CombatPathT whose vtable it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_1411441d0

// @f4 0x141144270
namespace f4m_141144270 {
// src: RTTI (CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>). Constructor: the covered-path base, then the
// request part's fields (no target, position from the global default point, flags 0/1), then the final vtable.

struct NiPoint3
{
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;   // default point

class CombatCoveredPath;
void FUN_1408ab420(CombatCoveredPath* path) throw();   // CombatCoveredPath()

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath
{
public:
    CombatCoveredPath() { FUN_1408ab420(this); }
    virtual ~CombatCoveredPath();

    char unk08[0x78 - 0x08];
};

class CombatPathingGoalPolicyFlee;
class CombatPathingSearchPolicyStandard;

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric()
        : target(0), targetObject(0), position(DAT_145c08da0), unk94(0), unk98(0), unka0(0), flagA(0), flagB(1),
          done(false) {}

    void* target;          // 78
    void* targetObject;    // 80
    NiPoint3 position;     // 88
    uint32_t unk94;        // 94
    void* unk98;           // 98
    void* unka0;           // a0
    uint16_t flagA;        // a8
    uint16_t flagB;        // aa
    bool done;             // ac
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
    CombatPathT() {}
    virtual ~CombatPathT();
};

template CombatPathT<CombatCoveredPath,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>,
                     CombatPathDestinationNone>::CombatPathT();
}   // namespace f4m_141144270

// @f4 0x141144300
namespace f4m_141144300 {
// A reference-counted object.  src: reasoned name
struct RefCounted {
    virtual void slot0();
    virtual void Release();
    int32_t refCount;      // +0x08
};

// The source state copied from.  src: reasoned name
struct SourceState {
    RefCounted* p00;       // +0x00
    void* f08;             // +0x08
    RefCounted* p10;       // +0x10
    void* f18;             // +0x18
    void* f20;             // +0x20
    void* f28;             // +0x28
};

// The combat path object.  src: reasoned name
struct CombatPath {
    void* vtable;          // +0x00
    char pad08[0x38];
    RefCounted* p40;       // +0x40
    void* f48;             // +0x48
    RefCounted* p50;       // +0x50
    void* f58;             // +0x58
    void* f60;             // +0x60
    void* f68;             // +0x68
};

// The path's vtable.  src: RTTI
extern "C" char DAT_142d5ae78[];

extern "C" void FUN_1411d8e50(CombatPath* self, void* arg2, void* arg5, void* arg4);

// Copy-constructs the path state from the source.  src: RTTI
CombatPath* FUN_141144300(CombatPath* self, void* arg2, const SourceState* source, void* arg4, void* arg5)
{
    FUN_1411d8e50(self, arg2, arg5, arg4);

    self->p40 = source->p00;
    if (source->p00 != NULL)
        _InterlockedIncrement((long*)&source->p00->refCount);

    self->f48 = source->f08;

    self->p50 = source->p10;
    RefCounted* pointer = source->p10;
    if (pointer != NULL)
        _InterlockedIncrement((long*)&pointer->refCount);
    self->p50 = pointer;

    self->f58 = source->f18;
    self->f60 = source->f20;
    self->f68 = source->f28;

    self->vtable = DAT_142d5ae78;

    return self;
}
}   // namespace f4m_141144300

// @f4 0x141144380
namespace f4m_141144380 {
void FUN_1411d8e50(void* path, void* a, void* b) throw();
void FUN_1408ab4a0(void* path, void* a, void* b) throw();
void FUN_140860220(void* path, void* a, void* b) throw();
void FUN_140860350(void* path, void* a, void* b) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { FUN_1411d8e50(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { FUN_1408ab4a0(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { FUN_140860350(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { FUN_140860220(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// A reference-counted object held by a combat path request.  src: reasoned
class CombatPathRefCounted {
public:
    virtual ~CombatPathRefCounted();
    volatile long refCount;
};

// Smart pointer of a request: the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathSmartPointer {
    CombatPathSmartPointer(const CombatPathSmartPointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathRefCounted* object;
};

// src: RTTI (CombatPathingGoalPolicyFlee)
class CombatPathingGoalPolicyFlee {
public:
    void* owner;
    float x;
    float y;
    float z;
    float distance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), distance(other.distance) {}
};

// src: RTTI (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard {
public:
    void* a;
    void* b;
    void* c;
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone). Empty, and defined by another function of this unit (0x14114b540): only its
// name is needed here, so the empty last base and its copy (no code) are left out of CombatPathT below.
class CombatPathDestinationNone;

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request {
public:
    virtual ~CombatPathT();
    CombatPathT(void* a, const Request* request, const Destination* destination, void* b)
        : Path(a, b), Request(*request) {}
};

// src: RTTI (constructor of the CombatPathT whose vtable it stores)
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace f4m_141144380

// @f4 0x1411444a0
namespace f4m_1411444a0 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	void** pVtable;
	char pad08[0x160];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned int u17c;
	unsigned __int64 u180;
	unsigned __int64 u188;
	unsigned __int64 u190;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
};

struct Arg2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern void* DAT_142d6e668[];
void FUN_1411ed6e0();

Object* FUN_1411444a0(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	FUN_1411ed6e0();
	apThis->pVtable = DAT_142d6e668;
	apThis->u168 = apArg1->u0;
	apThis->u170 = apArg1->u8;
	apThis->u174 = apArg1->uc;
	apThis->u178 = apArg1->u10;
	apThis->u17c = apArg1->u14;
	apThis->u180 = apArg2->u0;
	apThis->u188 = apArg2->u8;
	apThis->u190 = apArg2->u10;
	return apThis;
}
}   // namespace f4m_1411444a0

// @f4 0x141144530
namespace f4m_141144530 {
extern "C" void FUN_1411ed6e0(void* self);
extern uint8_t DAT_142d6e668[];
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

struct Req { void* vptr; char pad[0x160]; uint64_t f168; float f[3]; uint32_t f17c; uint64_t f180,f188; uint32_t f190; uint8_t f194; };
Req* FUN_1410ff3b0(Req* self)
{
    FUN_1411ed6e0(self);
    self->vptr = (void*)DAT_142d6e668;
    uint64_t z = 0;
    self->f168 = z;
    self->f[0] = DAT_145c08da0;
    self->f[1] = DAT_145c08da4;
    self->f[2] = DAT_145c08da8;
    self->f17c = (uint32_t)z;
    self->f180 = z;
    self->f188 = z;
    self->f194 = (uint8_t)z;
    self->f190 = 0x10000;
    return self;
}
}   // namespace f4m_141144530

// @f4 0x1411445b0
namespace f4m_1411445b0 {
struct _DescItem_1411445b0 {
    void** vtbl;
    uint64_t f08;
    uint32_t offset;
    void InitField(void* target) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[3])(this, target);
    }
};

struct _DescList_1411445b0 {
    _DescItem_1411445b0** items;
    uint64_t unk08;
    uint32_t count;
    uint32_t unk14;
    uint32_t allocSize;
};

extern "C" _DescList_1411445b0* FUN_14114d0e0();

struct _Obj_1411445b0 {
    uint8_t unk00[0x4];
    uint8_t dataBlock[1];

    // Clears the dynamic field storage block and initializes each registered field.
    // src: reasoned name
    _Obj_1411445b0* InitFields_1411445b0();
};

_Obj_1411445b0* _Obj_1411445b0::InitFields_1411445b0() {
    _DescList_1411445b0* desc = FUN_14114d0e0();
    if (desc->count) {
        memset(dataBlock, 0, desc->allocSize);
        for (uint32_t i = 0; i < desc->count; ++i) {
            _DescItem_1411445b0* item = desc->items[i];
            item->InitField((uint8_t*)this + item->offset);
        }
    }
    return this;
}
}   // namespace f4m_1411445b0

// @f4 0x141144630
namespace f4m_141144630 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_141144630(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141144630

// @f4 0x141144650
namespace f4m_141144650 {
void FUN_1411445b0(void* apThis);

void* FUN_141144650(void* apThis)
{
	FUN_1411445b0(apThis);
	return apThis;
}
}   // namespace f4m_141144650

// @f4 0x141144670
namespace f4m_141144670 {
class TESWorldSpace;

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO

class BGSWorldLocation
{
public:
    BGSWorldLocation() : Location(DAT_145c08da0), pWorldSpace(0) {}

    NiPoint3 Location;              // 0x00
    TESWorldSpace* pWorldSpace;     // 0x10
};

class CombatBehaviorContextBase
{
};

template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase : public Base
{
};

template <class T>
class CombatStaticBlackboard : public T
{
public:
    CombatStaticBlackboard();
};

class CombatBehaviorContextFlee : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee, CombatBehaviorContextBase> >
{
};

class CombatBehaviorContextHide : public CombatBehaviorContextFlee
{
public:
    CombatBehaviorContextHide();

    BGSWorldLocation UnreachableTargetWorldLoc;     // 0x00
    float fUnreachableTargetDistance;               // 0x18
};

// src: PC_PDB_2019 0x141144670
CombatBehaviorContextHide::CombatBehaviorContextHide() : fUnreachableTargetDistance(0.0f)
{
}
}   // namespace f4m_141144670

// @f4 0x141144790
namespace f4m_141144790 {
void FUN_14116e6a0(void* apThis);

void* FUN_141144790(void* apThis)
{
	FUN_14116e6a0(apThis);
	return apThis;
}
}   // namespace f4m_141144790

// @f4 0x1411447b0
namespace f4m_1411447b0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlee {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeFlee (src: RTTI)
extern const void* const DAT_142d6e098[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "Flee": constructor of CombatBehaviorTreeFlee
CombatBehaviorTreeFlee* ConstructCombatBehaviorTreeFlee(CombatBehaviorTreeFlee* tree)
{
    FUN_1410c9500(tree, "Flee");
    tree->vtable = DAT_142d6e098;
    return tree;
}
}   // namespace f4m_1411447b0

// @f4 0x1411447e0
namespace f4m_1411447e0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeHide {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeHide (src: RTTI)
extern const void* const DAT_142d6e5b0[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "Hide": constructor of CombatBehaviorTreeHide
CombatBehaviorTreeHide* ConstructCombatBehaviorTreeHide(CombatBehaviorTreeHide* tree)
{
    FUN_1410c9500(tree, "Hide");
    tree->vtable = DAT_142d6e5b0;
    return tree;
}
}   // namespace f4m_1411447e0

// @f4 0x141144b20
namespace f4m_141144b20 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_14114d0e0(void* object);

void FUN_141144b20(void* object) {
    PointerArray* children = FUN_14114d0e0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141144b20

// @f4 0x141144b80
namespace f4m_141144b80 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_14114d0e0(void* object);

void FUN_141144b80(void* object) {
    PointerArray* children = FUN_14114d0e0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141144b80

// @f4 0x141144e20
namespace f4m_141144e20 {
struct Object141144e20 {
    char pad00[0x80];
    char member[8];  // 80

    void FUN_141144e20();
};
// Destructor of the member at +0x80.
void FUN_140863bd0(void* member);
// Base class destructor.
void FUN_1411e36f0(Object141144e20* object);

// Destructor: destroy the member at +0x80, then the base.
void Object141144e20::FUN_141144e20()
{
    FUN_140863bd0(member);
    FUN_1411e36f0(this);
}
}   // namespace f4m_141144e20

// @f4 0x141144e80
namespace f4m_141144e80 {
extern "C" void* DAT_142d6ea08;
extern "C" void FUN_1411d9840(void* self);
extern "C" void FUN_140862cd0(void* self);

struct RefCounted_141144e80 {
    void* vtable;
    volatile long refCount;
};

struct Cls_141144e80 {
    void* vtable;
    uint8_t unk08[0x0c];
    uint32_t unk14;
    uint8_t unk18[0xb8];
    RefCounted_141144e80* unkD0;
};

extern "C" void FUN_141144e80(Cls_141144e80* self)
{
    self->vtable = &DAT_142d6ea08;
    uint32_t v = self->unk14 - 1;
    if (v <= 3) {
        FUN_1411d9840(self);
    }
    RefCounted_141144e80* p = self->unkD0;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p, 1);
        }
    }
    FUN_140862cd0(self);
}
}   // namespace f4m_141144e80

// @f4 0x141144ed0
namespace f4m_141144ed0 {
// DestroyFleeCombatPath: destructor of the fleeing-goal shared combat path.
// The vftable installed here is CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestGeneric<Flee, Standard>, CombatPathDestinationNone>.
// src: RTTI (vftable named in the executable's symbol map at 0x142d6e908); name is a reasoned description of that type.
extern "C" {
    extern void* DAT_142d6e908;
    void FUN_1411d9840(void* self);
    void FUN_140862e70(void* self);
}

struct PathRefCounted {
    void (**vtable)(PathRefCounted* self, uint32_t flags); // +0x00
    volatile long refCount;                                // +0x08
};

struct FleeCombatPath {
    void* vftable;                    // +0x00
    uint8_t pad08[0x0c];              // +0x08 .. 0x14
    uint32_t pathState;               // +0x14
    uint8_t pad18[0x80];              // +0x18 .. 0x98
    PathRefCounted* sharedPath;       // +0x98
};

void DestroyFleeCombatPath(FleeCombatPath* self)
{
    self->vftable = &DAT_142d6e908;
    uint32_t state = self->pathState;
    if ((uint32_t)(state - 1) <= 3)
        FUN_1411d9840(self);

    PathRefCounted* shared = self->sharedPath;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        shared->vtable[0](shared, 1);

    FUN_140862e70(self);
}
}   // namespace f4m_141144ed0

// @f4 0x141144f20
namespace f4m_141144f20 {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const DAT_142d6e808[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);  // scalar deleting destructor
    volatile long refCount;  // 08
};

struct CombatPath {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t state;              // 14
    char pad18[0x60];
    RefCountedObject* request;   // 78

    void FUN_141144f20();
};
// Stop the path while it is pending or running.
void FUN_1411d9840(CombatPath* path);
// Base class destructor.
void FUN_1408ab4f0(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::FUN_141144f20()
{
    vftable = DAT_142d6e808;
    if (state >= 1 && state <= 4)
    {
        FUN_1411d9840(this);
    }
    RefCountedObject* object = request;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
    {
        object->DeleteThis(1);
    }
    FUN_1408ab4f0(this);
}
}   // namespace f4m_141144f20

// @f4 0x141144f70
namespace f4m_141144f70 {
extern char DAT_142d6e708;

void FUN_1411d9840(void* object);
void* FUN_1411d8ee0(void* object);

struct ReferenceCounted {
    virtual ~ReferenceCounted();
    long refCount;
};

struct ObjectWithShared {
    void* vtable;
    uint64_t field_08;
    uint32_t field_10;
    int32_t state;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    ReferenceCounted* shared;
};

// Restores the vtable, releases the state owned by the path, then runs the base destructor.
void* FUN_141144f70(ObjectWithShared* object)
{
    object->vtable = &DAT_142d6e708;

    if (object->state >= 1 && object->state <= 4)
    {
        FUN_1411d9840(object);
    }

    ReferenceCounted* shared = object->shared;
    if (shared)
    {
        if (_InterlockedDecrement(&shared->refCount) == 0)
        {
            delete shared;
        }
    }

    return FUN_1411d8ee0(object);
}
}   // namespace f4m_141144f70

// @f4 0x141144fd0
namespace f4m_141144fd0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_14114d0e0(void* object);

void FUN_141144fd0(void* object) {
    PointerArray* children = FUN_14114d0e0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141144fd0
