// src/f4staging/f4blk_140d60000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSSimpleList.h"

// @f4 0x140d6e0c0
namespace f4m_140d6e0c0 {
// addr: 0x140d6e0c0
// src: PC_PDB_2019 0x140d6e0c0
// src: public symbols

class __declspec(novtable) BGSEquipIndex { uint32_t index; };
class __declspec(novtable) BSSoundHandle
{
public:
    uint32_t id;
    uint8_t flag;
    uint8_t flag2;
    bool IsPlaying() const;
    bool FadeOutAndRelease(uint16_t ms);
    bool Release(bool b);
};
class __declspec(novtable) AIProcess
{
public:
    void GetWeaponIdleSound(BGSEquipIndex idx, BSSoundHandle& h) const;
    void SetWeaponIdleSound(BGSEquipIndex idx, const BSSoundHandle& h);
};
extern BSSoundHandle DAT_143841aa8;

struct __declspec(novtable) ActorSounds
{
    char pad[0x300];
    AIProcess* process;
};

void FUN_140d6e0c0(ActorSounds* arActor, BGSEquipIndex aEquipIndex, bool abImmediate)
{
    BSSoundHandle hweapIdle;
    hweapIdle.id = 0xffffffff;
    hweapIdle.flag = 0;
    hweapIdle.flag2 = 0;
    arActor->process->GetWeaponIdleSound(aEquipIndex, hweapIdle);
    if (DAT_143841aa8.id != hweapIdle.id) {
        if (hweapIdle.IsPlaying() && !abImmediate) {
            hweapIdle.FadeOutAndRelease(500);
        } else {
            hweapIdle.Release(true);
        }
        arActor->process->SetWeaponIdleSound(aEquipIndex, DAT_143841aa8);
    }
}
}   // namespace f4m_140d6e0c0

// @f4 0x140d6e160
namespace f4m_140d6e160 {
struct Object;
struct Local18;
struct Local8;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Local18
{
	void* p0;
};

struct Local8
{
	void* p0;
};

void FUN_140dd82f0(unsigned __int64, unsigned char, void*);

void FUN_140d6e160(Object* apThis, unsigned char auiArg1)
{
	Local8 kLocal8;
	Local18 kLocal18;
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	kLocal8.p0 = &auiArg1;
	kLocal18.p0 = &kLocal8;
	FUN_140dd82f0(v0, 0x2b, &kLocal18);
	}
}
}   // namespace f4m_140d6e160

// @f4 0x140d6e1a0
namespace f4m_140d6e1a0 {
class BGSSoundDescriptorForm;

class BGSEquipIndex
{
public:
    uint32_t index;
};

class BSSoundHandle
{
public:
    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}

    bool IsPlaying() const;
    bool Release(bool forwardRelease);

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

class AIProcess
{
public:
    void GetWeaponIdleSound(BGSEquipIndex equipIndex, BSSoundHandle& handle) const;
    void SetWeaponIdleSound(BGSEquipIndex equipIndex, const BSSoundHandle& handle);
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    uint32_t refCount;
};

class TESObjectWEAP
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        BGSSoundDescriptorForm* idleSound;
    };

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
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
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    InstanceData weaponData;
};

template <class T>
class BGSObjectInstanceT
{
public:
    T* object;
    TBO_InstanceData* instanceData;
};

class Actor
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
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
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    AIProcess* currentProcess;
};

// Empty sound handle used to clear a stored handle.
extern BSSoundHandle DAT_143841aa8;

namespace ActorSounds
{
    void PlayWeaponIdleSound(const Actor& actor, BGSEquipIndex equipIndex, const BGSSoundDescriptorForm& sound);
    void RefreshWeaponIdleSound(const Actor& actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex equipIndex);
}

// src: PC_PDB_2019 0x140d6e1a0
void ActorSounds::RefreshWeaponIdleSound(const Actor& actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex equipIndex)
{
    BSSoundHandle handle;
    actor.currentProcess->GetWeaponIdleSound(equipIndex, handle);
    if (DAT_143841aa8.soundID != handle.soundID)
    {
        handle.IsPlaying();
        handle.Release(true);
        actor.currentProcess->SetWeaponIdleSound(equipIndex, DAT_143841aa8);
    }

    const BGSSoundDescriptorForm* idleSound;
    if (weapon.instanceData)
    {
        idleSound = static_cast<const TESObjectWEAP::InstanceData*>(weapon.instanceData)->idleSound;
    }
    else
    {
        idleSound = weapon.object->weaponData.idleSound;
    }
    if (idleSound)
    {
        PlayWeaponIdleSound(actor, equipIndex, *idleSound);
    }
}
}   // namespace f4m_140d6e1a0

