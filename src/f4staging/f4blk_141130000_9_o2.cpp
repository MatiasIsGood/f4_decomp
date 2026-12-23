// src/f4staging/f4blk_141130000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141139700
namespace f4m_141139700 {
// src: PC_PDB_2019 0x141139700 (declaration types; members are read and written at byte offsets)

extern float DAT_14371f6a0;
float FUN_1409b9eb0(uint8_t*);
void FUN_14111a9d0(uint8_t*, uint8_t*, uint8_t*);
void FUN_14111c2e0(uint8_t*, uint8_t*);

void FUN_141139700(uint8_t* self, uint8_t* a1)
{
    uint64_t t0;
    uint64_t t1;
    float r2;
    FUN_14111c2e0(self, a1);
    FUN_14111a9d0((uint8_t*)*(uint64_t*)(self + 0x18), (uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x168) + (uint64_t)0x18), (uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x170) + (uint64_t)0x58));
    FUN_14111c2e0(self, a1);
    *(float*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18) + 0x44) = DAT_14371f6a0;
    t0 = *(uint64_t*)(self);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x170);
    r2 = FUN_1409b9eb0((uint8_t*)t1);
    *(uint8_t*)(self + 0x5c) = (uint8_t)0x0;
    *(float*)(self + 0x58) = r2;
}
}   // namespace f4m_141139700

// @f4 0x141139780
namespace f4m_141139780 {
void FUN_14111c2e0();
float FUN_1409b9eb0(void* object);

struct Nested
{
    uint8_t unknown000[0x170];
    void* unknown170;
};

struct Object
{
    Nested* nested;
    uint8_t unknown008[0x50];
    float value058;
    uint8_t flag05c;
};

void FUN_141139780(Object* object)
{
    FUN_14111c2e0();
    void* target = object->nested->unknown170;
    float result = FUN_1409b9eb0(target);
    object->flag05c = 0;
    object->value058 = result;
}
}   // namespace f4m_141139780

// @f4 0x1411397c0
namespace f4m_1411397c0 {
extern "C" void FUN_14111c2e0(void* self, void* arg);
extern "C" void FUN_14111a9d0(void* a, void* b, void* c);
extern "C" float DAT_14371f6a0;

struct Cls_1411397c0 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_1411397c0(Cls_1411397c0* self, void* arg)
{
    FUN_14111c2e0(self, arg);
    void* v0 = self->unk00;
    void* v18 = self->unk18;
    void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v0) + 0x170);
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v0) + 0x168);
    rdx = reinterpret_cast<uint8_t*>(rdx) + 0x18;
    r8 = reinterpret_cast<uint8_t*>(r8) + 0x58;
    FUN_14111a9d0(v18, rdx, r8);
    FUN_14111c2e0(self, arg);
    void* rax = self->unk18;
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rax) + 0x44) = DAT_14371f6a0;
}
}   // namespace f4m_1411397c0

// @f4 0x141139820
namespace f4m_141139820 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_141139820(char* rcx)
{
    return FUN_1411de2f0(rcx + 208, rcx);
}
}   // namespace f4m_141139820

// @f4 0x141139830
namespace f4m_141139830 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_141139830(char* rcx)
{
    return FUN_1411de2f0(rcx + 208, rcx);
}
}   // namespace f4m_141139830

// @f4 0x141139840
namespace f4m_141139840 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_141139840(char* rcx)
{
    return FUN_1411dd4b0(rcx + 280, rcx);
}
}   // namespace f4m_141139840

// @f4 0x141139850
namespace f4m_141139850 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_141139850(char* rcx)
{
    return FUN_1411de2f0(rcx + 152, rcx);
}
}   // namespace f4m_141139850

// @f4 0x141139860
namespace f4m_141139860 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_141139860(char* rcx)
{
    return FUN_1411de2f0(rcx + 152, rcx);
}
}   // namespace f4m_141139860

// @f4 0x141139870
namespace f4m_141139870 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_141139870(char* rcx)
{
    return FUN_1411dd4b0(rcx + 224, rcx);
}
}   // namespace f4m_141139870

// @f4 0x141139880
namespace f4m_141139880 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_141139880(char* rcx)
{
    return FUN_1411de2f0(rcx + 120, rcx);
}
}   // namespace f4m_141139880

// @f4 0x141139890
namespace f4m_141139890 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_141139890(char* rcx)
{
    return FUN_1411de2f0(rcx + 120, rcx);
}
}   // namespace f4m_141139890

