// src/f4staging/f4blk_140860000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>

// @f4 0x140860030
namespace f4m_140860030 {
// Stand-in for CombatPathingRequest (src: RTTI); its constructor is FUN_1411ed6e0.
class CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequest_FUN_1411ed6e0() throw();
    virtual ~CombatPathingRequest_FUN_1411ed6e0();

    char pad008[0x168 - 0x8];
};

extern char DAT_14374dd40[];

class CombatPathingGoalPolicyCharge
{
public:
    CombatPathingGoalPolicyCharge() : target(0), first(0), second(0) {}

    void* target;               // 0x00
    char pad08[0x28 - 0x08];
    void* first;                // 0x28
    void* second;               // 0x30
};

#pragma pack(push, 4)
class CombatPathingSearchPolicyCharge
{
public:
    CombatPathingSearchPolicyCharge()
        : a(0), b(0), flags(0x10000), flag(0), c(0), d(0), tail(), g(0)
    {
    }

    void* a;                    // 0x00
    void* b;                    // 0x08
    uint32_t flags;             // 0x10
    uint8_t flag;               // 0x14
    void* c;                    // 0x18
    void* d;                    // 0x20
    char pad28[0x34 - 0x28];
    struct Tail
    {
        Tail() : e(0), f(0), table(DAT_14374dd40) {}
        uint64_t e;                 // 0x34
        uint32_t f;                 // 0x3c
        void* table;                // 0x40
    } tail;
    char pad48[0x50 - 0x48];
    void* g;                    // 0x50
};
#pragma pack(pop)

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest_FUN_1411ed6e0
{
public:
    CombatPathingRequestGeneric();
    virtual ~CombatPathingRequestGeneric();

    GoalPolicy goalPolicy;          // 0x168
    SearchPolicy searchPolicy;      // 0x1A0
};

template <>
CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CombatPathingRequestGeneric()
{
}
}   // namespace f4m_140860030

// @f4 0x1408600c0
namespace f4m_1408600c0 {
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
	unsigned int u180;
	unsigned int u184;
	unsigned int u188;
	char pad18c[0x4];
	unsigned __int64 u190;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
	unsigned __int64 u1a8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Arg2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

extern void* DAT_142d0a668[];
void FUN_1411ed6e0();

Object* FUN_1408600c0(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	FUN_1411ed6e0();
	apThis->pVtable = DAT_142d0a668;
	apThis->u168 = apArg1->u0;
	apThis->u170 = apArg1->u8;
	apThis->u174 = apArg1->uc;
	apThis->u178 = apArg1->u10;
	apThis->u17c = apArg1->u14;
	apThis->u180 = apArg1->u18;
	apThis->u184 = apArg1->u1c;
	apThis->u188 = apArg1->u20;
	apThis->u190 = apArg2->u0;
	apThis->u198 = apArg2->u8;
	apThis->u1a0 = apArg2->u10;
	apThis->u1a8 = apArg2->u18;
	return apThis;
}
}   // namespace f4m_1408600c0

// @f4 0x140860170
namespace f4m_140860170 {
struct Object
{
	void** pVtable;
	char pad08[0x160];
	volatile unsigned __int64 u168;
	char pad170[0x20];
	volatile unsigned __int64 u190;
	volatile unsigned __int64 u198;
	volatile unsigned int u1a0;
	volatile unsigned char u1a4;
	char pad1a5[0x3];
	volatile unsigned int u1a8;
};
extern void* DAT_142d0a668[];
void FUN_1411ed6e0(Object* apThis);

Object* FUN_140860170(Object* apThis)
{
	FUN_1411ed6e0(apThis);
	apThis->pVtable = DAT_142d0a668;
	apThis->u168 = 0;
	apThis->u190 = 0;
	apThis->u198 = 0;
	apThis->u1a4 = 0;
	apThis->u1a8 = 0;
	apThis->u1a0 = 0x10000;
	return apThis;
}
}   // namespace f4m_140860170

// @f4 0x140860220
namespace f4m_140860220 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_140860220 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_140860220() throw() {}
};

struct Wrap_140860220
{
    int64_t v;
};

