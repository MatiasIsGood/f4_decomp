// src/f4staging/f4blk_140ea0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x140ea1240
namespace f4m_140ea1240 {
class Actor;
class Calendar;
class MagicTarget;
class Main;
class PlayerCharacter;
class ProcessLists;
class Sky;
class Actor {
public:
    void RestoreHealth(float);
    void RestoreCondition(float);
    void InterruptCast(bool);
    void UpdateMagic(float);
};
class Calendar {
public:
    void Update(float);
    float GetTimeScale() const;
};
class MagicTarget {
public:
    void UpdateTarget(float);
};
class Main {
public:
    void HandlePlayerWaitSleep(float);
};
class PlayerCharacter {
public:
    void WakeUp();
    void PlayerSleep();
};
class ProcessLists {
public:
    enum LevelFlags {};
public:
    void UpdateNonHighActors(float, bool, ProcessLists::LevelFlags);
    void UpdateActorsMovementPlayerSleepWait(float) const;
    void UpdateLowProcessStaticGameTimeValues();
    float GetSystemTimeClock();
    void SetSystemTimeClock(float);
    void UpdateTheCrimeList();
    void RunActorUpdates(float, bool);
};
class Sky {
public:
    void Update(float);
};

extern uint32_t DAT_14371c398;
extern uint8_t * DAT_1458cee98;
extern uint8_t * DAT_1458d0ac0;
extern uint8_t * DAT_145aa4278;
extern int64_t DAT_145aa4288;
extern uint32_t DAT_145ac8ae4;
extern float DAT_145b5b6d0;

// src: PC_PDB_2019 0x140ea1240
void PlayerCharacter::PlayerSleep()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v1;
    uint8_t *v2;
    float v3;
    float v4;
    float v5;

    ((Actor *)((uint8_t *)self))->InterruptCast(false);
    v1 = DAT_14371c398;
    v5 = (float)DAT_14371c398;
    v3 = ((Calendar *)(DAT_1458d0ac0))->GetTimeScale();
    v2 = DAT_1458cee98;
    v3 = v5 / v3;
    v4 = ((ProcessLists *)(DAT_1458cee98))->GetSystemTimeClock();
    ((ProcessLists *)(v2))->SetSystemTimeClock(v4 + v3);
    ((ProcessLists *)(DAT_1458cee98))->UpdateLowProcessStaticGameTimeValues();
    ((Calendar *)(DAT_1458d0ac0))->Update(v3);
    if (((uint8_t)self[0xdff] & 0x10) == 0) {
        if (((uint8_t)self[0xcf2] & 2) == 0) {
            v2 = DAT_1458cee98;
            if (v2[0x214] != (uint8_t)0x0) {
                ((ProcessLists *)(DAT_1458cee98))->UpdateLowProcessStaticGameTimeValues();
                ((ProcessLists *)(v2))->RunActorUpdates(v5, true);
                ((ProcessLists *)(v2))->UpdateActorsMovementPlayerSleepWait(v5);
                ((ProcessLists *)(v2))->UpdateNonHighActors(v5, true, (ProcessLists::LevelFlags)(6));
                DAT_145ac8ae4 = DAT_145ac8ae4 + v1;
                if (0xe10 <= DAT_145ac8ae4) {
                    ((ProcessLists *)(v2))->UpdateNonHighActors((float)DAT_145ac8ae4, true, (ProcessLists::LevelFlags)(1));
                    DAT_145ac8ae4 = 0;
                }
            }
        }
        else {
            ((MagicTarget *)((uint8_t *)(self + 0x110)))->UpdateTarget(v3);
        }
        ((Actor *)((uint8_t *)self))->RestoreHealth(v3);
        ((Actor *)((uint8_t *)self))->RestoreCondition(v3);
    }
    ((Sky *)(*(uint8_t **)(DAT_145aa4288 + 0x98)))->Update(DAT_145b5b6d0);
    ((ProcessLists *)(DAT_1458cee98))->UpdateTheCrimeList();
    ((Actor *)((uint8_t *)self))->UpdateMagic(v3);
    ((Main *)(DAT_145aa4278))->HandlePlayerWaitSleep(v3);
    if (*(uint32_t *)(self + 0xb6c) > v1) {
        *(uint32_t *)(self + 0xb6c) = *(uint32_t *)(self + 0xb6c) - v1;
    }
    else {
        ((PlayerCharacter *)(self))->WakeUp();
    }
    return;
}
}   // namespace f4m_140ea1240

