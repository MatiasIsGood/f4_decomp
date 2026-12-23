// src/f4staging/f4blk_1410a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1410ae0e0
namespace f4m_1410ae0e0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410ae0e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410ae0e0

// @f4 0x1410ae130
namespace f4m_1410ae130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410ae130(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410ae130

// @f4 0x1410ae180
namespace f4m_1410ae180 {
extern void* DAT_1458d0a90;
extern float DAT_1437cd160;
extern float DAT_145ad87c0;

struct ScalarSource_180_1410ae180 {
    uint32_t unk00;
    float value;
    float scale;
};

ScalarSource_180_1410ae180* FUN_141d6e840(void* owner);

void FUN_1410ae180()
{
    void* owner = *(void**)DAT_1458d0a90;
    ScalarSource_180_1410ae180* source = FUN_141d6e840(owner);
    DAT_145ad87c0 = -(DAT_1437cd160 * source->scale);
}
}   // namespace f4m_1410ae180

// @f4 0x1410ae830
namespace f4m_1410ae830 {
struct Pair_1410ae830
{
    float a;
    float b;
};

class Object_1410ae830;
float FUN_140d86660(Object_1410ae830* self);

class Object_1410ae830
{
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
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual Pair_1410ae830* GetPair(void* out);

    float FUN_1410ae830();
    float FUN_1403f8540();

    char pad08[0x1a - 8];
    uint8_t type;       // 0x1a
};

float Object_1410ae830::FUN_1410ae830()
{
    Object_1410ae830* cast = type == 0x41 ? this : 0;
    if (cast)
        return FUN_140d86660(cast);
    char buffer[16];
    Pair_1410ae830* pair = GetPair(buffer);
    return FUN_1403f8540() * pair->b;
}
}   // namespace f4m_1410ae830

// @f4 0x1410ae890
namespace f4m_1410ae890 {
struct Vec_1410ae890 { float x, y, z, w; };
struct Vec2_1410ae890 { float pad; float value; };

struct Data_1410ae890
{
    char pad[0x1c];
    float a;
    char pad2[8];
    float b;
};

struct Inner_1410ae890
{
    char pad[0x220];
    char pad2[0x220];
};

struct Mover_1410ae890
{
    char pad[0x440];
    uint8_t flag;
};

class Form_1410ae890
{
public:
    virtual ~Form_1410ae890() {}
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual void v59() {}
    virtual void v60() {}
    virtual void v61() {}
    virtual void v62() {}
    virtual void v63() {}
    virtual void v64() {}
    virtual void v65() {}
    virtual void v66() {}
    virtual void v67() {}
    virtual void v68() {}
    virtual void v69() {}
    virtual void v70() {}
    virtual void v71() {}
    virtual void v72() {}
    virtual void v73() {}
    virtual void v74() {}
    virtual void v75() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void v78() {}
    virtual void v79() {}
    virtual void v80() {}
    virtual void v81() {}
    virtual void v82() {}
    virtual void v83() {}
    virtual void v84() {}
    virtual void v85() {}
    virtual void v86() {}
    virtual void v87() {}
    virtual void v88() {}
    virtual void v89() {}
    virtual void v90() {}
    virtual void v91() {}
    virtual void v92() {}
    virtual void v93() {}
    virtual void v94() {}
    virtual void v95() {}
    virtual void v96() {}
    virtual void v97() {}
    virtual void v98() {}
    virtual void v99() {}
    virtual void v100() {}
    virtual void v101() {}
    virtual void v102() {}
    virtual void v103() {}
    virtual void v104() {}
    virtual void v105() {}
    virtual void v106() {}
    virtual void v107() {}
    virtual void v108() {}
    virtual void v109() {}
    virtual void v110() {}
    virtual void v111() {}
    virtual void v112() {}
    virtual void v113() {}
    virtual void v114() {}
    virtual void v115() {}
    virtual void v116() {}
    virtual void v117() {}
    virtual void v118() {}
    virtual void v119() {}
    virtual void v120() {}
    virtual void v121() {}
    virtual void v122() {}
    virtual void v123() {}
    virtual void v124() {}
    virtual void v125() {}
    virtual void v126() {}
    virtual void v127() {}
    virtual void v128() {}
    virtual void v129() {}
    virtual void v130() {}
    virtual void v131() {}
    virtual void v132() {}
    virtual void v133() {}
    virtual void v134() {}
    virtual void v135() {}
    virtual void v136() {}
    virtual void v137() {}
    virtual void v138() {}
    virtual void v139() {}
    virtual void v140() {}
    virtual void v141() {}
    virtual void v142() {}
    virtual void v143() {}
    virtual void v144() {}
    virtual void v145() {}
    virtual void v146() {}
    virtual Vec2_1410ae890* GetVec(Vec_1410ae890* out);

    char pad[0x18 - 8];
    char pad3[2];
    uint8_t formType;

    float FUN_1410ae890();
};

char* FUN_140d73a00(void* actor);
float FUN_140d86660(void* actor);
float FUN_1403f8540(void* form);

float Form_1410ae890::FUN_1410ae890()
{
    Form_1410ae890* actor = formType == 0x41 ? this : 0;
    if (actor) {
        char* mover = FUN_140d73a00(actor);
        if (mover) {
            Data_1410ae890* d;
            if (*(uint8_t*)(mover + 0x440))
                d = (Data_1410ae890*)(mover + 0x220);
            else
                d = (Data_1410ae890*)(mover + 0x1f0);
            return d->b + d->a;
        }
        return FUN_140d86660(actor);
    }
    Vec_1410ae890 tmp;
    Vec2_1410ae890* r = GetVec(&tmp);
    return FUN_1403f8540(this) * r->value;
}
}   // namespace f4m_1410ae890

// @f4 0x1410ae940
namespace f4m_1410ae940 {
class Actor;

float FUN_140d86660(const Actor* apActor);

class TESObjectREFR {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual NiPoint3 GetBoundHalfExtents() const;

    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t cFormType;
    uint8_t unk1B;

    float GetScale() const;
};

class Actor : public TESObjectREFR {
};

class CombatUtilities {
public:
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
};

static inline float GetRefExtent(const TESObjectREFR* apRef) {
    if (apRef) {
        const Actor* pActor = (apRef->cFormType == 0x41) ? static_cast<const Actor*>(apRef) : 0;
        if (pActor) {
            return FUN_140d86660(pActor);
        }
        return apRef->GetBoundHalfExtents().y * apRef->GetScale();
    }
    return 0.0f;
}

// src: PC_PDB_2019 0x1410ae940
float CombatUtilities::GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget) {
    float fAttacker = GetRefExtent(apAttacker);
    float fTarget = GetRefExtent(apTarget);
    return fTarget + fAttacker;
}
}   // namespace f4m_1410ae940

