// src/f4staging/f4blk_1410a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSSpinLock.h"

// @f4 0x1410a73e0
namespace f4m_1410a73e0 {
extern float DAT_145ac7a08;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_143723300;
extern float DAT_1437232e8;

struct Target {
    void** vtable;
};

struct Obj {
    void** vtable;
    uint8_t pad8[0x54];
    float f5c;
    float f60;
    float f64;
    float f68;
    float f6c;
};

void FUN_1410a73e0(Obj* self, Target* target)
{
    if (DAT_145ac7a08 - self->f68 >= self->f6c) {
        self->f5c = DAT_145c08da0;
        self->f60 = DAT_145c08da4;
        self->f64 = DAT_145c08da8;
        ((void (*)(Obj*))self->vtable[10])(self);
        void* r = ((void* (*)(Target*))target->vtable[0xb6])(target);
        float v = (r != 0) ? DAT_143723300 : DAT_1437232e8;
        float now = DAT_145ac7a08;
        self->f6c = v;
        self->f68 = now;
    }
}
}   // namespace f4m_1410a73e0

// @f4 0x1410a7480
namespace f4m_1410a7480 {
// src: PC_PDB_2019 0x1410a7480

template <unsigned int N, unsigned int B>
class BSUntypedPointerHandle {
public:
    char pad[4];
};

template <class T, class H>
class BSPointerHandle {
public:
    unsigned int m_value;
};

class TESObjectREFR {
public:
    char pad00[0x14];
    unsigned int m_formID;
    BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

class CombatThreatData {
public:
    unsigned int uiThreatType;
    char pad04[4];
    TESObjectREFR* pThreat;
    float fDamage;
    float fRadius;
    float fStartTime;
    float fEndTime;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    unsigned int uiFlags;
};

class CombatThreat {
protected:
    virtual void Initialize(const CombatThreatData& arThreatData);
    void UpdateCachedLinearVelocity(TESObjectREFR* pThreat) const;

    char pad08[8];
    unsigned int iThreatID;
    unsigned int hThreatRef;
    float ThreatLocation[3];
    float ThreatAngle[3];
    float fRadius;
    float fDamage;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    unsigned int fStartTimeStamp;
    unsigned int fEndTimeStamp;
    unsigned int Flags;
    unsigned int hOwner;
    unsigned int hTarget;
    float CachedLinearVelocity[3];
    unsigned int CachedLinearVelocityTimer[2];
};

extern "C" float DAT_145ac7a08;
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

void CombatThreat::Initialize(const CombatThreatData& arThreatData)
{
    iThreatID = arThreatData.pThreat->m_formID;
    hThreatRef = arThreatData.pThreat->GetHandle().m_value;
    hOwner = hThreatRef;
    fRadius = arThreatData.fRadius;
    fDamage = arThreatData.fDamage;
    fLength = arThreatData.fLength;
    fHeight = arThreatData.fHeight;
    fAngle = arThreatData.fAngle;
    fGravity = arThreatData.fGravity;
    float t0 = DAT_145ac7a08 + arThreatData.fStartTime;
    fStartTimeStamp = *(unsigned int*)&t0;
    float t1 = DAT_145ac7a08 + arThreatData.fEndTime;
    fEndTimeStamp = *(unsigned int*)&t1;
    Flags = arThreatData.uiFlags & ~2u;
    CachedLinearVelocity[0] = DAT_145c08da0;
    CachedLinearVelocity[1] = DAT_145c08da4;
    float* p64 = &CachedLinearVelocity[2];
    *p64 = DAT_145c08da8;
    CachedLinearVelocityTimer[0] = 0xff7fffffu;
    CachedLinearVelocityTimer[1] = 0xff7fffffu;

    typedef void (*UpdateFn)(CombatThreat*, TESObjectREFR*);
    ((UpdateFn)(*(void***)this)[9])(this, arThreatData.pThreat);
    UpdateCachedLinearVelocity(arThreatData.pThreat);
}
}   // namespace f4m_1410a7480

// @f4 0x1410a75c0
namespace f4m_1410a75c0 {
class CombatThreat;

bool FUN_1410a75c0(const CombatThreat*)
{
    return true;
}
}   // namespace f4m_1410a75c0

// @f4 0x1410a7670
namespace f4m_1410a7670 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0xc0];
	unsigned int uc0;
	unsigned int uc4;
	unsigned int uc8;
	char padcc[0x4];
	unsigned int ud0;
	unsigned int ud4;
	unsigned int ud8;
};

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};