// @f4 0x140d6e250
namespace f4m_140d6e250 {
// Applies the update to the object.  src: reasoned name
extern "C" void FUN_140dd7c00(void* aObject, unsigned char aMode, void** aFlag);

// The object that owns the sub-object.  src: reasoned name
struct Self
{
    char pad000[0x300];
    void* m_p300;  // 0x300
};

// Applies the update to the owned object.
// src: reasoned name
void FUN_140d6e250(Self* self)
{
    void* obj = self->m_p300;
    if (obj == NULL)
        return;

    unsigned char flag;
    memset(&flag, 0, sizeof(flag));
    void* p = &flag;
    FUN_140dd7c00(obj, 0x2b, &p);
}
}   // namespace f4m_140d6e250

// @f4 0x140d6e580
namespace f4m_140d6e580 {
// rewrite: w16 (insights R1880)

// src: PC_PDB_2019 0x140d6e580 (declaration types; members are read and written at byte offsets)

extern float DAT_142c48d60;
bool FUN_14008b4f0(uint8_t*, uint8_t*);
void FUN_1400875f0(uint8_t*, uint8_t*);
void FUN_141ac80d0(uint8_t*);

void FUN_140d6e580(uint8_t* a0)
{
    uint64_t l28[4];
    float t0;
    uint64_t t1;
    bool r2;
    uint64_t t3;
    t0 = DAT_142c48d60;
    t1 = *(uint64_t*)(a0 + 0x100);
    *(uint32_t*)((uint8_t*)l28) = 0xffffffffu;
    *(float*)((uint8_t*)l28 + 0xc) = t0;
    *(uint8_t*)((uint8_t*)l28 + 0x4) = (uint8_t)0x0; *(uint8_t*)(((uint8_t*)l28 + 0x4) + 1) = (uint8_t)0x0;
    *(uint32_t*)((uint8_t*)l28 + 0x8) = 0;
    *(uint32_t*)((uint8_t*)l28 + 0x10) = 0;
    r2 = FUN_14008b4f0((uint8_t*)t1, ((uint8_t*)l28));
    if (((uint8_t)r2 != (uint8_t)0x0)) {
        if ((*(uint32_t*)((uint8_t*)l28 + 0x10) == 0)) {
            FUN_141ac80d0(((uint8_t*)l28));
        }
    }
    t3 = *(uint64_t*)(a0);
    *(uint32_t*)((uint8_t*)l28 + 0x10) = 1;
    ((void (*)(uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x68))(a0, 0x80000000u);
    FUN_1400875f0((uint8_t*)*(uint64_t*)(a0 + 0x100), ((uint8_t*)l28));
}
}   // namespace f4m_140d6e580

// @f4 0x140d6e610
namespace f4m_140d6e610 {
struct SoundHandle {
    uint32_t id;
    bool spatial;
    uint8_t playbackFlags;
    uint32_t routingFlags;
    float volume;
    uint32_t state;

    SoundHandle()
        : id(uint32_t(-1)), spatial(false), playbackFlags(0),
          routingFlags(0), volume(1.0f), state(0) {}
};

struct SoundController;
struct SoundOwner;

struct SoundOwnerDispatch {
    void (*operations[13])();
    void (*SetFlags)(SoundOwner* owner, uint32_t flags);
};

struct SoundOwner {
    const SoundOwnerDispatch* dispatch;
    uint8_t ownerState[0xf8];
    SoundController* controller;