// @f4 0x1410aea20
namespace f4m_1410aea20 {
// src: reasoned
struct Object_1410aea20
{
    float FUN_1410aea20(Object_1410aea20* other);
    float FUN_140d86660();
};

// The object's value plus the other's (0 when there is no other).
float Object_1410aea20::FUN_1410aea20(Object_1410aea20* other)
{
    float extra = other ? other->FUN_140d86660() : 0.0f;
    return FUN_140d86660() + extra;
}
}   // namespace f4m_1410aea20

// @f4 0x1410aea60
namespace f4m_1410aea60 {
extern "C" float FUN_1410ae890(void* self);

extern "C" float FUN_1410aea60(void* a, void* b)
{
    float xmm7;
    if (a != nullptr) {
        xmm7 = FUN_1410ae890(a);
    } else {
        xmm7 = 0.0f;
    }
    float xmm6 = 0.0f;
    if (b != nullptr) {
        xmm6 = FUN_1410ae890(b);
    }
    return xmm6 + xmm7;
}
}   // namespace f4m_1410aea60

// @f4 0x1410aed20
namespace f4m_1410aed20 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    float x;
    float y;
    float z;

    __forceinline NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

class TESObjectREFR {
public:
    uint8_t pad00[0xd0];
    NiPoint3 pos;
};

enum ACTOR_LOS_LOCATION { kDefault = 0 };

class CombatUtilities {
public:
    static NiPoint3 GetTargetAttackLocation(TESObjectREFR* target, ACTOR_LOS_LOCATION loc);
};

extern "C" NiPoint3* FUN_1410aed20(NiPoint3* out, TESObjectREFR* target, ACTOR_LOS_LOCATION loc) {
    *out = CombatUtilities::GetTargetAttackLocation(target, loc) - target->pos;
    return out;
}
}   // namespace f4m_1410aed20