// @f4 0x140ea17a0
namespace f4m_140ea17a0 {
class Actor {
public:
    virtual ~Actor();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual void VirtualSlot192();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
    virtual void VirtualSlot196();
    virtual void VirtualSlot197();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200(bool enable);
    virtual void VirtualSlot201();
    virtual void VirtualSlot202();
    virtual void VirtualSlot203();
    virtual void VirtualSlot204();
    virtual void VirtualSlot205();
    virtual void VirtualSlot206();
    virtual void VirtualSlot207();
    virtual void VirtualSlot208();
    virtual void VirtualSlot209();
    virtual void VirtualSlot210();
    virtual void VirtualSlot211();
    virtual void VirtualSlot212();
    virtual void VirtualSlot213();
    virtual void VirtualSlot214();
    virtual void VirtualSlot215();
    virtual void VirtualSlot216();
    virtual void VirtualSlot217();
    virtual void VirtualSlot218();
    virtual void VirtualSlot219();
    virtual void VirtualSlot220();
    virtual void VirtualSlot221();
    virtual void VirtualSlot222();
    virtual void VirtualSlot223();
    virtual void VirtualSlot224();
    virtual void VirtualSlot225();
    virtual void VirtualSlot226();
    virtual void VirtualSlot227();
    virtual void VirtualSlot228();
    virtual void VirtualSlot229();
    virtual void VirtualSlot230();
    virtual void VirtualSlot231();
    virtual void VirtualSlot232();
    virtual void VirtualSlot233();
    virtual void VirtualSlot234();
    virtual void VirtualSlot235();
    virtual void VirtualSlot236();
    virtual void VirtualSlot237();
    virtual void VirtualSlot238();
    virtual void VirtualSlot239();
    virtual void VirtualSlot240();
    virtual void VirtualSlot241();
    virtual void VirtualSlot242();
    virtual void VirtualSlot243();
    virtual void VirtualSlot244();
    virtual void VirtualSlot245();
    virtual void VirtualSlot246();
    virtual void VirtualSlot247();
    virtual void VirtualSlot248();
    virtual void InitiateGetUpPackage();

    bool FUN_140daf7c0();

    // NiTFlags<unsigned int, Actor> m_uFlags at +0x2D0.
    uint32_t& ActorFlags() { return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x2D0); }
};

extern Actor* DAT_145aa4388;

class PlayerCharacter : public Actor {
public:
    virtual void InitiateGetUpPackage();

    // Player state bits at +0xDFD and +0xDFE.
    uint8_t& StateBitsDFD() { return *(reinterpret_cast<uint8_t*>(this) + 0xDFD); }
    uint8_t& StateBitsDFE() { return *(reinterpret_cast<uint8_t*>(this) + 0xDFE); }
};

// Marks the player as getting up, then runs the actor's get-up package.
void PlayerCharacter::InitiateGetUpPackage() // src: PC_PDB_2019 0x140ea17a0
{
    DAT_145aa4388->FUN_140daf7c0();
    StateBitsDFE() |= 1;
    ActorFlags() &= ~0x10000u;
    VirtualSlot200(((StateBitsDFE() & 1) || (StateBitsDFD() & 0x80) || (StateBitsDFE() & 2)) ? false : true);
    Actor::InitiateGetUpPackage();
}
}   // namespace f4m_140ea17a0