// @f4 0x1411398a0
namespace f4m_1411398a0 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_1411398a0(char* rcx)
{
    return FUN_1411dd4b0(rcx + 192, rcx);
}
}   // namespace f4m_1411398a0

// @f4 0x1411398b0
namespace f4m_1411398b0 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_1411398b0(char* rcx)
{
    return FUN_1411de2f0(rcx + 64, rcx);
}
}   // namespace f4m_1411398b0

// @f4 0x1411398c0
namespace f4m_1411398c0 {
// src: reasoned name

void* FUN_1411de2f0(void*, void*);

void* FUN_1411398c0(char* rcx)
{
    return FUN_1411de2f0(rcx + 64, rcx);
}
}   // namespace f4m_1411398c0

// @f4 0x1411398d0
namespace f4m_1411398d0 {
// src: reasoned name

void* FUN_1411dd4b0(void*, void*);

void* FUN_1411398d0(char* rcx)
{
    return FUN_1411dd4b0(rcx + 136, rcx);
}
}   // namespace f4m_1411398d0

// @f4 0x1411398e0
namespace f4m_1411398e0 {
// Does nothing (an empty override or callback).
void FUN_1411398e0()
{
}
}   // namespace f4m_1411398e0

// @f4 0x1411398f0
namespace f4m_1411398f0 {
// Does nothing (an empty override or callback).
void FUN_1411398f0()
{
}
}   // namespace f4m_1411398f0

// @f4 0x141139900
namespace f4m_141139900 {
// Does nothing (an empty override or callback).
void FUN_141139900()
{
}
}   // namespace f4m_141139900

// @f4 0x141139910
namespace f4m_141139910 {
// Does nothing (an empty override or callback).
void FUN_141139910()
{
}
}   // namespace f4m_141139910

// @f4 0x141139920
namespace f4m_141139920 {
// Does nothing (an empty override or callback).
void FUN_141139920()
{
}
}   // namespace f4m_141139920

// @f4 0x141139930
namespace f4m_141139930 {
// Does nothing (an empty override or callback).
void FUN_141139930()
{
}
}   // namespace f4m_141139930

// @f4 0x141139940
namespace f4m_141139940 {
// Does nothing (an empty override or callback).
void FUN_141139940()
{
}
}   // namespace f4m_141139940

// @f4 0x141139950
namespace f4m_141139950 {
// Does nothing (an empty override or callback).
void FUN_141139950()
{
}
}   // namespace f4m_141139950

// @f4 0x141139960
namespace f4m_141139960 {
// Does nothing (an empty override or callback).
void FUN_141139960()
{
}
}   // namespace f4m_141139960

// @f4 0x141139970
namespace f4m_141139970 {
// Does nothing (an empty override or callback).
void FUN_141139970()
{
}
}   // namespace f4m_141139970

// @f4 0x141139980
namespace f4m_141139980 {
// Does nothing (an empty override or callback).
void FUN_141139980()
{
}
}   // namespace f4m_141139980

// @f4 0x141139990
namespace f4m_141139990 {
// Does nothing (an empty override or callback).
void FUN_141139990()
{
}
}   // namespace f4m_141139990

// @f4 0x1411399a0
namespace f4m_1411399a0 {
// Does nothing (an empty override or callback).
void FUN_1411399a0()
{
}
}   // namespace f4m_1411399a0

// @f4 0x1411399b0
namespace f4m_1411399b0 {
// Does nothing (an empty override or callback).
void FUN_1411399b0()
{
}
}   // namespace f4m_1411399b0

// @f4 0x1411399c0
namespace f4m_1411399c0 {
// Does nothing (an empty override or callback).
void FUN_1411399c0()
{
}
}   // namespace f4m_1411399c0

// @f4 0x1411399d0
namespace f4m_1411399d0 {
extern "C" bool FUN_1411eda30(void* self, void* arg);
extern "C" void* FUN_14111f9c0(void* sink);
extern "C" void FUN_141125d70(void* self, void* arg);
extern "C" void* FUN_14111fcd0(void* sink);
extern "C" void FUN_14111c840(void* self, void* arg);

struct Cls_1411399d0 {
    uint8_t unk00[0x168];
    uint8_t unk168[0x30];
    uint8_t unk198[0x8];
};

extern "C" bool FUN_1411399d0(Cls_1411399d0* self, void* sink)
{
    bool result = FUN_1411eda30(self, sink);
    if (result) {
        void* p1 = FUN_14111f9c0(sink);
        if (p1 != nullptr) {
            FUN_141125d70(p1, &self->unk168);
        }
        void* p2 = FUN_14111fcd0(sink);
        if (p2 != nullptr) {
            FUN_14111c840(p2, &self->unk198);
        }
    }
    return result;
}
}   // namespace f4m_1411399d0