void FUN_1410a7670(Object* apThis, Arg1* apArg1)
{
	apThis->u18 = apArg1->ud0;
	apThis->u1c = apArg1->ud4;
	apThis->u20 = apArg1->ud8;
	apThis->u24 = apArg1->uc0;
	apThis->u28 = apArg1->uc4;
	unsigned int v0 = apArg1->uc8;
	apThis->u2c = v0;
}
}   // namespace f4m_1410a7670

// @f4 0x1410a76b0
namespace f4m_1410a76b0 {
class FUN_1410a76b0_Target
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
    virtual void Unk0AB();    virtual void Handle(void* data); // 0x560
};

// Reasoned: hands this object's data (0x5c) to the target.
struct FUN_1410a76b0_Owner
{
    void FUN_1410a76b0(FUN_1410a76b0_Target* target);

    uint8_t unk00[0x5c];
    uint8_t data[4]; // 0x5c
};

void FUN_1410a76b0_Owner::FUN_1410a76b0(FUN_1410a76b0_Target* target)
{
    target->Handle(data);
}
}   // namespace f4m_1410a76b0

// @f4 0x1410a76d0
namespace f4m_1410a76d0 {
struct Object
{
    char pad0[76];
    int m4c; // +0x4c
    int m50; // +0x50
    char pad54[0x8];
    float m5c; // +0x5c
    float m60; // +0x60
    float m64; // +0x64
};

extern float DAT_1437234c8;
extern float DAT_145ac7a08;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

static inline void Help_1(Object* apArg1)
{
    apArg1->m60 = DAT_145c08da4;
    (&apArg1->m64)[0] = DAT_145c08da8;
}

char FUN_1410a76d0(Object* apArg1)
{
    float tmp;
    if (((uint8_t)((uint32_t)apArg1->m50 >> 1) & 1) == 0)
    {
        tmp = DAT_145ac7a08 + DAT_1437234c8;
        (&apArg1->m4c)[0] = (*(int*)&tmp);
        apArg1->m5c = DAT_145c08da0;
        Help_1(apArg1);
        apArg1->m50 |= 2;
    }
    return (char)((DAT_145ac7a08 > (*(float*)&apArg1->m4c)));
}
}   // namespace f4m_1410a76d0