struct Zeros_140860220
{
    Zeros_140860220() : f78(0), f80z(0), f88z(0), f90z(0), f98z(0) {}
    void* f78;
    void* f80z;
    void* f88z;
    void* f90z;
    void* f98z;
};

struct Range_140860220
{
    Range_140860220() : lo(0xff7fffff), hi(0xff7fffff) {}
    uint32_t lo;
    uint32_t hi;
};

struct Pair_140860220
{
    Pair_140860220() : p(0) {}
    union {
        void* p;
        struct { int a; int b; };
    };
};

class CombatCoveredPath
{
};

class CombatPathBase_FUN_1408ab4a0
{
public:
    CombatPathBase_FUN_1408ab4a0(void* a) throw();
    virtual void v0();
    char pad08[0x78 - 8];
};

template <class Path>
class CombatSharedPathT : public CombatPathBase_FUN_1408ab4a0
{
public:
    CombatSharedPathT(void* a, Wrap_140860220 c);
    virtual void v0();

    Zeros_140860220 z78;
    BSTArray_140860220<void*> array;  // 0xa0
    Pair_140860220 fb8;
    Range_140860220 rc0;
};

template <>
CombatSharedPathT<CombatCoveredPath>::CombatSharedPathT(void* a, Wrap_140860220 c)
    : CombatPathBase_FUN_1408ab4a0(a), z78(), fb8()
{
    fb8.b = (int)(c.v >> 32);
}
}   // namespace f4m_140860220

// @f4 0x1408602c0
namespace f4m_1408602c0 {
// The base constructor.  src: traced callee
extern "C" void FUN_1408ab420(void* self);
// The array constructors at +0xa0 and +0xb0.  src: traced callees
extern "C" void FUN_141b10fd0(void* pArray);
extern "C" void FUN_141b10d00(void* pArray);

// The derived vtable installed at +0x00.  src: RTTI
// (??_7?$CombatSharedPathT@VCombatCoveredPath@@@@6B@)
extern "C" char DAT_142d0a458[];

// The combat shared path.  src: RTTI (CombatSharedPathT<CombatCoveredPath>)
struct CombatSharedPath {
    void* m_pVtable;         // +0x00
    uint8_t m_pad08[0x70];   // +0x08
    void* m_pField78;        // +0x78
    void* m_pField80;        // +0x80
    void* m_pField88;        // +0x88
    void* m_pField90;        // +0x90
    void* m_pField98;        // +0x98
    uint8_t m_kArrayA0[0x10]; // +0xa0
    uint8_t m_kArrayB0[0x0c]; // +0xb0
    uint32_t m_uiBC;         // +0xbc
    float m_fC0;             // +0xc0
    float m_fC4;             // +0xc4
};

// Constructs the combat shared path.  src: RTTI
void* FUN_1408602c0(CombatSharedPath* self)
{
    FUN_1408ab420(self);

    int32_t iZero = 0;
    void** slot = &self->m_pVtable;
    *slot = DAT_142d0a458;
    self->m_pField78 = (void*)(intptr_t)iZero;
    self->m_pField80 = (void*)(intptr_t)iZero;
    self->m_pField88 = (void*)(intptr_t)iZero;
    self->m_pField90 = (void*)(intptr_t)iZero;
    self->m_pField98 = (void*)(intptr_t)iZero;

    char* sub = (char*)self + 0xa0;
    FUN_141b10fd0(sub);
    FUN_141b10d00(sub + 0x10);

    self->m_uiBC = (uint32_t)iZero;
    self->m_fC0 = -3.4028234663852886e38f;
    self->m_fC4 = -3.4028234663852886e38f;

    return self;
}
}   // namespace f4m_1408602c0

// @f4 0x140860350
namespace f4m_140860350 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_140860350 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_140860350() throw() {}
};

struct Wrap_140860350
{
    int64_t v;
};

struct Zeros_140860350
{
    Zeros_140860350() : f40(0), f48(0), f50(0), f58(0), f60(0) {}
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
};