// @f4 0x140ea1810
namespace f4m_140ea1810 {
struct Object_140ea1810 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328() = 0;
    virtual void unk330() = 0;
    virtual void unk338() = 0;
    virtual void unk340() = 0;
    virtual void unk348() = 0;
    virtual void unk350() = 0;
    virtual void unk358() = 0;
    virtual void unk360() = 0;
    virtual void unk368() = 0;
    virtual void unk370() = 0;
    virtual void unk378() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void unk390() = 0;
    virtual void unk398() = 0;
    virtual void unk3a0() = 0;
    virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;
    virtual void unk3b8() = 0;
    virtual void unk3c0() = 0;
    virtual void unk3c8() = 0;
    virtual void unk3d0() = 0;
    virtual void unk3d8() = 0;
    virtual void unk3e0() = 0;
    virtual void unk3e8() = 0;
    virtual void unk3f0() = 0;
    virtual void unk3f8() = 0;
    virtual void unk400() = 0;
    virtual void unk408() = 0;
    virtual void unk410() = 0;
    virtual void unk418() = 0;
    virtual void unk420() = 0;
    virtual void unk428() = 0;
    virtual void unk430() = 0;
    virtual void unk438() = 0;
    virtual void unk440() = 0;
    virtual void unk448() = 0;
    virtual void unk450() = 0;
    virtual void unk458() = 0;
    virtual void unk460() = 0;
    virtual void unk468() = 0;
    virtual void unk470() = 0;
    virtual void unk478() = 0;
    virtual void unk480() = 0;
    virtual void unk488() = 0;
    virtual void unk490() = 0;
    virtual void unk498() = 0;
    virtual void unk4a0() = 0;
    virtual void unk4a8() = 0;
    virtual void unk4b0() = 0;
    virtual void unk4b8() = 0;
    virtual void unk4c0() = 0;
    virtual void unk4c8() = 0;
    virtual void unk4d0() = 0;
    virtual void unk4d8() = 0;
    virtual void unk4e0() = 0;
    virtual void unk4e8() = 0;
    virtual void unk4f0() = 0;
    virtual void unk4f8() = 0;
    virtual void unk500() = 0;
    virtual void unk508() = 0;
    virtual void unk510() = 0;
    virtual void unk518() = 0;
    virtual void unk520() = 0;
    virtual void unk528() = 0;
    virtual void unk530() = 0;
    virtual void unk538() = 0;
    virtual void unk540() = 0;
    virtual void unk548() = 0;
    virtual void unk550() = 0;
    virtual void unk558() = 0;
    virtual void unk560() = 0;
    virtual void unk568() = 0;
    virtual void unk570() = 0;
    virtual void unk578() = 0;
    virtual void unk580() = 0;
    virtual void unk588() = 0;
    virtual void unk590() = 0;
    virtual void unk598() = 0;
    virtual void unk5a0() = 0;
    virtual void unk5a8() = 0;
    virtual void unk5b0() = 0;
    virtual void unk5b8() = 0;
    virtual void unk5c0() = 0;
    virtual void unk5c8() = 0;
    virtual void unk5d0() = 0;
    virtual void unk5d8() = 0;
    virtual void unk5e0() = 0;
    virtual void unk5e8() = 0;
    virtual void unk5f0() = 0;
    virtual void unk5f8() = 0;
    virtual void unk600() = 0;
    virtual void unk608() = 0;
    virtual void unk610() = 0;
    virtual void unk618() = 0;
    virtual void unk620() = 0;
    virtual void unk628() = 0;
    virtual void unk630() = 0;
    virtual void unk638() = 0;
    virtual void unk640(bool value) = 0;
    char pad08[0x2d0 - 0x8];             
    uint32_t field2d0;                   
    char pad2d4[0xdfd - 0x2d4];          
    uint8_t fieldDfd;                    
    uint8_t fieldDfe;                    
};

void FUN_140d79360(Object_140ea1810* object, void* arg2, uint32_t arg3);