// @f4 0x1410a7740
namespace f4m_1410a7740 {
extern float DAT_145ac7a08;
extern float DAT_143723510;

class NiPoint3_1410a7740 {
public:
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
};

struct CombatThreatExplosion_1410a7740 {
    uint8_t pad0[0x18]; // +0x0
    float m18; // +0x18
    float m1c; // +0x1c
    float m20; // +0x20
    uint8_t pad24[0x24]; // +0x24
    float m48; // +0x48
};

bool FUN_1410a75d0(CombatThreatExplosion_1410a7740* self, const NiPoint3_1410a7740& actorLoc, float heading);

static inline NiPoint3_1410a7740 SubPoints(const NiPoint3_1410a7740& a, const NiPoint3_1410a7740& b)
{
    NiPoint3_1410a7740 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

bool FUN_1410a7740(CombatThreatExplosion_1410a7740* self, const NiPoint3_1410a7740& arActorLocation, float afActorHeading)
{
    if (DAT_145ac7a08 - self->m48 >= 0.0f) {
        NiPoint3_1410a7740 center = { self->m18, self->m1c, self->m20 };
        NiPoint3_1410a7740 d = SubPoints(center, arActorLocation);
        float sum = d.x * d.x + d.y * d.y;
        float threshold = DAT_143723510 * DAT_143723510;
        sum += d.z * d.z;
        if (sum > threshold)
            return FUN_1410a75d0(self, arActorLocation, afActorHeading);
        return true;
    }
    return false;
}
}   // namespace f4m_1410a7740

// @f4 0x1410a77b0
namespace f4m_1410a77b0 {
struct PathingSubject;
struct PathingAgent;

struct PathingSubjectDispatch
{
    void (*otherMethods[182])();
    PathingAgent* (*getAgent)(PathingSubject* subject);
};

struct PathingSubject
{
    const PathingSubjectDispatch* dispatch;
};

struct PathingAgentDispatch
{
    void (*otherMethods[200])();
    bool (*usesSpecialTraversal)(PathingAgent* agent);
};

struct PathingAgent
{
    const PathingAgentDispatch* dispatch;
    uint8_t agentState[0x1a0];
    uint32_t navigationId;
};

struct PathingRequest
{
    void* owner;
    PathingSubject* subject;
};

struct PathingRequestState
{
    uint8_t requestData[0x50];
    uint32_t flags;
    uint32_t navigationId;

    void FUN_1410a77b0(const PathingRequest& request);
};

void FUN_1410a7480(PathingRequestState* state, const PathingRequest& request);

void PathingRequestState::FUN_1410a77b0(const PathingRequest& request)
{
    FUN_1410a7480(this, request);
    PathingSubject* subject = request.subject;
    PathingAgent* agent = subject->dispatch->getAgent(subject);
    navigationId = agent->navigationId;
    if (agent->dispatch->usesSpecialTraversal(agent))
    {
        flags |= 1;
    }
    else
    {
        flags &= ~1u;
    }
}
}   // namespace f4m_1410a77b0

// @f4 0x1410a7810
namespace f4m_1410a7810 {
typedef uint64_t code_t(...);


extern "C" __declspec(noalias) void* FUN_14000ac90(void*, void*);

static inline void Help_1(int64_t *& a3, int64_t a1)
{
    (**(code_t **)(*(&a3)[0] + 0x560))((&a3)[0],a1 + 0x5c);
}

static __forceinline void Help_2(int64_t *& pl4, int64_t *& a2, uint8_t& c3)
{
    pl4 = (int64_t *)(**(code_t **)(*a2 + 0x5b0))(a2);
    c3 = ((**(char (**)(...))(*pl4 + 0x640))(pl4));
}

static __forceinline bool Cond_1(int32_t l2)
{
    return ((int)l2 - 1U & 0x3ff) == 0;
}

static __forceinline void Help_3(int32_t& l2, int64_t * sub90)
{
    l2 = _InterlockedExchangeAdd((long *)(sub90 + 1), -1);
}

bool Cond_2(uint8_t c3)
{
    return !('\0' == c3);
}

void FUN_1410a7810(int64_t a1, int64_t *a2)
{
    {
      __declspec(align(16)) int64_t * a3;

    int32_t l2;
    {
      uint8_t c3;
      unsigned int h10 [2];
      int64_t *pl4;
  
      Help_2(pl4, a2, c3);
      if (!(c3 == '\0')) {
        h10[0] = (unsigned int)pl4[0x35];
        (&a3)[0] = (int64_t *)0x0;
        FUN_14000ac90(h10,(&a3));
        pl4 = (int64_t*)((&a3)[0]);
        if ((&a3)[0] != (int64_t *)0x0) {
          Help_1(a3, a1);
          int64_t *sub90 = (int64_t *)(4 + pl4);
          l2 = _InterlockedExchangeAdd((long *)(sub90 + 1), -1);
          if (((int)l2 - 1U & 0x3ff) == 0) {
                    
                    
            (**(code_t **)(*sub90 + 8u))(sub90);
            return;
          }
        }
      } else {
        (**(code_t **)(*pl4 + 0x560))(pl4,a1 + 0x5c);
      }
    }
    }
  return;
}
}   // namespace f4m_1410a7810

// @f4 0x1410a78c0
namespace f4m_1410a78c0 {
// src: PC_PDB_2019 0x1410a78c0
extern "C" void FUN_1410a7480(void* self, const void* data);
extern const float DAT_143723540;
extern const float DAT_143723558;
extern const float DAT_145ac7a08;

struct Threat
{
    char pad0[0x38];
    float field38;      // 0x38
    char pad3c[0x10];
    uint32_t field4c;   // 0x4c
    uint32_t field50;   // 0x50
};

void FUN_1410a78c0(Threat* self, const void* data)
{
    uint32_t* tail = &self->field50;
    FUN_1410a7480(self, data);
    float v = self->field38;
    if (v >= DAT_143723540)
        v = DAT_143723540;
    self->field38 = v;
    union { float f; uint32_t u; } pun;
    pun.f = DAT_145ac7a08 + DAT_143723558;
    self->field4c = pun.u;
    *tail |= 1;
}
}   // namespace f4m_1410a78c0

// @f4 0x1410a7920
namespace f4m_1410a7920 {
struct Ref_1410a7920 {
    char pad00[0x1a];
    uint8_t type;           // 0x1a
    char pad1b[0xd0 - 0x1b];
    float px, py, pz;       // 0xd0
};

struct Out_1410a7920 { char data[8]; };

uint32_t* FUN_140dfff60(Ref_1410a7920* a, Out_1410a7920* out);
bool FUN_140e044d0(Ref_1410a7920* a, uint32_t id, float* out);
float FUN_140db6ec0(Ref_1410a7920* a);
float FUN_140db7010(Ref_1410a7920* a);

class CombatThreatLOF {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void FUN_1410a7920(Ref_1410a7920* obj);

