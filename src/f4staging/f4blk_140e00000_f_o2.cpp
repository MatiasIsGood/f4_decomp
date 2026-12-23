// src/f4staging/f4blk_140e00000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>

// @f4 0x140e0f6f0
namespace f4m_140e0f6f0 {
extern float DAT_14371c488;  // maximum mount distance

class TESObjectREFR
{
public:
	virtual void Unk000();
	virtual void Unk001();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual void Unk006();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual void Unk08A();
	virtual void Unk08B();
	virtual void Unk08C();
	virtual void Unk08D();
	virtual void Unk08E();
	virtual void Unk08F();
	virtual void Unk090();
	virtual void Unk091();
	virtual void Unk092();
	virtual void Unk093();
	virtual void Unk094();
	virtual void Unk095();
	virtual void Unk096();
	virtual void Unk097();
	virtual void Unk098();
	virtual void Unk099();
	virtual void Unk09A();
	virtual void Unk09B();
	virtual void Unk09C();
	virtual void Unk09D();
	virtual void Unk09E();
	virtual void Unk09F();
	virtual void Unk0A0();
	virtual void Unk0A1();
	virtual void Unk0A2();
	virtual void Unk0A3();
	virtual void Unk0A4();
	virtual void Unk0A5();
	virtual void Unk0A6();
	virtual void Unk0A7();
	virtual void Unk0A8();
	virtual void Unk0A9();
	virtual void Unk0AA();
	virtual void Unk0AB();
	virtual void Unk0AC();
	virtual void Unk0AD();
	virtual void Unk0AE();
	virtual void Unk0AF();
	virtual void Unk0B0();
	virtual void Unk0B1();
	virtual void Unk0B2();
	virtual void Unk0B3();
	virtual void Unk0B4();
	virtual void Unk0B5();
	virtual void Unk0B6();
	virtual void Unk0B7();
	virtual void Unk0B8();
	virtual void Unk0B9();
	virtual void Unk0BA();
	virtual void Unk0BB();
	virtual void Unk0BC();
	virtual void Unk0BD();
	virtual void Unk0BE();
	virtual void Unk0BF();
	float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabledRefs, bool abIgnoreWorldspace, bool abIgnoreZ) const;
};

class Actor : public TESObjectREFR
{
public:
	virtual bool IsDead(bool abNotEssential) const;  // 600

	bool IsMountable(const Actor* apMount, bool abInstant);
	bool SeatAvailableOnMount(const Actor* apMount) const;

	bool CanBeMounted() const { return ((uiBoolBits >> 1) & 1) != 0; }
	bool IsOnMount() const { return ((uiBoolBits >> 3) & 1) != 0; }
	uint32_t GetSitSleepState() const { return (uiFlags130 >> 14) & 7; }

	uint8_t unk008[0x128];
	uint32_t uiFlags130;   // 130
	uint8_t unk134[0x308];
	uint32_t uiBoolBits;   // 43C
};

// src: PC_PDB_2019 0x140e0f6f0
bool Actor::IsMountable(const Actor* apMount, bool abInstant)
{
	if (apMount && apMount->CanBeMounted() && !apMount->IsDead(false)) {
		const uint32_t uiState = apMount->GetSitSleepState();
		if ((uiState == 0 || uiState == 5 || abInstant) && SeatAvailableOnMount(apMount) && !IsOnMount()) {
			if (!abInstant) {
				const float fMax = DAT_14371c488;
				if (apMount->GetDistanceSqFromReference(this, false, false, true) > fMax * fMax)
					return false;
			}
			return true;
		}
	}
	return false;
}
}   // namespace f4m_140e0f6f0

// @f4 0x140e0f7d0
namespace f4m_140e0f7d0 {
// src: PC_PDB_2019 0x140e0f7d0
struct ActorFlags
{
    unsigned : 14;
    unsigned mode : 3;
    unsigned : 15;
};
struct Actor
{
    unsigned char unknown[0x130];
    union { ActorFlags bits; volatile unsigned raw; } flags;
};

bool IsDismountable(Actor* self)
{
    unsigned mode = self->flags.bits.mode;
    bool yes = false;
    if (mode == 0 || mode == 5) yes = true;
    else if ((self->flags.raw & 0x1c000) == 0xc000) yes = true;
    return yes;
}
}   // namespace f4m_140e0f7d0

