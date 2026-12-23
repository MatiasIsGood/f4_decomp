// src/f4staging/f4blk_141200000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <float.h>

// @f4 0x14120d060
namespace f4m_14120d060 {
extern "C" long DAT_145c08e70;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 DAT_145c08da0;
extern "C" float DAT_142d79a04;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatPathRequestLanding {
public:
    CombatPathRequestLanding();
    char data[0x18];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(DAT_142d79a04) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(DAT_145c08da0), radius(DAT_142d79a04) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120d060
template <>
CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace f4m_14120d060

// @f4 0x14120d360
namespace f4m_14120d360 {
extern "C" long DAT_145c08e70;

struct NiPoint3 { float x, y, z; NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" NiPoint3 DAT_145c08da0;
extern "C" float DAT_142d79a04;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    volatile long m_uiRefCount;
};

struct Range2_ { float lo; float hi; Range2_() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };

struct Range2_b { float lo; float hi; Range2_b() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {} };
struct Zero_ { int v; Zero_() : v(0) {} };
class CombatPath : public NiRefObject {
public:
    CombatPath() : field30(0) { f28 = -3.402823466e+38f; f2c = -3.402823466e+38f; field38 = 0; }
    virtual ~CombatPath();
    Zero_ field10; char pad14[0x0C]; Range2_b r20; float f28; float f2c; void* field30; int field38;
};

class CombatPathRequestOrbit {
public:
    CombatPathRequestOrbit();
    char data[0x10];
};

struct NullPtr_ { void* p; NullPtr_() : p(0) {} };
struct Radius_ { float r; Radius_() : r(DAT_142d79a04) {} };
class CombatPathDestinationLocation {
public:
    CombatPathDestinationLocation() : location(DAT_145c08da0), radius(DAT_142d79a04) {}
    NiPoint3 location;
    NullPtr_ target;
    float radius;
};

template <class Base, class Request, class Destination>
class CombatPathT : public Base, public Request, public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x14120d360
template <>
CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::CombatPathT()
{
}
}   // namespace f4m_14120d360

// @f4 0x14120d9f0
namespace f4m_14120d9f0 {
extern long DAT_145c08e70;
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    unsigned int refCount;
};
class CombatObject : public NiRefObject {};
struct AITimer {
    AITimer() : fStartTime(-FLT_MAX),fTargetTime(-FLT_MAX) {}
    float fStartTime,fTargetTime;
};
template<class T> struct CombatFlagsT {
    CombatFlagsT() : bits(0) {}
    T bits;
};
class CombatPathController;
template<class T> struct CombatPointer {
    CombatPointer() : pointer(0) {}
    T* pointer;
};
struct ActorHandle { ActorHandle() : value(0) {} unsigned int value; };
class CombatPath : public CombatObject {
public:
    CombatPath() {}
    virtual ~CombatPath();
    ActorHandle hActor;
    int eState,eLastState,eSpeed;
    AITimer RetryTimer,WaitTimer;
    CombatPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};
class CombatPathRequestWeightedMultiGoal {
public:
    CombatPathRequestWeightedMultiGoal();
    unsigned char requestState[32];
};
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
class CombatPathDestinationLocations {
public:
    CombatPathDestinationLocations() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
template<class Path,class Request,class Destination> class CombatPathT : public Path,public Request,public Destination {
public:
    CombatPathT();
    virtual ~CombatPathT();
};
// src: PC_PDB_2019 0x14120d9f0
template<> CombatPathT<CombatPath,CombatPathRequestWeightedMultiGoal,CombatPathDestinationLocations>::CombatPathT() {}

}   // namespace f4m_14120d9f0

// @f4 0x14120de50
namespace f4m_14120de50 {
// Constructor of a destination reference list: copies the destination data (when a source is
// given), then the extra values, and starts the list part.

struct DestData {
    uint32_t a;       // +0x00
    uint32_t b;       // +0x04
    uint32_t c;       // +0x08
    uint32_t unk0c;
    uint64_t d;       // +0x10
    uint32_t e;       // +0x18
    uint32_t unk1c;
    DestData(const DestData* s) : a(s->a), b(s->b), c(s->c), d(s->d), e(s->e) {}
};

struct IdPair {
    uint32_t first;
    uint32_t second;
};

class SubList_FUN_141208820 {
public:
    SubList_FUN_141208820(const SubList_FUN_141208820& other);
    uint8_t unk[0x20];
};

class CombatPathDestinationRef : public DestData {
public:
    CombatPathDestinationRef(const CombatPathDestinationRef* src) : DestData(src), value(src->value), ids(src->ids) {}
    virtual ~CombatPathDestinationRef();
    uint32_t value;    // +0x28
    IdPair ids;        // +0x2c
    uint32_t unk34;
};

class CombatPathDestinationRefs : public CombatPathDestinationRef {
public:
    CombatPathDestinationRefs(const CombatPathDestinationRefs* src);
    virtual ~CombatPathDestinationRefs();
    SubList_FUN_141208820 list;  // +0x38
};

// src: RTTI (class names)
CombatPathDestinationRefs::CombatPathDestinationRefs(const CombatPathDestinationRefs* src)
    : CombatPathDestinationRef(src), list(src->list)
{
}
}   // namespace f4m_14120de50