// @f4 0x1410aed90
namespace f4m_1410aed90 {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
};

// Four-lane point kept in an SSE register.
struct NiPoint3A {
    union {
        __m128 v;
        struct {
            float x, y, z;
        };
    };

    NiPoint3A() {}

    NiPoint3A(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
    }

    NiPoint3A operator+(const NiPoint3A& other) const
    {
        NiPoint3A result;
        result.v = _mm_add_ps(v, other.v);
        return result;
    }
};

struct PositionedForm;

// Virtual table of the form: bounds corners at slots 147/148, own position lookup at slot 275.
struct PositionedFormVtbl {
    void* slots0[147];
    const NiPoint3* (*GetBoundLow)(PositionedForm* self, NiPoint3* out);   // 498
    const NiPoint3* (*GetBoundHigh)(PositionedForm* self, NiPoint3* out);   // 4a0
    void* slots149[126];
    const NiPoint3* (*GetLookupPosition)(PositionedForm* self, NiPoint3* out, int mode);   // 898
};

// Reference whose form type 0x41 carries its own position lookup.
struct PositionedForm {
    PositionedFormVtbl* vtbl;
    char pad08[0x12];
    unsigned char formType;
    char pad1B[0xb5];
    NiPoint3A position;
};

// Returns the centre of a form: type 0x41 asks the form itself (mode 3 when none is given),
// others take the middle of their bounds plus their position.
// src: reasoned name (FUN_ placeholder until the owning class is known)
NiPoint3 FUN_1410aed90(PositionedForm* form, int mode)
{
    PositionedForm* typed = form->formType == 0x41 ? form : 0;
    if (typed) {
        NiPoint3 scratch;
        const NiPoint3& found = *typed->vtbl->GetLookupPosition(typed, &scratch, mode ? mode : 3);
        return NiPoint3(found.x, found.y, found.z);
    }
    NiPoint3A centre;
    {
        NiPoint3 lowScratch;
        NiPoint3 highScratch;
        centre = (*form->vtbl->GetBoundHigh(form, &highScratch) + *form->vtbl->GetBoundLow(form, &lowScratch)) * 0.5f;
    }
    NiPoint3A sum = form->position + centre;
    return NiPoint3(sum.x, sum.y, sum.z);
}
}   // namespace f4m_1410aed90