    void FUN_140d6e610();
};

extern bool FUN_14008b4f0(SoundController* controller, SoundHandle* handle);
extern bool FUN_141ac8110(SoundHandle* handle);
extern void FUN_1400875f0(SoundController* controller, SoundHandle* handle);

void SoundOwner::FUN_140d6e610() {
    SoundHandle sound;
    if (FUN_14008b4f0(controller, &sound) && sound.state == 0)
        FUN_141ac8110(&sound);

    sound.state = 2;
    dispatch->SetFlags(this, 0x80000000u);
    FUN_1400875f0(controller, &sound);
}
}   // namespace f4m_140d6e610

// @f4 0x140d6e6a0
namespace f4m_140d6e6a0 {
// rewrite: w16 (insights R1880)

// src: PC_PDB_2019 0x140d6e6a0 (declaration types; members are read and written at byte offsets)

extern float DAT_142c48d60;
bool FUN_14008b4f0(uint8_t*, uint8_t*);
void FUN_1400875f0(uint8_t*, uint8_t*);
void FUN_140d6e290(uint8_t*);

void FUN_140d6e6a0(uint8_t* a0)
{
    uint64_t l28[4];
    float t0;
    uint64_t t1;
    bool r2;
    uint64_t t3;
    t0 = DAT_142c48d60;
    t1 = *(uint64_t*)(a0 + 0x100);
    *(uint32_t*)((uint8_t*)l28) = 0xffffffffu;
    *(uint8_t*)((uint8_t*)l28 + 0x4) = (uint8_t)0x0; *(uint8_t*)(((uint8_t*)l28 + 0x4) + 1) = (uint8_t)0x0;
    *(float*)((uint8_t*)l28 + 0xc) = t0;
    *(uint32_t*)((uint8_t*)l28 + 0x8) = 0;
    *(uint32_t*)((uint8_t*)l28 + 0x10) = 0;
    r2 = FUN_14008b4f0((uint8_t*)t1, ((uint8_t*)l28));
    if (((uint8_t)r2 != (uint8_t)0x0)) {
        t3 = *(uint64_t*)(a0 + 0x100);
        *(uint32_t*)((uint8_t*)l28 + 0x10) = 0;
        FUN_1400875f0((uint8_t*)t3, ((uint8_t*)l28));
    }
    FUN_140d6e290(a0);
}
}   // namespace f4m_140d6e6a0

// @f4 0x140d6e720
namespace f4m_140d6e720 {
class ExtraDataList
{
public:
    void EndCreatureAwakeSound();
};

namespace TESObjectACTIDefs {
struct RadioReceiverData
{
    RadioReceiverData() : pFrequency(0), fFrequency(0.0f), fVolume(1.0f), bOn(true), bVisible(false) {}
    void* pFrequency;
    float fFrequency;
    float fVolume;
    bool bOn;
    bool bVisible;
};
}

class TESObjectREFR
{
public:
    bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& arData) const;

    char pad0[0x100];
    ExtraDataList* pExtraList;
};

class Actor : public TESObjectREFR
{
};

namespace RadioManager {
void UnregisterRadioReceiver(TESObjectREFR& arRef);
}

namespace ActorSounds {
void ReleaseLivingSounds(Actor& arActor);

// src: PC_PDB_2019 0x140d6e720
void ReleaseLivingSounds(Actor& arActor)
{
    arActor.pExtraList->EndCreatureAwakeSound();
    TESObjectACTIDefs::RadioReceiverData kData;
    if (arActor.GetCurrentReceiverData(kData))
        RadioManager::UnregisterRadioReceiver(arActor);
}
}
}   // namespace f4m_140d6e720

// @f4 0x140d6e790
namespace f4m_140d6e790 {
struct PlayerCharacter_140d6e790;
struct SourceB_140d6e790 { char unknown[0x20]; char member[1]; };
struct Source_140d6e790 { char unknown[0x20]; char member[1]; };

extern PlayerCharacter_140d6e790* DAT_145aa4388;

bool FUN_1409cc980(PlayerCharacter_140d6e790* player);
bool FUN_1409ccdd0(PlayerCharacter_140d6e790* player, uint32_t* mode);
void* FUN_14082ff80();
Source_140d6e790* FUN_14082fe00();
SourceB_140d6e790* FUN_14082fde0();
void FUN_141ac83e0(const uint32_t* handle, bool enable);
void FUN_141ac83a0(const uint32_t* handle, void* source);

void FUN_140d6e790(PlayerCharacter_140d6e790* player, const uint32_t* handle, bool firstPerson)
{
    if (!FUN_1409cc980(player))
        return;
    uint32_t mode = 1;
    if (!FUN_1409ccdd0(player, &mode))
        return;
    void* source;
    if (player == DAT_145aa4388 && firstPerson) {
        if (FUN_14082ff80())
            FUN_141ac83e0(handle, true);
        { Source_140d6e790* s = FUN_14082fe00(); source = s ? s->member : 0; FUN_141ac83a0(handle, source); }
    } else {
        if (FUN_14082ff80())
            FUN_141ac83e0(handle, false);
        { SourceB_140d6e790* s = FUN_14082fde0(); source = s ? s->member : 0; FUN_141ac83a0(handle, source); }
    }
}
}   // namespace f4m_140d6e790