void FUN_140ea1810(Object_140ea1810* object, void* arg2, uint32_t arg3)
{
    object->field2d0 &= 0xfffeffff;
    uint8_t* pFlags = &object->fieldDfe;
    uint8_t flags = *pFlags;
    object->fieldDfd |= 0x80;
    object->unk640(!(flags & 1) && !(object->fieldDfd & 0x80) && !(flags & 2));
    return FUN_140d79360(object, arg2, arg3);
}
}   // namespace f4m_140ea1810

// @f4 0x140ea1890
namespace f4m_140ea1890 {
// Does nothing (an empty override or callback).
void FUN_140ea1890()
{
}
}   // namespace f4m_140ea1890

// @f4 0x140ea18a0
namespace f4m_140ea18a0 {
// Does nothing (an empty override or callback).
void FUN_140ea18a0()
{
}
}   // namespace f4m_140ea18a0

// @f4 0x140ea18b0
namespace f4m_140ea18b0 {
extern "C" void* FUN_14006b1f0(void* self);
extern "C" uint16_t FUN_140d79e90(void* self);
extern "C" float FUN_140664b30(uint16_t index);

struct Cls_140ea18b0 {
    uint8_t unk00[0x58];
    void* vtable58;
};

extern "C" float FUN_140ea18b0(Cls_140ea18b0* self)
{
    void* obj = FUN_14006b1f0(self);
    void* vtbl = self->vtable58;
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xd0);
    typedef float (*Fn)(void*, void*);
    float a = reinterpret_cast<Fn>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtbl) + 8))(reinterpret_cast<uint8_t*>(self) + 0x58, arg);
    uint16_t idx = FUN_140d79e90(self);
    float b = FUN_140664b30(idx);
    return a - b;
}
}   // namespace f4m_140ea18b0

// @f4 0x140ea1910
namespace f4m_140ea1910 {
// A provider object embedded in the owner: the requested value is its vtable's
// second entry.  src: reasoned name
struct ProviderVtbl {
    char pad00[0x08];
    float (__fastcall* get)(void* self, void* argument);  // +0x08
};

struct Provider {
    ProviderVtbl* vtbl;  // +0x00
};

// The global manager whose field at +0xd0 is the provider argument.
// src: reasoned name
struct GameManager {
    char pad00[0xd0];
    void* argument;  // +0xd0
};

// The owner: an embedded provider at +0x58.  src: reasoned name
struct Owner {
    char pad00[0x58];
    Provider provider;  // +0x58
};

extern "C" uint16_t FUN_140d79e90(Owner* self);
extern "C" float FUN_140664b30(int index);
extern "C" GameManager* FUN_14006b1f0();

// Returns the normalised position of a point along the indexed timeline; a
// negative input is resolved through the provider first.  src: reasoned name
extern "C" float FUN_140ea1910(Owner* self, float value)
{
    uint16_t index = FUN_140d79e90(self);
    float high = FUN_140664b30(index + 1);
    float low = FUN_140664b30(index);
    float span = high - low;
    if (span > 0.0f) {
        if (!(value >= 0.0f)) {
            GameManager* manager = FUN_14006b1f0();
            Provider* provider = &self->provider;
            value = provider->vtbl->get(provider, manager->argument);

            int current = FUN_140d79e90(self);
            value = value - FUN_140664b30(current);
        }

        float result = value / span;
        if (result > 1.0f)
            return 1.0f;
        if (!(result >= 0.0f))
            return 0.0f;
        return result;
    }
    return 0.0f;
}
}   // namespace f4m_140ea1910

// @f4 0x140ea19d0
namespace f4m_140ea19d0 {
extern "C" uint16_t FUN_140d79e90();
extern "C" float FUN_140664b30(uint32_t index);

extern "C" float FUN_140ea19d0()
{
    uint16_t v = FUN_140d79e90();
    float a = FUN_140664b30(static_cast<uint32_t>(v) + 1);
    float b = FUN_140664b30(v);
    return a - b;
}
}   // namespace f4m_140ea19d0