// @f4 0x1410aeed0
namespace f4m_1410aeed0 {
// src: Coordinates of the zero vector returned when there is no target.
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

enum ACTOR_LOS_LOCATION : int; // src: PC_PDB_2019 0x1410aeed0

// src: PC_PDB_2019 0x14040c4f0
// The preceding virtual declarations preserve the position of GetLinearVelocity.
class TESObjectREFR {
public:
    virtual void UnmappedVirtual000();
    virtual void UnmappedVirtual001();
    virtual void UnmappedVirtual002();
    virtual void UnmappedVirtual003();
    virtual void UnmappedVirtual004();
    virtual void UnmappedVirtual005();
    virtual void UnmappedVirtual006();
    virtual void UnmappedVirtual007();
    virtual void UnmappedVirtual008();
    virtual void UnmappedVirtual009();
    virtual void UnmappedVirtual010();
    virtual void UnmappedVirtual011();
    virtual void UnmappedVirtual012();
    virtual void UnmappedVirtual013();
    virtual void UnmappedVirtual014();
    virtual void UnmappedVirtual015();
    virtual void UnmappedVirtual016();
    virtual void UnmappedVirtual017();
    virtual void UnmappedVirtual018();
    virtual void UnmappedVirtual019();
    virtual void UnmappedVirtual020();
    virtual void UnmappedVirtual021();
    virtual void UnmappedVirtual022();
    virtual void UnmappedVirtual023();
    virtual void UnmappedVirtual024();
    virtual void UnmappedVirtual025();
    virtual void UnmappedVirtual026();
    virtual void UnmappedVirtual027();
    virtual void UnmappedVirtual028();
    virtual void UnmappedVirtual029();
    virtual void UnmappedVirtual030();
    virtual void UnmappedVirtual031();
    virtual void UnmappedVirtual032();
    virtual void UnmappedVirtual033();
    virtual void UnmappedVirtual034();
    virtual void UnmappedVirtual035();
    virtual void UnmappedVirtual036();
    virtual void UnmappedVirtual037();
    virtual void UnmappedVirtual038();
    virtual void UnmappedVirtual039();
    virtual void UnmappedVirtual040();
    virtual void UnmappedVirtual041();
    virtual void UnmappedVirtual042();
    virtual void UnmappedVirtual043();
    virtual void UnmappedVirtual044();
    virtual void UnmappedVirtual045();
    virtual void UnmappedVirtual046();
    virtual void UnmappedVirtual047();
    virtual void UnmappedVirtual048();
    virtual void UnmappedVirtual049();
    virtual void UnmappedVirtual050();
    virtual void UnmappedVirtual051();
    virtual void UnmappedVirtual052();
    virtual void UnmappedVirtual053();
    virtual void UnmappedVirtual054();
    virtual void UnmappedVirtual055();
    virtual void UnmappedVirtual056();
    virtual void UnmappedVirtual057();
    virtual void UnmappedVirtual058();
    virtual void UnmappedVirtual059();
    virtual void UnmappedVirtual060();
    virtual void UnmappedVirtual061();
    virtual void UnmappedVirtual062();
    virtual void UnmappedVirtual063();
    virtual void UnmappedVirtual064();
    virtual void UnmappedVirtual065();
    virtual void UnmappedVirtual066();
    virtual void UnmappedVirtual067();
    virtual void UnmappedVirtual068();
    virtual void UnmappedVirtual069();
    virtual void UnmappedVirtual070();
    virtual void UnmappedVirtual071();
    virtual void UnmappedVirtual072();
    virtual void UnmappedVirtual073();
    virtual void UnmappedVirtual074();
    virtual void UnmappedVirtual075();
    virtual void UnmappedVirtual076();
    virtual void UnmappedVirtual077();
    virtual void UnmappedVirtual078();
    virtual void UnmappedVirtual079();
    virtual void UnmappedVirtual080();
    virtual void UnmappedVirtual081();
    virtual void UnmappedVirtual082();
    virtual void UnmappedVirtual083();
    virtual void UnmappedVirtual084();
    virtual void UnmappedVirtual085();
    virtual void UnmappedVirtual086();
    virtual void UnmappedVirtual087();
    virtual void UnmappedVirtual088();
    virtual void UnmappedVirtual089();
    virtual void UnmappedVirtual090();
    virtual void UnmappedVirtual091();
    virtual void UnmappedVirtual092();
    virtual void UnmappedVirtual093();
    virtual void UnmappedVirtual094();
    virtual void UnmappedVirtual095();
    virtual void UnmappedVirtual096();
    virtual void UnmappedVirtual097();
    virtual void UnmappedVirtual098();
    virtual void UnmappedVirtual099();
    virtual void UnmappedVirtual100();
    virtual void UnmappedVirtual101();
    virtual void UnmappedVirtual102();
    virtual void UnmappedVirtual103();
    virtual void UnmappedVirtual104();
    virtual void UnmappedVirtual105();
    virtual void UnmappedVirtual106();
    virtual void UnmappedVirtual107();
    virtual void UnmappedVirtual108();
    virtual void UnmappedVirtual109();
    virtual void UnmappedVirtual110();
    virtual void UnmappedVirtual111();
    virtual void UnmappedVirtual112();
    virtual void UnmappedVirtual113();
    virtual void UnmappedVirtual114();
    virtual void UnmappedVirtual115();
    virtual void UnmappedVirtual116();
    virtual void UnmappedVirtual117();
    virtual void UnmappedVirtual118();
    virtual void UnmappedVirtual119();
    virtual void UnmappedVirtual120();
    virtual void UnmappedVirtual121();
    virtual void UnmappedVirtual122();
    virtual void UnmappedVirtual123();
    virtual void UnmappedVirtual124();
    virtual void UnmappedVirtual125();
    virtual void UnmappedVirtual126();
    virtual void UnmappedVirtual127();
    virtual void UnmappedVirtual128();
    virtual void UnmappedVirtual129();
    virtual void UnmappedVirtual130();
    virtual void UnmappedVirtual131();
    virtual void UnmappedVirtual132();
    virtual void UnmappedVirtual133();
    virtual void UnmappedVirtual134();
    virtual void UnmappedVirtual135();
    virtual void UnmappedVirtual136();
    virtual void UnmappedVirtual137();
    virtual void UnmappedVirtual138();
    virtual void UnmappedVirtual139();
    virtual void UnmappedVirtual140();
    virtual void UnmappedVirtual141();
    virtual void UnmappedVirtual142();
    virtual void UnmappedVirtual143();
    virtual void UnmappedVirtual144();
    virtual void UnmappedVirtual145();
    virtual void UnmappedVirtual146();
    virtual void UnmappedVirtual147();
    virtual void UnmappedVirtual148();
    virtual void UnmappedVirtual149();
    virtual void UnmappedVirtual150();
    virtual void UnmappedVirtual151();
    virtual void UnmappedVirtual152();
    virtual void UnmappedVirtual153();
    virtual void UnmappedVirtual154();
    virtual void UnmappedVirtual155();
    virtual void UnmappedVirtual156();
    virtual void UnmappedVirtual157();
    virtual void UnmappedVirtual158();
    virtual void UnmappedVirtual159();
    virtual void UnmappedVirtual160();
    virtual void UnmappedVirtual161();
    virtual void UnmappedVirtual162();
    virtual void UnmappedVirtual163();
    virtual void UnmappedVirtual164();
    virtual void UnmappedVirtual165();
    virtual void UnmappedVirtual166();
    virtual void UnmappedVirtual167();
    virtual void UnmappedVirtual168();
    virtual void UnmappedVirtual169();
    virtual void UnmappedVirtual170();
    virtual void UnmappedVirtual171();
    virtual void GetLinearVelocity(NiPoint3& velocity) const;
};

// The vector return storage and argument copies are passed indirectly.
void FUN_1410aed90(NiPoint3& result, TESObjectREFR* target, ACTOR_LOS_LOCATION location);
void FUN_1410af320(NiPoint3& result, NiPoint3& startCopy, NiPoint3& targetCopy, NiPoint3& velocityCopy,
    float speed, float gravity, bool useHighArc);
void FUN_1410af070(NiPoint3& result, NiPoint3& startCopy, NiPoint3& projectedCopy);

// src: PC_PDB_2019 0x1410aeed0
// Q14: Reuse the attack-location and projection storage after copying their coordinates.
NiPoint3* FUN_1410aeed0(NiPoint3* result, const NiPoint3& startLocation, TESObjectREFR* target,
    float speed, float gravity, ACTOR_LOS_LOCATION location)
{
    if (!target) {
        result->x = DAT_145c08da0;
        result->y = DAT_145c08da4;
        result->z = DAT_145c08da8;
        return result;
    }

    // The caller-owned argument copies are aligned for indirect passing.
    struct ProjectionScratch {
        __declspec(align(16)) NiPoint3 velocity;
        __declspec(align(16)) NiPoint3 startCopy;
        __declspec(align(16)) NiPoint3 velocityCopy;
        __declspec(align(16)) NiPoint3 targetCopy;
        __declspec(align(16)) NiPoint3 projected;
    } scratch;

    target->GetLinearVelocity(scratch.velocity);
    FUN_1410aed90(scratch.startCopy, target, location);
    scratch.velocityCopy.x = scratch.velocity.x;
    scratch.velocityCopy.y = scratch.velocity.y;
    scratch.velocityCopy.z = scratch.velocity.z;

    scratch.targetCopy.x = scratch.startCopy.x;
    scratch.targetCopy.y = scratch.startCopy.y;
    scratch.targetCopy.z = scratch.startCopy.z;

    scratch.startCopy.x = startLocation.x;
    scratch.startCopy.y = startLocation.y;
    scratch.startCopy.z = startLocation.z;

    const float startZ = startLocation.z;
    const float startY = startLocation.y;
    const float startX = startLocation.x;
    FUN_1410af320(scratch.projected, scratch.startCopy, scratch.targetCopy, scratch.velocityCopy, speed, gravity, false);

    scratch.targetCopy.x = scratch.projected.x;
    scratch.targetCopy.y = scratch.projected.y;
    scratch.targetCopy.z = scratch.projected.z;
    scratch.projected.x = startX;
    scratch.projected.y = startY;
    scratch.projected.z = startZ;
    FUN_1410af070(*result, scratch.projected, scratch.targetCopy);
    return result;
}
}   // namespace f4m_1410aeed0