struct Range_140860350
{
    Range_140860350() : lo(0xff7fffff), hi(0xff7fffff) {}
    uint32_t lo;
    uint32_t hi;
};

struct Pair_140860350
{
    Pair_140860350() : p(0) {}
    union {
        void* p;
        struct { int a; int b; };
    };
};

class CombatPath
{
};

class CombatPathBase_FUN_1411d8e50
{
public:
    CombatPathBase_FUN_1411d8e50(void* a) throw();
    virtual void v0();
    char pad08[0x40 - 8];
};

template <class Path>
class CombatSharedPathT : public CombatPathBase_FUN_1411d8e50
{
public:
    CombatSharedPathT(void* a, Wrap_140860350 c);
    virtual void v0();

    Zeros_140860350 z40;
    BSTArray_140860350<void*> array;  // 0x68
    Pair_140860350 f80;
    Range_140860350 r88;
};

template <>
CombatSharedPathT<CombatPath>::CombatSharedPathT(void* a, Wrap_140860350 c)
    : CombatPathBase_FUN_1411d8e50(a), z40(), f80()
{
    f80.b = (int)(c.v >> 32);
}
}   // namespace f4m_140860350

// @f4 0x1408603e0
namespace f4m_1408603e0 {
extern long DAT_145c08e70;

class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1408603e0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1408603e0() throw() {}
};

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;   // 0x08
};

struct AITimer
{
    AITimer() throw() : a(-FLT_MAX), b(-FLT_MAX) {}
    float a;
    float b;
};
struct SmartPointer_1408603e0 { SmartPointer_1408603e0() throw() : p(0) {} void* p; };
class CombatPath : public NiRefObject
{
public:
    CombatPath() : eState(0), flags38(0) {}
    virtual ~CombatPath() throw();
    uint32_t eState;          // 0x10
    uint8_t pad14[0xc];
    AITimer timer20;          // 0x20
    AITimer timer28;          // 0x28
    SmartPointer_1408603e0 spData;  // 0x30 (zeroing smart pointer)
    uint32_t flags38;         // 0x38
    uint32_t pad3c;
};

struct Zeros_1408603e0
{
    Zeros_1408603e0() throw() : a(0), b(0), c(0), d(0), e(0) {}
    void* a; void* b; void* c; void* d; void* e;
};

template <class Path>
class CombatSharedPathT : public CombatPath
{
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT() throw();

    Zeros_1408603e0 z40;                // 0x40
    BSTArray_1408603e0<void*> PartnerArray;     // 0x68
    uint32_t eInternalState;            // 0x80
    uint32_t InternalFlags;             // 0x84
    AITimer UpdateTimer;      // 0x88
};

// src: PC_PDB_2019 0x1408603e0
template <>
CombatSharedPathT<CombatPath>::CombatSharedPathT()
    : InternalFlags(0)
{
}
}   // namespace f4m_1408603e0

// @f4 0x140860490
namespace f4m_140860490 {
struct PairHolder
{
    uint8_t first[0x10];
    uint8_t second[0x10];
};

void FUN_141b10fd0(PairHolder* holder);
void FUN_141b10d00(uint8_t* second);

// Initialises both halves of the pair and returns it.
PairHolder* FUN_140860490(PairHolder* holder)
{
    FUN_141b10fd0(holder);
    FUN_141b10d00(holder->second);
    return holder;
}
}   // namespace f4m_140860490

// @f4 0x140860690
namespace f4m_140860690 {
// Actor; only the process data pointer at 0x328 is read here.
struct ActorData
{
    uint8_t unknown000[0x328];
    void* process;  // 0x328
};

// Reference handle (BSPointerHandle).
struct RefHandle
{
    uint32_t value;
};

void FUN_140023740(RefHandle* handle, ActorData** reference);

// A resolved handle: the looked-up reference and the actor it names.
struct ActorSlot
{
    ActorData* reference;
    ActorData* actor;  // 0x08

    void Resolve(const RefHandle& source)
    {
        RefHandle handle = source;
        reference = 0;
        FUN_140023740(&handle, &reference);
        actor = reference;
    }
};

struct ActorPair
{
    uint64_t unknown00;
    uint64_t unknown08;
    ActorSlot source;  // 0x10
    ActorSlot target;  // 0x20