// @f4 0x141139a40
namespace f4m_141139a40 {
// Layout of the combat pathing request: only the policy subobjects this method touches are named.
// src: RTTI, ?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank
struct CombatPathingRequest {
    char reserved[0x168];
    void* goalPolicy;   // +0x168
    char reserved2[0x30];
    void* searchPolicy; // +0x1a0
};

bool FUN_1411eda30(void* a1, void* a2);
void* FUN_14111fa30(void* a1);
void FUN_141125de0(void* a1, void* a2);
void* FUN_14111fd40(void* a1);
void FUN_14111c840(void* a1, void* a2);

bool FUN_141139a40(void* self, void* arg)
{
    CombatPathingRequest* request = (CombatPathingRequest*)self;
    const bool ok = FUN_1411eda30(self, arg);
    if (ok) {
        void* goal = FUN_14111fa30(arg);
        if (goal) {
            FUN_141125de0(goal, &request->goalPolicy);
        }
        void* search = FUN_14111fd40(arg);
        if (search) {
            FUN_14111c840(search, &request->searchPolicy);
        }
    }
    return ok;
}
}   // namespace f4m_141139a40

// @f4 0x141139ab0
namespace f4m_141139ab0 {
// src: reasoned name unknown; kept as the placeholder.

// Four packed values of the goal policy.
struct GoalValues141139ab0 {
    GoalValues141139ab0& operator=(const GoalValues141139ab0& arOther)
    {
        uiA = arOther.uiA;
        uiB = arOther.uiB;
        uiC = arOther.uiC;
        uiD = arOther.uiD;
        return *this;
    }
    uint32_t uiA;
    uint32_t uiB;
    uint32_t uiC;
    uint32_t uiD;
};

// The settings of the flank-distant goal policy.
struct CombatPathingGoalPolicyFlankDistant {
    CombatPathingGoalPolicyFlankDistant& operator=(const CombatPathingGoalPolicyFlankDistant& arOther)
    {
        uiTarget = arOther.uiTarget;
        uiX = arOther.uiX;
        uiY = arOther.uiY;
        uiZ = arOther.uiZ;
        Values = arOther.Values;
        return *this;
    }

    uint64_t uiTarget;
    uint32_t uiX;
    uint32_t uiY;
    uint32_t uiZ;
    GoalValues141139ab0 Values;
};

// The settings of the standard search policy.
class CombatPathingSearchPolicyStandard {
public:
    uint64_t auiData[3];
};

class CombatNavmeshSearch {
public:
    template <class T>
    T* GetSearchPolicy();
};

template <>
CombatPathingSearchPolicyStandard* CombatNavmeshSearch::GetSearchPolicy<CombatPathingSearchPolicyStandard>();

struct Request141139ab0;

bool FUN_1411eda30(Request141139ab0* apRequest, CombatNavmeshSearch* apSearch);
CombatPathingGoalPolicyFlankDistant* FUN_14111faa0(CombatNavmeshSearch* apSearch);

// A pathing request that carries its goal and search policy settings.
struct Request141139ab0 {
    uint8_t unk000[0x168];
    CombatPathingGoalPolicyFlankDistant GoalPolicy;
    CombatPathingSearchPolicyStandard SearchPolicy;

    bool FUN_141139ab0(CombatNavmeshSearch* apSearch);
};

// Sets the search up, then copies this request's policy settings into the search's policies.
bool Request141139ab0::FUN_141139ab0(CombatNavmeshSearch* apSearch)
{
    bool bResult = FUN_1411eda30(this, apSearch);
    if (bResult) {
        if (CombatPathingGoalPolicyFlankDistant* pGoal = FUN_14111faa0(apSearch))
            *pGoal = GoalPolicy;
        if (CombatPathingSearchPolicyStandard* pSearch = apSearch->GetSearchPolicy<CombatPathingSearchPolicyStandard>())
            *pSearch = SearchPolicy;
    }
    return bResult;
}
}   // namespace f4m_141139ab0