    char pad08[0x10];
    float pos[3];           // 0x18
    float height;           // 0x24
    float zero;             // 0x28
    float radius;           // 0x2c
};

void CombatThreatLOF::FUN_1410a7920(Ref_1410a7920* obj)
{
    Ref_1410a7920* ref = obj->type == 0x41 ? obj : 0;
    Out_1410a7920 tmp;
    float* p = pos;
    if (!FUN_140e044d0(ref, *FUN_140dfff60(ref, &tmp), p))
    {
        p[0] = ref->px;
        p[1] = ref->py;
        p[2] = ref->pz;
    }
    float r = FUN_140db6ec0(ref);
    float h = FUN_140db7010(ref);
    radius = r;
    zero = 0.0f;
    height = h;
}
}   // namespace f4m_1410a7920

// @f4 0x1410a79c0
namespace f4m_1410a79c0 {
class Actor;
extern "C" Actor* DAT_1459d6fd0;
extern "C" const unsigned int DAT_1438cce04;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}

private:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
    Handle handle;
};

typedef BSPointerHandle<Actor> ActorHandle;

class TESObjectREFR {
public:
    Actor* AsActor();

private:
    char beforeFormType[0x1a];
    unsigned char formType;
    char remainingReferenceData[0x110 - 0x1b];
};

class Actor : public TESObjectREFR {
public:
    enum { kFormType = 0x41 };

    ActorHandle GetCachedCombatTarget() const { return combatTarget; }

private:
    char beforeCombatTarget[0x380 - 0x110];
    ActorHandle combatTarget;
};

inline Actor* TESObjectREFR::AsActor()
{
    return formType == Actor::kFormType ? static_cast<Actor*>(this) : 0;
}

class CombatThreatData {
public:
    unsigned int uiThreatType;
    TESObjectREFR* pThreat;
    float fDamage;
    float fRadius;
    float fStartTime;
    float fEndTime;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    unsigned int uiFlags;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

class CombatThreat {
public:
    virtual ~CombatThreat();
    virtual unsigned int GetObjectType() const;
    virtual unsigned int GetThreatType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* buffer);

protected:
    virtual void Initialize(const CombatThreatData& arThreatData);