// @f4 0x140e0f8e0
namespace f4m_140e0f8e0 {
// addr: 0x140e0f8e0
// src: reasoned, PC_PDB_2019 0x140e0f8e0

struct BSHandleRefObject_140e0f8e0
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct Actor_140e0f8e0;

struct RefrInteraction_140e0f8e0
{
    virtual void Destroy(unsigned int flags) throw();
    virtual void V01() throw();
    virtual void V02() throw();
    virtual int GetType() const throw();
    volatile long m_refCount;

};

struct NiPointer_140e0f8e0
{
    Actor_140e0f8e0* m_pObject;
    NiPointer_140e0f8e0() throw() : m_pObject(0) {}
    ~NiPointer_140e0f8e0() throw();
    operator Actor_140e0f8e0*() const throw() { return m_pObject; }
};

struct BSTSmartPointer_140e0f8e0
{
    RefrInteraction_140e0f8e0* m_ptr;
    BSTSmartPointer_140e0f8e0() throw() : m_ptr(0) {}
    ~BSTSmartPointer_140e0f8e0() throw()
    {
        RefrInteraction_140e0f8e0* released = m_ptr;
        if (released && _InterlockedDecrement(&released->m_refCount) == 0)
            released->Destroy(1);
    }
    operator bool() const throw() { return m_ptr != 0; }
    RefrInteraction_140e0f8e0* operator->() const throw() { return m_ptr; }
};

struct Actor_140e0f8e0
{
    char pad00[0x20];
    BSHandleRefObject_140e0f8e0 handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject_140e0f8e0* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }

    Actor_140e0f8e0* FUN_140e0f8e0() throw();
};

bool FUN_1403f74a0(const Actor_140e0f8e0* refr, BSTSmartPointer_140e0f8e0& interaction) throw();
bool FUN_140f1c960(const RefrInteraction_140e0f8e0* interaction, NiPointer_140e0f8e0& actor) throw();

inline NiPointer_140e0f8e0::~NiPointer_140e0f8e0() throw()
{
    if (m_pObject)
        m_pObject->DecRefCount();
}

Actor_140e0f8e0* Actor_140e0f8e0::FUN_140e0f8e0() throw()
{
    NiPointer_140e0f8e0 spmount;
    BSTSmartPointer_140e0f8e0 spinteraction;
    if (FUN_1403f74a0(this, spinteraction) && spinteraction && spinteraction->GetType() != 1)
        FUN_140f1c960(spinteraction.m_ptr, spmount);
    return spmount ? (Actor_140e0f8e0*)spmount : this;
}
}   // namespace f4m_140e0f8e0

// @f4 0x140e0f990
namespace f4m_140e0f990 {
// src: Bethesda's BSPointerHandle (a 32-bit handle; copying is not trivial, so it is returned through memory)
struct ObjectRefHandle_140e0f990
{
    ObjectRefHandle_140e0f990() {}
    ObjectRefHandle_140e0f990(const ObjectRefHandle_140e0f990& other) : handle(other.handle) {}
    ObjectRefHandle_140e0f990& operator=(const ObjectRefHandle_140e0f990& other) { handle = other.handle; return *this; }
    uint32_t handle;
};

extern const ObjectRefHandle_140e0f990 DAT_1438cce04; // the null handle

// A reference-counted object (count at 0x08, deleting destructor first in the vtable).
class FUN_140e0f990_RefObject
{
public:
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount; // 0x08
    uint32_t      unk0C;
};

// src: Gamebryo NiPointer
template <class T>
struct NiPointer_140e0f990
{
    NiPointer_140e0f990() : object(NULL) {}
    ~NiPointer_140e0f990()
    {
        T* o = object;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->DeleteThis(1);
    }
    T* object;
};

struct FUN_140e0f990_Process
{
    ObjectRefHandle_140e0f990 FUN_140e753a0() throw(); // the handle of the current target
};

class FUN_140e0f990_Target : public FUN_140e0f990_RefObject
{
public:
    uint32_t                  unk10;
    ObjectRefHandle_140e0f990 handle; // 0x14
};

// Reasoned: the actor's target handle, or the handle held by its fallback object.
struct FUN_140e0f990_Actor
{
    bool FUN_140024370() throw();
    bool FUN_1403f74a0(NiPointer_140e0f990<FUN_140e0f990_Target>& out) throw();
    ObjectRefHandle_140e0f990 FUN_140e0f990();