    ActorPair* FUN_140860690(const RefHandle& sourceHandle, const RefHandle& targetHandle, bool start);
};

void FUN_140878bf0(ActorPair* pair);
void FUN_14086c770(ActorPair* pair);

// Constructor: resolves both handles; starts when asked and both actors are processed, otherwise resets.
ActorPair* ActorPair::FUN_140860690(const RefHandle& sourceHandle, const RefHandle& targetHandle, bool start)
{
    unknown00 = 0;
    unknown08 = 0;
    source.Resolve(sourceHandle);
    target.Resolve(targetHandle);
    if (source.actor && target.actor && source.actor->process && target.actor->process)
    {
        if (start)
            FUN_140878bf0(this);
    }
    else
    {
        FUN_14086c770(this);
    }
    return this;
}
}   // namespace f4m_140860690

// @f4 0x140860840
namespace f4m_140860840 {
// src: RTTI CombatBehaviorChargePast; reasoned initialisation.
struct ActionPart { uint8_t unk00; };
void FUN_14085d480(ActionPart* part);

struct QueuedAction {
    uint8_t unk00;
    ActionPart part;
    uint8_t unk02[0x1e];
    volatile uint64_t first;   // 0x20
    volatile uint64_t second;  // 0x28
    uint8_t unk30;             // 0x30
    volatile uint8_t flag;     // 0x31
    volatile uint8_t set;      // 0x32
};

QueuedAction* FUN_140860840(QueuedAction* self, bool front)
{
    FUN_14085d480(&self->part);
    uint64_t z = 0;
    self->first = z;
    self->second = z;
    self->flag = (uint8_t)front;
    self->set = 1;
    return self;
}
}   // namespace f4m_140860840

// @f4 0x1408608d0
namespace f4m_1408608d0 {

class CombatBehaviorContextChargingMovement
{
public:
    unsigned char m_pad_0000[1];
};

class CombatNonSupportContactEvent
{
public:
    unsigned char m_pad_0000[8];
};

class CombatPath
{
public:
    unsigned char m_pad_0000[8];
};

class CombatAimController
{
public:
    unsigned char m_pad_0000[8];
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0)
    {
    }

    T* m_pObject;                                           // +0x00
};

// An AI timer keeps the current and the maximum elapsed time (both start invalid).
class AITimer
{
public:
    AITimer() : m_fTimer(-3.402823466e38f), m_fTimerMax(-3.402823466e38f)
    {
    }

    float m_fTimer;                                         // +0x00
    float m_fTimerMax;                                      // +0x04
};

class AITimeStamp
{
public:
    AITimeStamp() : m_fTimeStamp(-3.402823466e38f)
    {
    }

    float m_fTimeStamp;                                     // +0x00
};

class BSPointerHandle
{
public:
    BSPointerHandle() : m_uiHandle(0)
    {
    }

    unsigned int m_uiHandle;                                // +0x00
};

template <class T>
class CombatBehaviorContextAction
{
public:
    CombatBehaviorContextAction()
    {
    }

    unsigned char m_pad_0000[1];
};

template <class T, class TEvent>
class CombatBehaviorEventSink
{
public:
    CombatBehaviorEventSink();
};

class CombatBehaviorFlipDynamicObject : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
                                        public CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject, CombatNonSupportContactEvent const>
{
public:
    CombatBehaviorFlipDynamicObject();

    NiPointer<CombatPath> spPath;                           // +0x08
    NiPointer<CombatAimController> spAimController;         // +0x10
    AITimer fFlipTimer;                                     // +0x18
    AITimeStamp AllowRecheckPath;                           // +0x20
    BSPointerHandle hRefToFlip;                             // +0x24
};

// src: PC_PDB_2019 0x1408608d0
CombatBehaviorFlipDynamicObject::CombatBehaviorFlipDynamicObject()
    : spPath()
    , spAimController()
    , fFlipTimer()
    , AllowRecheckPath()
    , hRefToFlip()
{
}
}   // namespace f4m_1408608d0

