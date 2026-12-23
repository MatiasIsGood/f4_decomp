// src/f4staging/f4blk_140d70000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"

// @f4 0x140d79120
namespace f4m_140d79120 {
class AIProcess;
class Actor;
class ActorPackage;
class BGSKeyword;
class ExtraDataList;
enum RESET_3D_FLAGS {};
class TESObjectREFR;
namespace PowerArmor { void SwitchToPowerArmor(Actor &, TESObjectREFR *, bool); }
class AIProcess {
public:
    void ClearEquippedItems(Actor *);
    ActorPackage * GetActorPackageThatIsRunning();
    void Set3DUpdateFlag(RESET_3D_FLAGS);
};
class Actor {
public:
    void AddDeathItems();
    virtual void ResetInventory(bool abLeveledOnly);
};
class ExtraDataList {
public:
    TESObjectREFR * GetLinkedRef(BGSKeyword *, bool) const;
};
class TESObjectREFR {
public:
    bool GetEditorDead() const;
    void InitDefaultWorn(bool, bool);
    virtual void ResetInventory(bool);
};

uint64_t FUN_1401e2990();
uint64_t FUN_1401e2a30();

uint32_t FUN_1403ffea0(uint8_t *, uint8_t *, uint32_t, bool, uint8_t *);

inline bool bit_21(uint32_t f) { return (f >> 21) & 1; }

// src: PC_PDB_2019 0x140d79120
void Actor::ResetInventory(bool abLeveledOnly)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint8_t *this_01;
    bool v1;
    uint32_t v2;
    int64_t v3;
    uint8_t *v4;
    uint8_t *v5;
    uint8_t *v6;

    this_00 = *(uint8_t **)(self + 0x300);
    if (!((this_00 == (uint8_t *)0x0) || (1 < (uint8_t)this_00[0xdf]))) {
        ((AIProcess *)(this_00))->Set3DUpdateFlag((RESET_3D_FLAGS)(1));
    }
    else {
        (*(void (**)(uint8_t *, uint64_t, bool))(*(int64_t *)self + 0x440))(self,0,true);
    }
    if (*(uint8_t **)(self + 0x300) != (uint8_t *)0x0) {
        ((AIProcess *)(*(uint8_t **)(self + 0x300)))->ClearEquippedItems((Actor *)(self));
    }
    ((TESObjectREFR *)((uint8_t *)self))->TESObjectREFR::ResetInventory(abLeveledOnly);
    v1 = ((TESObjectREFR *)((uint8_t *)self))->GetEditorDead();
    if (v1) {
        ((Actor *)(self))->AddDeathItems();
    }
    v3 = (*(int64_t (**)(uint8_t *))(*(int64_t *)self + 0x460))(self);
    if (v3 != 0) {
        v4 = ((uint8_t *)(((AIProcess *)(*(uint8_t **)(self + 0x300)))->GetActorPackageThatIsRunning()));
        ((TESObjectREFR *)((uint8_t *)self))->InitDefaultWorn(!(v4 != 0 && bit_21(*(uint32_t *)(v4 + 0x24))), true);
    }
    if ((*(int64_t *)(self + 0xe0) != 0) && (*(int64_t *)(*(int64_t *)(self + 0xe0) + 0x2a8) != 0)) {
        v5 = (uint8_t *)FUN_1401e2a30();
        v2 = FUN_1403ffea0((uint8_t *)self,v5,0x1d,true, (uint8_t *)0x0);
        if (v2 == 0) {
            this_01 = *(uint8_t **)(self + 0x100);
            v5 = (uint8_t *)FUN_1401e2990();
            v6 = ((uint8_t *)(((ExtraDataList *)(this_01))->GetLinkedRef((BGSKeyword *)(v5), true)));
            if (v6 == (uint8_t *)0x0) {
                PowerArmor::SwitchToPowerArmor(*(Actor *)(self), (TESObjectREFR *)((uint8_t *)0x0), false);
            }
        }
    }
    return;
}
}   // namespace f4m_140d79120