    uint8_t                unk000[0x300];
    FUN_140e0f990_Process* process; // 0x300
};

ObjectRefHandle_140e0f990 FUN_140e0f990_Actor::FUN_140e0f990()
{
    ObjectRefHandle_140e0f990 result(process ? ObjectRefHandle_140e0f990(process->FUN_140e753a0()) : ObjectRefHandle_140e0f990(DAT_1438cce04));
    if (!result.handle && FUN_140024370())
    {
        NiPointer_140e0f990<FUN_140e0f990_Target> target;
        if (FUN_1403f74a0(target))
            result = target.object->handle;
    }
    return result;
}
}   // namespace f4m_140e0f990

// @f4 0x140e0fa30
namespace f4m_140e0fa30 {
struct Condition {
    virtual void Vfunc0();
    virtual bool Evaluate(void* subject, void* extra);
};

struct Ref {
    char pad[0x50];
    Condition condition;
};

struct Handler;

bool FUN_1404de3d0(Ref* ref);
void* FUN_14019bee0();
bool FUN_1409c5950(Handler* handler, Ref* ref, int flags);

bool FUN_140e0fa30(Handler* handler, Ref* ref)
{
    if (FUN_1404de3d0(ref)) {
        void* subject = FUN_14019bee0();
        if (!ref->condition.Evaluate(subject, 0) || !FUN_1409c5950(handler, ref, 0))
            return false;
    }
    return true;
}
}   // namespace f4m_140e0fa30

// @f4 0x140e0fd50
namespace f4m_140e0fd50 {
extern BSSpinLock DAT_1458d0658;

struct Provider_140e0fd50 {
    virtual void Dummy0();
    virtual bool Query(void* key, uint32_t flags);      // slot 1
};

struct Node_140e0fd50 {
    char pad00[0x18];
    char list[8];               // 0x18
};

struct Capture_140e0fd50 {
    void** argp;
    bool* resultp;
};

struct Owner_140e0fd50 {
    char pad00[0x50];
    Provider_140e0fd50 provider;    // 0x50

    bool FUN_140e0fd50(void* arg);
};

void* FUN_14019bee0(Owner_140e0fd50* self);
Node_140e0fd50* FUN_1409c5820(Owner_140e0fd50* self);
void FUN_140e103f0(void* list, Capture_140e0fd50** fn);

bool Owner_140e0fd50::FUN_140e0fd50(void* arg) {
    bool result = false;
    if (arg) {
        void* key = FUN_14019bee0(this);
        if (provider.Query(key, 0)) {
            Capture_140e0fd50 capture = { &arg, &result };
            Node_140e0fd50* node = FUN_1409c5820(this);
            if (node) {
                Capture_140e0fd50* fn = &capture;
                DAT_1458d0658.Lock();
                FUN_140e103f0(node->list, &fn);
                DAT_1458d0658.Unlock();
            }
        }
    }
    return result;
}
}   // namespace f4m_140e0fd50

// @f4 0x140e0fef0
namespace f4m_140e0fef0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e0fef0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140e0fef0

// @f4 0x140e0ff20
namespace f4m_140e0ff20 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140e0ff20(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140e0ff20

// @f4 0x140e0ff60
namespace f4m_140e0ff60 {
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

class Actor {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject refObj;
    uint8_t pad30[0x104];
    uint32_t flags134;
};

template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(nullptr) {}
    ~NiPointer() {
        if (ptr) {
            ptr->refObj.DecRef();
        }
    }
};

class RefrInteraction {
public:
    uint8_t pad00[0x20];
    void* target20;
    bool GetActor(NiPointer<Actor>& out) const;
};

struct Functor {
    void** targetPtr;
    bool* found;
};

extern "C" uint32_t FUN_140e0ff60(Functor* fn, const RefrInteraction* interaction) {
    NiPointer<Actor> actor;
    if (interaction->target20 == *fn->targetPtr) {
        if (interaction->GetActor(actor) && actor.ptr) {
            if ((actor.ptr->flags134 & 0xC0000) == 0x80000) {
                *fn->found = true;
            }
        }
    }
    return (*fn->found == false) ? 1 : 0;
}
}   // namespace f4m_140e0ff60
