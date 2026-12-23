// src/f4staging/f4blk_140ef0000_c_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140efc210
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140efc210 {
#define NIPOINT3_SPECIAL_MEMBERS


class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float w;
};

class PlayerCharacter;
class NiCamera;

class HandleRefObject {
public:
    virtual void slot0();
    virtual void DeleteThis();
    unsigned refCount;
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&refCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR {
public:
    char pad[0x20];
    HandleRefObject refObj;
    char pad2[0xd0 - 0x20 - sizeof(HandleRefObject)];
    NiPoint3 location;
};

extern void FUN_140db71e0(PlayerCharacter const *self, class NiPoint3 & arAimVector);
extern void FUN_141bacca0(NiCamera const *self, float fVx, float fVy, class NiPoint3 & kOrigin, class NiPoint3 & kDir);
extern float FUN_140effe20(class NiPoint3 const & arLocation, class NiPoint3 const & arVector, bool abProjectileLOS);
extern bool FUN_140dab700(PlayerCharacter const *self, class NiPoint3 const & arPoint, float afFOV);
extern float FUN_14040f6f0(PlayerCharacter const *self, TESObjectREFR const * apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight);
extern bool FUN_140e05100(PlayerCharacter *self, int aeGunState);
extern void FUN_140f00090(bool abEnteringCover);

struct SmartPtr_14000ac90;
__declspec(noalias) bool ResolveHandle_14000ac90(const unsigned *, SmartPtr_14000ac90 &);
struct SmartPtr_14000ac90 {
    TESObjectREFR *p;
    __forceinline SmartPtr_14000ac90(const unsigned *ahHandle) : p(0) { ResolveHandle_14000ac90(ahHandle, *this); }
};

struct CamHolder {
    char pad[0x140];
    NiCamera *camera;
};
extern CamHolder *DAT_145aa4358;
struct Flag40 {
    char pad[0x40];
    int value;
};
extern Flag40 *DAT_1458e2a30;
struct DialogueData {
    char pad[0x14];
    unsigned handle;
    char pad2[0x4c - 0x18];
    bool active;
};
extern DialogueData *DAT_1458ceb30;
extern float DAT_143729048;
extern float DAT_142c48d60;
extern float DAT_143729150;
extern float DAT_145ac8d74;
extern const float DAT_143729168;
extern float DAT_143729060;
extern float DAT_143729078;

struct PlayerCoverData {
    NiPoint3 coverLocation;
    NiPoint3 peekLocation;
    float peekTimer;
    float updateTimer;
    float blockedTimer;
    int peekState;
    bool gunBlocked;
};

class GraphHolder {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16();
    virtual bool GetVar(unsigned id, bool *out);
};

struct ActorStateFlags2 {
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

class PlayerCharacter {
public:
    virtual void slot000();
    virtual void slot001();
    virtual void slot002();
    virtual void slot003();
    virtual void slot004();
    virtual void slot005();
    virtual void slot006();
    virtual void slot007();
    virtual void slot008();
    virtual void slot009();
    virtual void slot010();
    virtual void slot011();
    virtual void slot012();
    virtual void slot013();
    virtual void slot014();
    virtual void slot015();
    virtual void slot016();
    virtual void slot017();
    virtual void slot018();
    virtual void slot019();
    virtual void slot020();
    virtual void slot021();
    virtual void slot022();
    virtual void slot023();
    virtual void slot024();
    virtual void slot025();
    virtual void slot026();
    virtual void slot027();
    virtual void slot028();
    virtual void slot029();
    virtual void slot030();
    virtual void slot031();
    virtual void slot032();
    virtual void slot033();
    virtual void slot034();
    virtual void slot035();
    virtual void slot036();
    virtual void slot037();
    virtual void slot038();
    virtual void slot039();
    virtual void slot040();
    virtual void slot041();
    virtual void slot042();
    virtual void slot043();
    virtual void slot044();
    virtual void slot045();
    virtual void slot046();
    virtual void slot047();
    virtual void slot048();
    virtual void slot049();
    virtual void slot050();
    virtual void slot051();
    virtual void slot052();
    virtual void slot053();
    virtual void slot054();
    virtual void slot055();
    virtual void slot056();
    virtual void slot057();
    virtual void slot058();
    virtual void slot059();
    virtual void slot060();
    virtual void slot061();
    virtual void slot062();
    virtual void slot063();
    virtual void slot064();
    virtual void slot065();
    virtual void slot066();
    virtual void slot067();
    virtual void slot068();
    virtual void slot069();
    virtual void slot070();
    virtual void slot071();
    virtual void slot072();
    virtual void slot073();
    virtual void slot074();
    virtual void slot075();
    virtual void slot076();
    virtual void slot077();
    virtual void slot078();
    virtual void slot079();
    virtual void slot080();
    virtual void slot081();
    virtual void slot082();
    virtual void slot083();
    virtual void slot084();
    virtual void slot085();
    virtual void slot086();
    virtual void slot087();
    virtual void slot088();
    virtual void slot089();
    virtual void slot090();
    virtual void slot091();
    virtual void slot092();
    virtual void slot093();
    virtual void slot094();
    virtual void slot095();
    virtual void slot096();
    virtual void slot097();
    virtual void slot098();
    virtual void slot099();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void slot123();
    virtual void slot124();
    virtual void slot125();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual void slot133();
    virtual void slot134();
    virtual void slot135();
    virtual void slot136();
    virtual void slot137();
    virtual void slot138();
    virtual void slot139();
    virtual void slot140();
    virtual void slot141();
    virtual void slot142();
    virtual void slot143();
    virtual void slot144();
    virtual void slot145();
    virtual void slot146();
    virtual void slot147();
    virtual void slot148();
    virtual void slot149();
    virtual void slot150();
    virtual void slot151();
    virtual void slot152();
    virtual void slot153();
    virtual void slot154();
    virtual void slot155();
    virtual void slot156();
    virtual void slot157();
    virtual void slot158();
    virtual void slot159();
    virtual void slot160();
    virtual void slot161();
    virtual void slot162();
    virtual void slot163();
    virtual void slot164();
    virtual void slot165();
    virtual void slot166();
    virtual void slot167();
    virtual void slot168();
    virtual void slot169();
    virtual void slot170();
    virtual void slot171();
    virtual void slot172();
    virtual void slot173();
    virtual void slot174();
    virtual void slot175();
    virtual void slot176();
    virtual void slot177();
    virtual void slot178();
    virtual void slot179();
    virtual void slot180();
    virtual void slot181();
    virtual void slot182();
    virtual void slot183();
    virtual void slot184();
    virtual void slot185();
    virtual void slot186();
    virtual void slot187();
    virtual void slot188();
    virtual void slot189();
    virtual void slot190();
    virtual void slot191();
    virtual void slot192();
    virtual void slot193();
    virtual void slot194();
    virtual void slot195();
    virtual void slot196();
    virtual void slot197();
    virtual void slot198();
    virtual void slot199();
    virtual void slot200();
    virtual void slot201();
    virtual void slot202();
    virtual void slot203();
    virtual void slot204();
    virtual void slot205();
    virtual void slot206();
    virtual void slot207();
    virtual void slot208();
    virtual void slot209();
    virtual void slot210();
    virtual void slot211();
    virtual void slot212();
    virtual void slot213();
    virtual void slot214();
    virtual void slot215();
    virtual void slot216();
    virtual void slot217();
    virtual void slot218();
    virtual void slot219();
    virtual void slot220();
    virtual float Slot221();
    char pad0[0x48 - 8];
    GraphHolder holder;
    char pad0b[0xd0 - 0x48 - sizeof(void*)];
    NiPoint3A location;
    char pad1[0x134 - 0xe0];
    ActorStateFlags2 state2;
    char pad2[0x698 - 0x138];
    PlayerCoverData CoverData;
    void UpdateGunBlocked(float afUpdateTime);
    NiPoint3 GetCoverPos(float z) const;
};
extern PlayerCharacter *DAT_145aa4388;
inline NiPoint3 PlayerCharacter::GetCoverPos(float z) const {
        const NiPoint3 &s = CoverData.peekState ? CoverData.peekLocation : CoverData.coverLocation;
        return NiPoint3(s.x, s.y, z - DAT_145aa4388->location.z + s.z);
}

__forceinline bool IsWithin(TESObjectREFR *ref, float r) {
    return FUN_14040f6f0(DAT_145aa4388, ref, false, false, true) < r * r;
}

// src: PC_PDB_2019 0x140efc210
void PlayerCharacter::UpdateGunBlocked(float afUpdateTime) {
    NiPoint3 location, vector;
    float range = DAT_143729048;
    if (DAT_1458e2a30->value) {
        FUN_140db71e0(DAT_145aa4388, vector);
        location = DAT_145aa4388->location;
        location.z += DAT_145aa4388->Slot221();
    } else {
        FUN_141bacca0(DAT_145aa4358->camera, 0.0f, 0.0f, location, vector);
        PlayerCharacter *pc = DAT_145aa4388;
        location.z = pc->Slot221() + pc->location.z;
    }
    vector.x *= range;
    vector.y *= range;
    vector.z *= range;
    location = CoverData.peekTimer >= 0.0f ? GetCoverPos(location.z)
        : location;
    bool bgunDown = !(FUN_140effe20(location, vector, true) >= DAT_142c48d60);
    if (!bgunDown && DAT_1458ceb30->active) {
        unsigned hRef = DAT_1458ceb30->handle;
        SmartPtr_14000ac90 spdialogueRef(&hRef);
        TESObjectREFR *ref = spdialogueRef.p;
        bgunDown = ref && FUN_140dab700(DAT_145aa4388, ref->location, DAT_145ac8d74 * DAT_143729150) &&
                   IsWithin(ref, DAT_143729168);
        if (ref)
            ref->refObj.DecRefCount();
    }
    float t = bgunDown == CoverData.gunBlocked ? afUpdateTime + CoverData.blockedTimer : 0.0f;
    CoverData.gunBlocked = bgunDown;
    CoverData.blockedTimer = t;
    bool var = false;
    const ActorStateFlags2 &st = state2;
    if (st.nGunState != 6 && st.nGunState != 8) {
        if (holder.GetVar(0x18, &var) && CoverData.gunBlocked != var) {
            float thresh = CoverData.gunBlocked ? DAT_143729060 : DAT_143729078;
            if (CoverData.blockedTimer >= thresh || afUpdateTime == 0.0f) {
                FUN_140e05100(this, CoverData.gunBlocked ? 2 : 0);
                FUN_140f00090(!CoverData.gunBlocked);
            }
        }
    }
}
}   // namespace f4m_140efc210
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