// @f4 0x140d79250
namespace f4m_140d79250 {
__int64 FUN_14008f820(__int64);
unsigned char FUN_140148a20(__int64, int);
unsigned char FUN_140148c40(__int64, __int64, int);
unsigned char FUN_140435df0(int, int);
void FUN_1404801f0(__int64, int, int);
unsigned char FUN_1409cc980(__int64);
void FUN_1409ce320(__int64, unsigned char);
void FUN_140d242f0(__int64);
unsigned char FUN_140da8700(__int64, int, unsigned char);
static __forceinline void Help_1(unsigned int& v1131, unsigned char& v1136, __int64& v1130, __int64& v1145, __int64& v1022, unsigned int& v1146, __int64& v1147, __int64& v1006, unsigned int& v1099, __int64& v1160, unsigned int& v1161, unsigned int& v1162)
{
    v1131 = (unsigned int)((int)(-1));
    v1136 = (unsigned char)FUN_140148a20((__int64)(v1130), (int)((int)(v1131)));
    if (v1136 != (unsigned char)0) {
        v1145 = (__int64)(v1022 + (__int64)104);
        v1146 = (unsigned int)((unsigned int)0);
        v1147 = (__int64)(v1006);
        v1136 = (unsigned char)FUN_140148c40((__int64)(v1145), (__int64)(v1147), (int)((int)(v1146)));
        if (v1099 != (unsigned int)0) {
            v1160 = (__int64)(*(__int64*)((char*)(v1006) + 224));
            v1161 = (unsigned int)(v1099);
            v1162 = (unsigned int)(*(int*)((char*)(v1160) + 20));
            v1136 = (unsigned char)FUN_140435df0((int)((int)(v1161)), (int)((int)(v1162)));
        }
    }
}

unsigned char FUN_140d79250(__int64 a0, int a1)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1013;
    __int64 v1022;
    unsigned char v1023;
    unsigned int v1024;
    __int64 v1025;
    __int64 v1038;
    unsigned char v1043;
    unsigned char v1052;
    __int64 v1053;
    __int64 v1066;
    unsigned char v1067;
    unsigned int v1068;
    __int64 v1069;
    __int64 v1083;
    
    __int64 v1085;
    unsigned int v1099;
    unsigned int v1100;
    unsigned int v1101;
    __int64 v1102;
    __int64 v1116;
    __int64 v1130;
    unsigned int v1131;
    unsigned char v1136;
    __int64 v1145;
    unsigned int v1146;
    __int64 v1147;
    __int64 v1160;
    unsigned int v1161;
    unsigned int v1162;
    unsigned char v1175;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 224));
    v1006 = (__int64)((__int64)(a0));
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 256));
    v1008 = (unsigned int)((unsigned int)(a1));
    v1013 = (__int64)FUN_14008f820((__int64)(v1007));
    v1022 = (__int64)(v1013);
    if (v1013 != (__int64)0) {
        __int64 v1084;
        if (v1013 != v1005) {
            if (v1008 != (unsigned int)(-1)) {
                v1023 = (unsigned char)((unsigned char)1);
                v1024 = (unsigned int)(v1008);
                v1025 = (__int64)(v1006);
                v1013 = (unsigned char)FUN_140da8700((__int64)(v1025), (int)((int)(v1024)), (unsigned char)(v1023));
                if ((unsigned char)(v1013) == (unsigned char)0) goto L140d7933b;
            }
            *(int*)((char*)(v1006) + 1088) &= (int)(-4097);
            v1038 = (__int64)(v1006);
            v1043 = (unsigned char)FUN_1409cc980((__int64)(v1038));
            if (v1043 != (unsigned char)0) {
                v1052 = (unsigned char)((unsigned char)1);
                v1053 = (__int64)(v1006);
                FUN_1409ce320((__int64)(v1053), (unsigned char)(v1052));
            }
            v1066 = (__int64)(*(__int64*)((char*)(v1006)));
            v1067 = (unsigned char)((unsigned char)1);
            v1068 = (unsigned int)((unsigned int)0);
            v1069 = (__int64)(v1006);
            ((void (*)(__int64, int, unsigned char))(*(__int64*)((char*)(v1066) + 1088)))((__int64)(v1069), (int)((int)(v1068)), (unsigned char)(v1067));
            v1083 = (__int64)(*(__int64*)((char*)(v1006)));
            v1084 = (__int64)(v1022);
            v1085 = (__int64)(v1006);
            ((void (*)(__int64, __int64))(*(__int64*)((char*)(v1083) + 1360)))((__int64)(v1085), (__int64)(v1084));
            v1099 = (unsigned int)(*(int*)((char*)(v1005) + 20));
            v1100 = (unsigned int)((unsigned int)0);
            v1101 = (unsigned int)((unsigned int)0);
            v1102 = (__int64)(v1006);
            FUN_1404801f0((__int64)(v1102), (int)((int)(v1101)), (int)((int)(v1100)));
            v1116 = (__int64)(v1005);
            FUN_140d242f0((__int64)(v1116));
            {
            v1130 = (__int64)(v1022 + (__int64)104);
            v1175 = (unsigned char)((unsigned char)1);
                Help_1(v1131, v1136, v1130, v1145, v1022, v1146, v1147, v1006, v1099, v1160, v1161, v1162);
                }
            
            goto L140d7933d;
        }
    }
    L140d7933b:;
    v1175 = (unsigned char)((unsigned char)0);
    L140d7933d:;
    return (unsigned char)(v1175);
}
}   // namespace f4m_140d79250