    char beforeTarget[0x58 - sizeof(void*)];
    ActorHandle target;
    float velocity[3];
    float lastUpdateTime;
    float lastVelocityUpdateTime;
};

class CombatThreatMelee : public CombatThreat {
public:
    virtual void Initialize(const CombatThreatData& arThreatData);
};

// src: PC_PDB_2019 0x1410a79c0
void CombatThreatMelee::Initialize(const CombatThreatData& arThreatData)
{
    CombatThreat::Initialize(arThreatData);
    Actor* actor = arThreatData.pThreat->AsActor();
    target = actor && actor != DAT_1459d6fd0 ? actor->GetCachedCombatTarget() : ActorHandle();
}
}   // namespace f4m_1410a79c0

// @f4 0x1410a7a60
namespace f4m_1410a7a60 {
extern void* DAT_1458d3478;
extern char DAT_1437cc8d8[];

// BSSpinLock constructed out of line (FUN_141b10910).
struct BSSpinLock_FUN_141b10910 : BSSpinLock
{
    BSSpinLock_FUN_141b10910() throw();
};

#pragma pack(push, 1)
struct Obj_1410a7a60
{
    Obj_1410a7a60* FUN_1410a7a60();

    char pad00[0x14];
    uint64_t a14;           // 0x14
    uint32_t a1c;           // 0x1c
    const void* table;      // 0x20
    char pad28[8];
    uint64_t a30;           // 0x30
    BSSpinLock_FUN_141b10910 lock;  // 0x38
    float limit;            // 0x40
};
#pragma pack(pop)

Obj_1410a7a60* Obj_1410a7a60::FUN_1410a7a60()
{
    DAT_1458d3478 = this;
    a14 = 0;
    a1c = 0;
    table = DAT_1437cc8d8;
    a30 = 0;
    lock.BSSpinLock_FUN_141b10910::BSSpinLock_FUN_141b10910();
    limit = -FLT_MAX;
    return this;
}
}   // namespace f4m_1410a7a60

// @f4 0x1410a7ab0
namespace f4m_1410a7ab0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned __int64 DAT_1458d3478;
unsigned __int64 FUN_1410a7e00();
unsigned __int64 FUN_1410ac400(void*);

void FUN_1410a7ab0(Object* apThis)
{
	unsigned __int64 r0 = FUN_1410a7e00();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_1410ac400(&apThis->k10);
	unsigned __int64 v1 = r1;
	DAT_1458d3478 = 0;
}
}   // namespace f4m_1410a7ab0

// @f4 0x1410a7e00
namespace f4m_1410a7e00 {
class CombatThreatMap;
class CombatThreatMap {
public:
    void RemoveAllThreats();
};

void FUN_1410ad970(uint32_t *, uint8_t *);

inline uint32_t decref_17(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v2 + 8))(v2);
    }
    return count;
}

// src: PC_PDB_2019 0x1410a7e00
void CombatThreatMap::RemoveAllThreats()
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    int64_t *v2;
    uint32_t *v3;
    int v4;

    v3 = *(uint32_t **)(self + 0x30);
    if (v3 != (uint32_t *)0x0) {
        v4 = *(int *)(self + 0x14);
        while (v4 != 0) {
            v4 = v4 + -1;
            if (*(int64_t *)(v3 + 4) != 0) {
                FUN_1410ad970(v3,(uint8_t *)(v3 + 2));
                v2 = *(int64_t **)(v3 + 2);
                v3[4] = 0;
                v3[5] = 0;
                if (v2 != (int64_t *)0x0) {
                    v1 = v2 + 1;
                    decref_17(v1, v2);
                }
            }
            v3 = v3 + 6;
        }
    }
    else {
        *(uint32_t *)(self + 0x14) = 0;
    }
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(self + 0x14);
    *(uint32_t *)(self + 0x1c) = *(uint32_t *)(self + 0x14);
    return;
}
}   // namespace f4m_1410a7e00