// @f4 0x140d6e850
namespace f4m_140d6e850 {
class Actor;
class BGSListForm;
class CombatController;
class NiAVObject;
class TESPackage;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class PackageList {
public:
    struct IPackageVisitor {
        struct VTable {
            BSContainer::ForEachResult (*visit)(IPackageVisitor*, TESPackage*);
        };
        const VTable* vtable;
    };

    void VisitPackages(IPackageVisitor& visitor) const;

private:
    BSSimpleList<TESPackage*> listPackages;
};

extern const PackageList::IPackageVisitor::VTable DAT_142d40a60; // src: PC_PDB_2019 QualifyAsCurrentPackage vtable

struct QualifyAsCurrentPackage {
    PackageList::IPackageVisitor visitor;
    Actor* actor;
    TESPackage* package;
};

class TESAIForm {
public:
    const PackageList& GetPackageList() const { return packages; }

private:
    unsigned char beforePackages[0x18];
    PackageList packages;
};

class TESActorBaseData {
    unsigned char beforeAIForm[0xf8];
};

class TESActorBase : public TESActorBaseData, public TESAIForm {};

class TESNPC : public TESActorBase {
public:
    BGSListForm* GetDefaultPackList() const;
    TESPackage* ComputePackage(Actor* actor, BGSListForm* packages);
    TESPackage* ComputeEnterCombatOverrideInteruptPackage(Actor* actor);
};

struct PACKAGE_DATA {
    unsigned int flags;
};

class TESPackage {
public:
    bool IgnoresCombat() const { return (PackData.flags >> 20) & 1; }
    void InitializeChosenPackage(Actor* actor);

private:
    unsigned char formData[0x20];
    PACKAGE_DATA PackData;
};

class AIProcess {
public:
    bool IsHighProcess() const { return ucProcessLevel == 0; }

private:
    unsigned char beforeLevel[0xdf];
    unsigned char ucProcessLevel;
};

extern "C" TESPackage* FUN_140e2a710(const AIProcess* process); // Effective package.

class Actor {
public:
    TESPackage* GetPackage();

private:
    struct VTable {
        void* beforeAliasPackage[0x2d8 / sizeof(void*)];
        TESPackage* (*getAliasPackage)(Actor*);
        void* beforeGet3D[(0x460 - 0x2e0) / sizeof(void*)];
        NiAVObject* (*get3D)(const Actor*);
    };

    TESPackage* GetAliasPackage() { return vtable->getAliasPackage(this); }
    NiAVObject* Get3D() const { return vtable->get3D(this); }

    const VTable* vtable;
    unsigned char beforeBaseObject[0xe0 - sizeof(VTable*)];
    TESNPC* baseObject;
    unsigned char beforeCurrentProcess[0x300 - 0xe8];
    AIProcess* pCurrentProcess;
    unsigned char beforeCombatController[0x328 - 0x308];
    CombatController* pCombatController;
};

// src: PC_PDB_2019 0x140d6e850
TESPackage* Actor::GetPackage()
{
    if (TESNPC* npc = baseObject) {
        if (const TESAIForm* ai = npc) {
            TESPackage* package = GetAliasPackage();
            if (!package) {
                QualifyAsCurrentPackage visitor = {{&DAT_142d40a60}, this, 0};
                ai->GetPackageList().VisitPackages(visitor.visitor);
                package = visitor.package;
                if (!package) {
                    package = npc->ComputePackage(this, npc->GetDefaultPackList());
                    if (!package && pCurrentProcess)
                        package = FUN_140e2a710(pCurrentProcess);
                }
            }

            if (pCurrentProcess && pCombatController && (!package || !package->IgnoresCombat()) &&
                (!pCurrentProcess->IsHighProcess() || Get3D())) {
                if (TESPackage* combatPackage = npc->ComputeEnterCombatOverrideInteruptPackage(this))
                    package = combatPackage;
            }
            if (package)
                package->InitializeChosenPackage(this);
            return package;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140d6e850