// @f4 0x140d79360
namespace f4m_140d79360 {
class Actor;
enum SIT_SLEEP_STATE { SitSleepNormal };
enum QUICK_FURN_INIT { PositionSucceeded = 1 };
class AIProcess {
public:
    char processData[0xdf];
    unsigned char ucProcessLevel;
    void ClearFurniture(Actor &, SIT_SLEEP_STATE);
};
class ExtraDataList {
public:
    bool IsUsingAnimPreloadData() const;
    void SetCachedScale(float af3DScale, float afRefScale);
};
class BGSKeyword : public TESForm {};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
    bool HasKeyword(const BGSKeyword *keyword) const { return HasKeyword(keyword, 0); }
};
class TESObjectCELL : public TESForm {
public:
    char cellData[0x24];
    unsigned char cCellState;
};
class NiAVObject {
public:
    char objectState[0x30];
    struct Transform { float rotation[12], translation[3], scale; } m_kLocal;
};
class TESObjectREFR : public TESForm {
public:
    struct Methods {
        void *refMethods[140];
        NiAVObject *(*Get3D)(TESObjectREFR*);
    };
    char referenceBases[0x30];
    IKeywordFormBase keywords;
    char referenceState[0xb8-0x58];
    TESObjectCELL *pParentCell;
    char loadedState[0x100-0xc0];
    ExtraDataList *spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool HasFormFlag(unsigned bit) const { return (static_cast<unsigned char>(iFormFlags >> bit) & 1) != 0; }
    NiAVObject *Get3D() { return (*reinterpret_cast<Methods**>(this))->Get3D(this); }
    float GetScale() const { return usRefScale * 0.01f; }
    void SetScale(float);
    bool IsPerch() const;
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x300-0x110];
    AIProcess *pCurrentProcess;
    int GetProcessLevel() const { return pCurrentProcess ? pCurrentProcess->ucProcessLevel : -1; }
    bool InitializeChairBedQuickAnim(TESObjectREFR &, unsigned, bool);
    QUICK_FURN_INIT InitializeChairBedQuickPosition();
    virtual bool PutActorInChairBedQuick(TESObjectREFR*, unsigned);
};
class PlayerCharacter : public Actor {
public:
    bool IsSleepingorResting();
};
template<class T> class BSTSingletonImplicit {
public:
    static T &QInstance();
};
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    TESForm *pObjectArray[394];
    static BGSKeyword *GetKeyword(unsigned id) {
        return static_cast<BGSKeyword*>(QInstance().pObjectArray[id]);
    }
};
extern PlayerCharacter *DAT_145aa4388;
extern BGSKeyword *FUN_1401e29d0();
namespace PowerArmor { void InitiatePowerArmorEnter(Actor&, TESObjectREFR&, bool); }