// @f4 0x140ea1a10
namespace f4m_140ea1a10 {
extern "C" void* FUN_14006b1f0(void* self);
extern "C" uint16_t FUN_140d79e90(void* self);
extern "C" float FUN_140664b30(uint32_t index);

struct Cls_140ea1a10 {
    uint8_t unk00[0x58];
    void* vtable58;
};

extern "C" bool FUN_140ea1a10(Cls_140ea1a10* self)
{
    void* obj = FUN_14006b1f0(self);
    void* vtbl = self->vtable58;
    void* arg = *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 0xd0);
    float f = reinterpret_cast<float(*)(void*, void*)>(*reinterpret_cast<void**>(static_cast<uint8_t*>(vtbl) + 8))(&self->vtable58, arg);
    uint32_t idx = static_cast<uint32_t>(FUN_140d79e90(self));
    float g = FUN_140664b30(idx + 1);
    return f >= g;
}
}   // namespace f4m_140ea1a10

// @f4 0x140ea1a70
namespace f4m_140ea1a70 {
struct Object;
struct PlayerCharacter;

struct Object
{
    uint8_t unknown000[0x68];
    uint8_t unknown068[0x70];
    void* unknown0d8;
};

struct PlayerCharacter
{
    void BeginLevelUp();

    uint8_t unknown000[0x338];
    uint8_t unknown338[0x8];
};

extern uint32_t DAT_14374ab14;
Object* FUN_14006b1f0();
void FUN_140149870(uint8_t*, uint16_t);  // SetFormComponentWord7 (src: f4decomp symbol map)
Object* FUN_14038ad70();
void FUN_1407e7830(uint8_t*, uint32_t);  // BGSIncreaseLevelEvent::BGSIncreaseLevelEvent (src: PDB 1.10.155)
uint32_t FUN_1407ed840(Object*, uint32_t, uint8_t*);  // BGSStoryEventManager::AddEvent (src: PDB 1.10.155)
void FUN_140b3a600();  // nsLevelUpMenu::TriggerLevelUpSound (src: PDB 1.10.155)
Object* FUN_140d702a0(PlayerCharacter*);  // Actor::GetActorBase (src: PDB 1.10.155)
uint16_t FUN_140d79e90(PlayerCharacter*);  // Actor::GetLevel (src: PDB 1.10.155)
void FUN_140e25d20(uint8_t*, void*);  // ActorValueStorage::RemoveBaseActorValue (src: PDB 1.10.155)
Object* FUN_140ec3140();  // LevelIncrease::`anonymous namespace'::QEventSource (src: PDB 1.10.155)
void FUN_140ee88f0(Object*, uint32_t*);
Object* FUN_141ac9a70();  // BSAudioManager::QInstance (src: PDB 1.10.155)
void FUN_141acd1e0(Object*, char*, float, uint32_t);  // BSAudioManager::Precache (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, class names)
void PlayerCharacter::BeginLevelUp()
{
    uint16_t value;
    Object* object;
    uint8_t count[8];
    uint32_t index[2];

    value = FUN_140d79e90(this);
    value = value + 1;
    object = FUN_141ac9a70();
    FUN_141acd1e0(object, "UILevelUp", 18.0, 0);
    FUN_1407e7830(count, (uint32_t)value);
    object = FUN_14038ad70();
    FUN_1407ed840(object, DAT_14374ab14, count);
    index[0] = (uint32_t)value;
    object = FUN_140ec3140();
    FUN_140ee88f0(object, index);
    object = FUN_140d702a0(this);
    FUN_140149870(object->unknown068, value);
    object = FUN_14006b1f0();
    FUN_140e25d20(this->unknown338, object->unknown0d8);
    FUN_140b3a600();
}
}   // namespace f4m_140ea1a70