// @f4 0x140860970
namespace f4m_140860970 {
// src: reasoned name. The part built at +1.
struct LeadPart {
    char unk[7];
};

void FUN_14085d680(LeadPart* part);  // builds the part

// src: reasoned name. A byte, a part and zeroed words.
struct LeadPartAndWords {
    char unk00;        // 00
    LeadPart part;     // 01
    void* words[5];    // 08
    uint32_t count;    // 30
};

// src: reasoned name. Builds the part and clears the words.
LeadPartAndWords* FUN_140860970(LeadPartAndWords* object)
{
    FUN_14085d680(&object->part);
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
    object->words[4] = 0;
    object->count = 0;
    return object;
}
}   // namespace f4m_140860970

// @f4 0x1408609b0
namespace f4m_1408609b0 {
void FUN_14085d700(char* part);  // sets up the part

// src: reasoned name. An object with a set-up part at +1 and two cleared pointers.
struct PartAndTwo {
    char unk00[8];
    void* first;   // 08
    void* second;  // 10
};

// src: reasoned name (a constructor, written out). Sets up the part, clears both pointers and returns the object.
PartAndTwo* FUN_1408609b0(PartAndTwo* object)
{
    FUN_14085d700(reinterpret_cast<char*>(object) + 1);
    object->first = 0;
    object->second = 0;
    return object;
}
}   // namespace f4m_1408609b0

// @f4 0x1408609f0
namespace f4m_1408609f0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeChargingCloseMovement {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeChargingCloseMovement (src: RTTI)
extern const void* const DAT_142d09488[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "ChargingCloseMovement": constructor of CombatBehaviorTreeChargingCloseMovement
CombatBehaviorTreeChargingCloseMovement* ConstructCombatBehaviorTreeChargingCloseMovement(CombatBehaviorTreeChargingCloseMovement* tree)
{
    FUN_1410c9500(tree, "ChargingCloseMovement");
    tree->vtable = DAT_142d09488;
    return tree;
}
}   // namespace f4m_1408609f0

// @f4 0x140860a20
namespace f4m_140860a20 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeChargingMovement {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeChargingMovement (src: RTTI)
extern const void* const DAT_142d09168[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "ChargingMovement": constructor of CombatBehaviorTreeChargingMovement
CombatBehaviorTreeChargingMovement* ConstructCombatBehaviorTreeChargingMovement(CombatBehaviorTreeChargingMovement* tree)
{
    FUN_1410c9500(tree, "ChargingMovement");
    tree->vtable = DAT_142d09168;
    return tree;
}
}   // namespace f4m_140860a20

// @f4 0x140860a50
namespace f4m_140860a50 {
extern char DAT_142d09038;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140860a50(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d09038;
    return object;
}
}   // namespace f4m_140860a50

// @f4 0x140860a80
namespace f4m_140860a80 {
// src: RTTI (??_7CombatBehaviorTreeWrapperNode@@6B@)
extern "C" uint8_t DAT_142d08fd8[];

// src: reasoned name — constructor of the wrapped node's base.
extern "C" void FUN_1410cb900(void* self) throw();

// src: RTTI (CombatBehaviorTreeWrapperNode)
struct CombatBehaviorTreeWrapperNode
{
    void* m_vtable;                      // 0x00
    uint8_t pad[0x28 - 0x08];
    void* m_wrapped;                     // 0x28
};

CombatBehaviorTreeWrapperNode* FUN_140860a80(CombatBehaviorTreeWrapperNode* self, void* wrapped)
{
    FUN_1410cb900(self);
    self->m_wrapped = wrapped;
    self->m_vtable = DAT_142d08fd8;
    return self;
}
}   // namespace f4m_140860a80

// @f4 0x140860af0
namespace f4m_140860af0 {
void FUN_1409b3c00(void* apThis, void* apA, void* apB);

void** FUN_140860af0(void** apThis, void* apA, void* apB, void* apC)
{
	FUN_1409b3c00(apThis, apA, apB);
	apThis[2] = apC;
	return apThis;
}
}   // namespace f4m_140860af0