// src: PC_PDB_2019 0x140d79360
bool Actor::PutActorInChairBedQuick(TESObjectREFR *apFurniture, unsigned auiIndex) {
    bool initialized = false;
    if (!DAT_145aa4388->IsSleepingorResting() ||
        GetProcessLevel() == 0) {
        if (pCurrentProcess && !spExtraList->IsUsingAnimPreloadData())
            pCurrentProcess->ClearFurniture(*this, SitSleepNormal);
        if (apFurniture && !apFurniture->HasFormFlag(11) && !apFurniture->HasFormFlag(5)) {
            bool loaded = apFurniture->Get3D() && apFurniture->eModelState != 1;
            TESObjectCELL *cell = apFurniture->pParentCell;
            if (apFurniture->IsPerch() || loaded || (cell && cell->cCellState >= 2)) {
                initialized = InitializeChairBedQuickAnim(*apFurniture, auiIndex, !loaded);
                if (initialized) {
                    if (loaded || apFurniture->IsPerch())
                        initialized = InitializeChairBedQuickPosition() == PositionSucceeded;
                    if (initialized && apFurniture->keywords.HasKeyword(FUN_1401e29d0()))
                        PowerArmor::InitiatePowerArmorEnter(*this, *apFurniture, true);
                }
            }
            NiAVObject *root = Get3D();
            if (root && apFurniture->keywords.HasKeyword(BGSDefaultObjectManager::QInstance().GetKeyword(273))) {
                float scale = GetScale() / root->m_kLocal.scale;
                AddChange(0x80000000);
                spExtraList->SetCachedScale(root->m_kLocal.scale, GetScale());
                SetScale(scale);
            }
        }
    }
    return initialized;
}
}   // namespace f4m_140d79360

// @f4 0x140d79b00
namespace f4m_140d79b00 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class Nested
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual uint32_t unknown120();
};

class Actor
{
public:
    uint8_t unknown000[0x128];
    Nested unknown128;
    uint8_t unknown130[0x4];
    uint32_t flags134;

    bool IsOnMount(void) const;
    bool FUN_140d79b00(bool checkMount);
};