// @f4 0x140ea1b30
namespace f4m_140ea1b30 {
extern "C" void* FUN_140d702a0(void* self);
extern "C" void FUN_140149870(void* self, uint16_t value);
extern "C" void* FUN_14006b1f0();
extern "C" void FUN_140e25d20(void* self, void* param);

extern "C" void FUN_140ea1b30(void* self, uint16_t value)
{
    void* obj = FUN_140d702a0(self);
    FUN_140149870(reinterpret_cast<uint8_t*>(obj) + 0x68, value);
    void* global = FUN_14006b1f0();
    FUN_140e25d20(reinterpret_cast<uint8_t*>(self) + 0x338, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(global) + 0xD8));
}
}   // namespace f4m_140ea1b30

// @f4 0x140ea1b80
namespace f4m_140ea1b80 {
class PlayerCharacter;
class ProcessLists;
class TESDataHandler;
class PlayerCharacter {
public:
    void FinishLevelUp();
};
class ProcessLists {
public:
    void InitActorLeveledItems();
};
class TESDataHandler {
public:
    void UpdateAutoCalcNPCs();
};

extern uint8_t * DAT_1458cee98;
extern uint8_t * DAT_1458cf080;
uint8_t * FUN_14006b1f0();

uint32_t FUN_140ecdaa0(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x140ea1b80
void PlayerCharacter::FinishLevelUp()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t v1;
    int64_t v2;
    uint64_t v3;
    uint8_t *v4;
    float v5;
    uint64_t home_8;

    ((TESDataHandler *)(DAT_1458cf080))->UpdateAutoCalcNPCs();
    ((ProcessLists *)(DAT_1458cee98))->InitActorLeveledItems();
    FUN_140ecdaa0(DAT_1458cee98,(uint8_t *)(&home_8));
    v4 = FUN_14006b1f0();
    v1 = *(uint64_t *)(v4 + 0xd8);
    v4 = FUN_14006b1f0();
    v2 = *(int64_t *)(self + 0x58);
    v3 = *(uint64_t *)(v4 + 0xd8);
    v5 = (*(float (**)(uint8_t *, uint64_t, uint64_t))(v2 + 0x38))(self + 0x58,2,v1);
    (*(void (**)(uint8_t *, uint64_t, float))(v2 + 0x40))(self + 0x58,v3,-v5);
    v4 = FUN_14006b1f0();
    v1 = *(uint64_t *)(v4 + 8);
    v4 = FUN_14006b1f0();
    v2 = *(int64_t *)(self + 0x58);
    v3 = *(uint64_t *)(v4 + 8);
    v5 = (*(float (**)(uint8_t *, uint64_t, uint64_t))(v2 + 0x38))(self + 0x58,2,v1);
    (*(void (**)(uint8_t *, uint64_t, float))(v2 + 0x40))(self + 0x58,v3,-v5);
    v4 = FUN_14006b1f0();
    v1 = *(uint64_t *)(v4 + 0x240);
    v4 = FUN_14006b1f0();
    v2 = *(int64_t *)(self + 0x58);
    v3 = *(uint64_t *)(v4 + 0x240);
    v5 = (*(float (**)(uint8_t *, uint64_t, uint64_t))(v2 + 0x38))(self + 0x58,2,v1);
    (*(void (**)(uint8_t *, uint64_t, float))(v2 + 0x40))(self + 0x58,v3,-v5);
    *(uint32_t *)(self + 0xbd0) = 0;
    return;
}
}   // namespace f4m_140ea1b80

// @f4 0x140ea1d60
namespace f4m_140ea1d60 {
class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

private:
    unsigned char referenceData[0x50];
};

class Actor : public TESObjectREFR, public ActorValueOwner {
public:
    unsigned short GetLevel() const;

};

class PlayerCharacter : public Actor {
public:
    void RaiseLevelTo(unsigned int level);
    void SynchronizePlayerLevelAndExperience();
};