// @f4 0x141139e20
namespace f4m_141139e20 {
// src: reasoned name

void* FUN_141139b80(void*, void*);

void* FUN_141139e20(char* rcx)
{
    return FUN_141139b80(rcx + 272, rcx);
}
}   // namespace f4m_141139e20

// @f4 0x141139e30
namespace f4m_141139e30 {
// src: reasoned name

void* FUN_141139c60(void*, void*);

void* FUN_141139e30(char* rcx)
{
    return FUN_141139c60(rcx + 272, rcx);
}
}   // namespace f4m_141139e30

// @f4 0x141139e40
namespace f4m_141139e40 {
// src: reasoned name

void* FUN_141139d40(void*, void*);

void* FUN_141139e40(char* rcx)
{
    return FUN_141139d40(rcx + 208, rcx);
}
}   // namespace f4m_141139e40

// @f4 0x141139e50
namespace f4m_141139e50 {
// src: reasoned name

void* FUN_141139b80(void*, void*);

void* FUN_141139e50(char* rcx)
{
    return FUN_141139b80(rcx + 216, rcx);
}
}   // namespace f4m_141139e50

// @f4 0x141139e60
namespace f4m_141139e60 {
// src: reasoned name

void* FUN_141139c60(void*, void*);

void* FUN_141139e60(char* rcx)
{
    return FUN_141139c60(rcx + 216, rcx);
}
}   // namespace f4m_141139e60

// @f4 0x141139e70
namespace f4m_141139e70 {
// src: reasoned name

void* FUN_141139d40(void*, void*);

void* FUN_141139e70(char* rcx)
{
    return FUN_141139d40(rcx + 152, rcx);
}
}   // namespace f4m_141139e70

// @f4 0x141139e80
namespace f4m_141139e80 {
// src: reasoned name

void* FUN_141139b80(void*, void*);

void* FUN_141139e80(char* rcx)
{
    return FUN_141139b80(rcx + 184, rcx);
}
}   // namespace f4m_141139e80

// @f4 0x141139e90
namespace f4m_141139e90 {
// src: reasoned name

void* FUN_141139c60(void*, void*);

void* FUN_141139e90(char* rcx)
{
    return FUN_141139c60(rcx + 184, rcx);
}
}   // namespace f4m_141139e90

// @f4 0x141139ea0
namespace f4m_141139ea0 {
// src: reasoned name

void* FUN_141139d40(void*, void*);

void* FUN_141139ea0(char* rcx)
{
    return FUN_141139d40(rcx + 120, rcx);
}
}   // namespace f4m_141139ea0

// @f4 0x141139eb0
namespace f4m_141139eb0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void FUN_141139eb0();
};

void FUN_141139b80(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::FUN_141139eb0()
{
    FUN_141139b80(&member, this);
}
}   // namespace f4m_141139eb0

// @f4 0x141139ec0
namespace f4m_141139ec0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x80.  src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void FUN_141139ec0();
};

void FUN_141139c60(Member* member, Owner* owner);

// Lets the member act on its owner.
void Owner::FUN_141139ec0()
{
    FUN_141139c60(&member, this);
}
}   // namespace f4m_141139ec0

// @f4 0x141139ed0
namespace f4m_141139ed0 {
// src: reasoned name

void* FUN_141139d40(void*, void*);

void* FUN_141139ed0(char* rcx)
{
    return FUN_141139d40(rcx + 64, rcx);
}
}   // namespace f4m_141139ed0

// @f4 0x141139ee0
namespace f4m_141139ee0 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool FUN_141139ee0(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_141139ee0

// @f4 0x141139f30
namespace f4m_141139f30 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool FUN_141139f30(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_141139f30

// @f4 0x141139f80
namespace f4m_141139f80 {
struct Path;

class PathPolicy {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual bool IsComplete(Path* path);
};

struct Path {
    bool FUN_141139f80();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    void* result;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    PathPolicy* policy;
};

// Whether the path is done: it already has a result, or its policy says so.
bool Path::FUN_141139f80()
{
    bool done = result != 0;
    if (!done) {
        if (policy->IsComplete(this)) {
            done = true;
        }
    }
    return done;
}
}   // namespace f4m_141139f80

// @f4 0x141139fd0
namespace f4m_141139fd0 {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool FUN_141139fd0(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace f4m_141139fd0