bool Actor::FUN_140d79b00(bool checkMount)
{
    bool result = false;
    if (checkMount || !IsOnMount())
    {
        uint32_t state = (flags134 >> 0x12) & 3;
        if (state != 1 && state != 3)
        {
            if (unknown128.unknown120())
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_140d79b00

// @f4 0x140d79c60
namespace f4m_140d79c60 {
void FUN_140e6fbc0(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d79c60(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        FUN_140e6fbc0(value1, arg0, 9);
    }
}
}   // namespace f4m_140d79c60

// @f4 0x140d79d30
namespace f4m_140d79d30 {
struct Object;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

unsigned char FUN_140e72ed0(unsigned __int64, Object*);

unsigned char FUN_140d79d30(Object* apThis)
{
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	unsigned char r0 = FUN_140e72ed0(v0, apThis);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140d79d30

// @f4 0x140d79e90
namespace f4m_140d79e90 {
extern "C" {
    extern void FUN_1401497f0(void* rcx);
}

void FUN_140d79e90(void* rcx) {
    void* rcx_ptr = *(void**)((uint8_t*)rcx + 0xe0);
    void* target_rcx = (void*)((uintptr_t)rcx_ptr + 0x68);
    
    FUN_1401497f0(target_rcx);
}
}   // namespace f4m_140d79e90

// @f4 0x140d79eb0
namespace f4m_140d79eb0 {
class ActorValueInfo;
class CombatController;
class Actor;

// src: PC_PDB_2019 (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (ActorValue: the health's info at 0xd8)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:

    char cData00[0xd8];
    ActorValueInfo* pHealth;   // 0xd8
};

enum DifficultyLevel
{
};

enum ACTOR_VALUE_MODIFIER
{
    ACTOR_VALUE_MODIFIER_PERMANENT = 0,
    ACTOR_VALUE_MODIFIER_TEMPORARY = 1,
    ACTOR_VALUE_MODIFIER_DAMAGE = 2
};

namespace GamePlayFormulas
{
    float GetDifficultyMultiplier(DifficultyLevel aeLevel, const ActorValueInfo& arActorValue, bool abPlayerTarget);
}

// src: PC_PDB_2019 (CombatController)
class CombatController
{
public:
    void DamagedByAttacker(Actor* apSource, float afHealthDamage);
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void ModTrackedDamage(Actor* apSource, float afHealthDamage);
};

class TESObjectREFR;

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueScriptFunctionCall(unsigned int auiFunction, TESObjectREFR* apRef, ...);
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    DifficultyLevel GetDifficultyLevel() const;
};

// src: PC_PDB_2019 (TESObjectREFR, 0x110 bytes)
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000();
    virtual void unresolved_vfunc_001();
    virtual void unresolved_vfunc_002();
    virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004();
    virtual void unresolved_vfunc_005();
    virtual void unresolved_vfunc_006();
    virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008();
    virtual void unresolved_vfunc_009();
    virtual void unresolved_vfunc_010();
    virtual void unresolved_vfunc_011();
    virtual void unresolved_vfunc_012();
    virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014();
    virtual void unresolved_vfunc_015();
    virtual void unresolved_vfunc_016();
    virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018();
    virtual void unresolved_vfunc_019();
    virtual void unresolved_vfunc_020();
    virtual void unresolved_vfunc_021();
    virtual void unresolved_vfunc_022();
    virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024();
    virtual void unresolved_vfunc_025();
    virtual void unresolved_vfunc_026();
    virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028();
    virtual void unresolved_vfunc_029();
    virtual void unresolved_vfunc_030();
    virtual void unresolved_vfunc_031();
    virtual void unresolved_vfunc_032();
    virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034();
    virtual void unresolved_vfunc_035();
    virtual void unresolved_vfunc_036();
    virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038();
    virtual void unresolved_vfunc_039();
    virtual void unresolved_vfunc_040();
    virtual void unresolved_vfunc_041();
    virtual void unresolved_vfunc_042();
    virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044();
    virtual void unresolved_vfunc_045();
    virtual void unresolved_vfunc_046();
    virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048();
    virtual void unresolved_vfunc_049();
    virtual void unresolved_vfunc_050();
    virtual void unresolved_vfunc_051();
    virtual void unresolved_vfunc_052();
    virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054();
    virtual void unresolved_vfunc_055();
    virtual void unresolved_vfunc_056();
    virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058();
    virtual void unresolved_vfunc_059();
    virtual void unresolved_vfunc_060();
    virtual void unresolved_vfunc_061();
    virtual void unresolved_vfunc_062();
    virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064();
    virtual void unresolved_vfunc_065();
    virtual void unresolved_vfunc_066();
    virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068();
    virtual void unresolved_vfunc_069();
    virtual void unresolved_vfunc_070();
    virtual void unresolved_vfunc_071();
    virtual void unresolved_vfunc_072();
    virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074();
    virtual void unresolved_vfunc_075();
    virtual void unresolved_vfunc_076();
    virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078();
    virtual void unresolved_vfunc_079();
    virtual void unresolved_vfunc_080();
    virtual void unresolved_vfunc_081();
    virtual void unresolved_vfunc_082();
    virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084();
    virtual void unresolved_vfunc_085();
    virtual void unresolved_vfunc_086();
    virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088();
    virtual void unresolved_vfunc_089();
    virtual void unresolved_vfunc_090();
    virtual void unresolved_vfunc_091();
    virtual void unresolved_vfunc_092();
    virtual void unresolved_vfunc_093();
    virtual void unresolved_vfunc_094();
    virtual void unresolved_vfunc_095();
    virtual void unresolved_vfunc_096();
    virtual void unresolved_vfunc_097();
    virtual void unresolved_vfunc_098();
    virtual void unresolved_vfunc_099();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual bool unresolved_vfunc_192(bool abArg);   // slot 192 (+0x600)

    char cData08[0x110 - 0x08];
};

// src: PC_PDB_2019 (MagicTarget: slot 4 tells whether the target ignores harm)
class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual bool IsInvulnerable() const;   // slot 4 (+0x20): name assumed

    char cData08[0x18 - 0x08];
};

enum
{
    LIFE_STATE_ALIVE = 0,
    LIFE_STATE_ESSENTIAL_DOWN = 7   // name assumed
};

// src: PC_PDB_2019 (Actor: the actor state bits at 0x130, the process at 0x300, the combat controller at 0x328, the flags at 0x43c)
class Actor : public TESObjectREFR, public MagicTarget
{
public:
    bool DoDamage(float afHealthDamage, Actor* apSource);
    bool CanKillMe(Actor* apSource) const;
    void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arActorValue, float afValue, Actor* apSource);
    void DamageActorValue(const ActorValueInfo& arActorValue, float afHealthDamage, Actor* apSource)
    {
        ModActorValue(ACTOR_VALUE_MODIFIER_DAMAGE, arActorValue, -afHealthDamage, apSource);
    }

    char cData128[0x130 - 0x128];
    unsigned int uiMoveMode : 14;       // 0x130
    unsigned int uiFlyState : 3;
    unsigned int uiLifeState : 4;
    unsigned int uiStateRest : 11;
    char cData134[0x300 - 0x134];
    AIProcess* pCurrentProcess;          // 0x300
    char cData308[0x328 - 0x308];
    CombatController* pCombatController; // 0x328
    char cData330[0x43c - 0x330];
    unsigned int uiFlags;                // 0x43c

    bool IsGodModeFlagSet() const
    {
        const bool bResult = (uiFlags >> 14) & 1;
        return bResult;
    }
    bool IsTrackedDamageBlocked() const
    {
        if (pCurrentProcess)
            return (uiFlags >> 18) & 1;
        return false;
    }
};

extern Actor* DAT_1459d6fd0;                    // the player as an actor
extern PlayerCharacter* DAT_145aa4388;          // the player
extern TaskQueueInterface* DAT_145ac64f0;       // the task queue

// Applies damage from the attacker (scaled by the difficulty when the player is involved) to the actor's health.
// src: PC_PDB_2019 0x140d79eb0
bool Actor::DoDamage(float afHealthDamage, Actor* apSource)
{
    if (IsInvulnerable() || IsGodModeFlagSet())
        return false;
    if (uiLifeState == LIFE_STATE_ESSENTIAL_DOWN && CanKillMe(apSource))
        uiLifeState = LIFE_STATE_ALIVE;
    float fDamage;
    if (this == DAT_1459d6fd0 || (apSource && apSource == DAT_1459d6fd0))
    {
        const bool bPlayerTarget = this == DAT_1459d6fd0;
        const ActorValueInfo& rHealth = *ActorValue::QInstance().pHealth;
        fDamage = GamePlayFormulas::GetDifficultyMultiplier(DAT_145aa4388->GetDifficultyLevel(), rHealth, bPlayerTarget) * afHealthDamage;
    }
    else
        fDamage = afHealthDamage;
    if (fDamage > 0.0f)
    {
        if (pCombatController)
            pCombatController->DamagedByAttacker(apSource, fDamage);
        if (this != DAT_1459d6fd0 && pCurrentProcess && !IsTrackedDamageBlocked() && CanKillMe(apSource))
            pCurrentProcess->ModTrackedDamage(apSource, fDamage);
        DamageActorValue(*ActorValue::QInstance().pHealth, fDamage, apSource);
        DAT_145ac64f0->QueueScriptFunctionCall(0x116c, this, static_cast<double>(afHealthDamage));
    }
    return unresolved_vfunc_192(false);
}
}   // namespace f4m_140d79eb0