class ActorValue {
public:
    unsigned char precedingExperience[0xd0];
    ActorValueInfo* experience;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

namespace GamePlayFormulas {
float GetRequiredExperiencePoints(unsigned int level);
}

// src: PC_PDB_2019 0x140ea1d60
void PlayerCharacter::RaiseLevelTo(unsigned int level)
{
    const unsigned int currentLevel = GetLevel();
    const float minimumXP = GamePlayFormulas::GetRequiredExperiencePoints(currentLevel);
    const float nextLevelXP = GamePlayFormulas::GetRequiredExperiencePoints(currentLevel + 1);
    const ActorValueInfo& experience = *BSTSingletonImplicit<ActorValue>::QInstance().experience;
    const float currentXP = GetActorValue(experience);
    if (!(currentXP >= minimumXP) || currentXP >= nextLevelXP) {
        DAT_1458e0ae0->PrintLine("Fixing Experience/Level Mismatch.  Please see warnings.txt logfile for information.");
        SynchronizePlayerLevelAndExperience();
    }

    if (level < currentLevel) {
        DAT_1458e0ae0->PrintLine("Player Level is not changed.  Player is currently at level %u.  Level was requested to be changed to %u.   We do not support leveling the player down.", currentLevel, level);
    } else if (level == currentLevel) {
        DAT_1458e0ae0->PrintLine("Player Level is not changed.  Player is already at the requested level of %u.", level);
    } else {
        const float award = GamePlayFormulas::GetRequiredExperiencePoints(level) - currentXP + 1.0f;
        DAT_1458e0ae0->PrintLine("Current Level is %u, Current XP is %0.f", currentLevel, currentXP);
        DAT_1458e0ae0->PrintLine("Awarding %0.f XP", award);
        const ActorValueInfo& experienceToAward = *BSTSingletonImplicit<ActorValue>::QInstance().experience;
        ModBaseActorValue(experienceToAward, award);
        DAT_1458e0ae0->PrintLine("Player level has been raised from %u to %u", currentLevel, level);
    }
}
}   // namespace f4m_140ea1d60

// @f4 0x140ea1ed0
namespace f4m_140ea1ed0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    uint8_t pad8[0x2f8];
    void* m300;
};

struct Object2
{
    uint8_t pad0[0x30];
    int m30;
};

struct Object3
{
    uint8_t pad0[0x428];
    void* m428;
};

extern int DAT_1438cce00;
extern int DAT_145aa4390;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458cee98;
void FUN_140430ae0(Object*);
int FUN_140d73dd0(Object*);
void FUN_140d78d50(Object*, int, int);
void* FUN_140e28120(void*);
void* FUN_140e34b00(void*);
void* FUN_140e34d00(void*, Object*);
void* FUN_140f03950(void*, void*, int);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void FUN_140ea1ed0(Object* apArg1)
{
    void* value5 = apArg1->m300;
    if (apArg1->m300 != 0)
    {
        void* value = apArg1->m300;
        FUN_140e34b00(apArg1->m300);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value, 0);
        value5 = value;
    }
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result5 = FUN_141b0efd0(DAT_1438cc980, 0xe8, 0, 0);
    void* value9 = result5;
    if (result5 != 0)
    {
        void* result6 = FUN_140e28120(result5);
        value9 = result6;
    }
    apArg1->m300 = value9;
    {
        int tmp;
        tmp = DAT_145aa4390;
        void* value10 = DAT_1458cee98;
        int result7 = FUN_140d73dd0(apArg1);
        FUN_140f03950(value10, &tmp, result7);
        FUN_140e34d00(apArg1->m300, apArg1);
        tmp = DAT_145aa4390;
        value10 = DAT_1458cee98;
        int result10 = FUN_140d73dd0(apArg1);
        FUN_140f03950(value10, &tmp, result10);
    }
    ((Object3*)apArg1)->m428;
    apArg1->vf133();
    FUN_140d78d50(apArg1, 0, 0);
    FUN_140430ae0(apArg1);
}
}   // namespace f4m_140ea1ed0
