// src/f4staging/f4blk_140e60000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140e64090
namespace f4m_140e64090 {
class NiAVObject;
class BSSoundHandle
{
public:
    bool Play() throw();
    void SetObjectToFollow(NiAVObject* apObject) throw();
    char data[8];
};
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;
};
class BSAudioManager
{
public:
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afMinTime, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apData) throw();
};

BSAudioManager* FUN_141ac9a70() throw();

class FollowTarget_140e64090
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void Dummy66();
    virtual void Dummy67();
    virtual void Dummy68();
    virtual void Dummy69();
    virtual void Dummy70();
    virtual void Dummy71();
    virtual void Dummy72();
    virtual void Dummy73();
    virtual void Dummy74();
    virtual void Dummy75();
    virtual void Dummy76();
    virtual void Dummy77();
    virtual void Dummy78();
    virtual void Dummy79();
    virtual void Dummy80();
    virtual void Dummy81();
    virtual void Dummy82();
    virtual void Dummy83();
    virtual void Dummy84();
    virtual void Dummy85();
    virtual void Dummy86();
    virtual void Dummy87();
    virtual void Dummy88();
    virtual void Dummy89();
    virtual void Dummy90();
    virtual void Dummy91();
    virtual void Dummy92();
    virtual void Dummy93();
    virtual void Dummy94();
    virtual void Dummy95();
    virtual void Dummy96();
    virtual void Dummy97();
    virtual void Dummy98();
    virtual void Dummy99();
    virtual void Dummy100();
    virtual void Dummy101();
    virtual void Dummy102();
    virtual void Dummy103();
    virtual void Dummy104();
    virtual void Dummy105();
    virtual void Dummy106();
    virtual void Dummy107();
    virtual void Dummy108();
    virtual void Dummy109();
    virtual void Dummy110();
    virtual void Dummy111();
    virtual void Dummy112();
    virtual void Dummy113();
    virtual void Dummy114();
    virtual void Dummy115();
    virtual void Dummy116();
    virtual void Dummy117();
    virtual void Dummy118();
    virtual void Dummy119();
    virtual void Dummy120();
    virtual void Dummy121();
    virtual void Dummy122();
    virtual void Dummy123();
    virtual void Dummy124();
    virtual void Dummy125();
    virtual void Dummy126();
    virtual void Dummy127();
    virtual void Dummy128();
    virtual void Dummy129();
    virtual void Dummy130();
    virtual void Dummy131();
    virtual void Dummy132();
    virtual void Dummy133();
    virtual void Dummy134();
    virtual void Dummy135();
    virtual void Dummy136();
    virtual void Dummy137();
    virtual void Dummy138();
    virtual void Dummy139();
    virtual NiAVObject* GetNode();      // 0x460
};

struct SoundOwner_140e64090
{
    char pad00[0x3d4];
    BSSoundHandle handle;               // 0x3d4
};

struct Process_140e64090
{
    char pad00[0x10];
    SoundOwner_140e64090* pOwner;       // 0x10
};

struct Item_140e64090
{
    char pad00[0x20];
    char descriptor[1];                 // 0x20
};

struct EquippedItem_140e64090
{
    char pad00[0x188];
    Item_140e64090* pItem;              // 0x188
};

struct Closure_140e64090
{
    Process_140e64090* pProcess;        // 0x00
    FollowTarget_140e64090** ppFollow;  // 0x08
    int FUN_140e64090(EquippedItem_140e64090* const* arEquippedItem);
};

int Closure_140e64090::FUN_140e64090(EquippedItem_140e64090* const* arEquippedItem)
{
    Item_140e64090* item = (*arEquippedItem)->pItem;
    int result = 1;
    if (item)
    {
        BSSoundHandle& handle = pProcess->pOwner->handle;
        FUN_141ac9a70()->GetSoundHandle(handle, *(const BSISoundDescriptor*)item->descriptor, 0.0f, 0, 0);
        handle.SetObjectToFollow((*ppFollow)->GetNode());
        handle.Play();
        result = 0;
    }
    return result;
}
}   // namespace f4m_140e64090

// @f4 0x140e641b0
namespace f4m_140e641b0 {
extern BSSpinLock DAT_145ac7518;
extern uint32_t DAT_145ac74d0;

struct Elem140e641b0 {
    uint64_t unk0;
    void* p8;
    uint32_t v[3];
    uint32_t unk1c;
};

extern Elem140e641b0 DAT_145ac7520[];

bool FUN_140e641b0(void* key, const uint32_t* val) {
    DAT_145ac7518.Lock();
    uint32_t n = DAT_145ac74d0;
    bool found = false;
    for (uint32_t i = 0; i < n; ++i) {
        found = (DAT_145ac7520[i].p8 == key);
        if (found) {
            DAT_145ac7520[i].v[0] = val[0];
            DAT_145ac7520[i].v[1] = val[1];
            DAT_145ac7520[i].v[2] = val[2];
            i = n;
        }
    }
    DAT_145ac7518.Unlock();
    return found;
}
}   // namespace f4m_140e641b0

// @f4 0x140e64270
namespace f4m_140e64270 {
struct Object_140e64270
{
    uint32_t key;
    uint32_t unk04;
    void* value;
};

struct Container_140e64270
{
    uint8_t unk00[0x2e8];
    Object_140e64270* entries;
    uint64_t unk2f0;
    uint32_t count;
    uint32_t unk2fc;
    uint64_t lock;
};

struct Query_140e64270
{
    uint8_t unk00[0x14];
    uint32_t key;
};

void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

struct Guard_140e64270
{
    void* lock;
    explicit Guard_140e64270(void* l) : lock(l) { FUN_141b10930(lock); }
    ~Guard_140e64270() { if (lock) FUN_141b10bf0(lock); }
};

void* FUN_140e64270(Container_140e64270* container, Query_140e64270* query)
{
    Guard_140e64270 guard(&container->lock);

    uint32_t count = container->count;
    uint32_t searchKey = query->key;
    int index = -1;
    bool found = false;
    void* result = 0;

    if (count == 0)
        index = 0;
    else
    {
        int high = (int)count - 1;
        int low = 0;
        if (high >= 0)
        {
            while (low <= high && index == -1)
            {
                uint32_t mid = low + ((high - low) >> 1);
                Object_140e64270* entry = &container->entries[mid];
                if (searchKey <= entry->key)
                {
                    int cmp = (searchKey < entry->key) ? -1 : 0;
                    if (cmp > 0)
                        low = mid + 1;
                    else if (cmp < 0)
                        high = mid - 1;
                    else
                    {
                        index = mid;
                        found = true;
                    }
                }
                else
                    low = mid + 1;
            }
        }
        if (index == -1)
            index = low;
    }

    uint32_t chosen = found ? (uint32_t)index : 0xffffffffu;
    if (chosen != 0xffffffffu)
        result = container->entries[chosen].value;
    return result;
}
}   // namespace f4m_140e64270

// @f4 0x140e64360
namespace f4m_140e64360 {
// Global data (from DECLS.txt)
extern "C" float DAT_14371a538;           // fTeammateAggroOnDistancefromPlayer.uValue.f
extern "C" unsigned __int64 DAT_145aa4388;  // pPlayer.m_pObject

// Actor type - fields at offsets used by this function
struct Actor {
    void* vtable;
    char pad8[0x128];
    unsigned int nLifeState;     // offset 0x130
    char pad134[0x19c];
    unsigned int m_uFlags;       // offset 0x2d0
};

extern "C" Actor* DAT_1459d6fd0;          // TESObjectREFR::pPlayerRefr

// Callee declarations
extern "C" char FUN_140dfe140(Actor* apActor);  // Actor::IsInCombatantFaction
extern "C" char FUN_140dfe180(Actor* apActor);  // Actor::AreCombatTargetsInCombatantFaction
extern "C" float FUN_14040f6f0(Actor* apTarget, unsigned __int64 pObject, int param1, int param2, char param3);  // TESObjectREFR::GetDistanceSqFromReference
extern "C" char FUN_140dff960(Actor* apOwner, Actor* apTarget);  // Actor::IsInCombatWithActor
extern "C" char FUN_140d906e0(Actor* apOwner, Actor* apTarget, unsigned char tag);  // Actor::GetShouldAttackActor

bool FUN_140e64360(Actor* apOwner, Actor* apTarget)  // src: PDB 1.10.155 ('anonymous namespace'::CheckShouldAggro)
{
    unsigned int ownerFlags = apOwner->m_uFlags;

    if (((unsigned char)(ownerFlags >> 0x1a) & 1) == 0 || apTarget == DAT_1459d6fd0)
    {
        if (FUN_140dfe140(apOwner)
            || !FUN_140dfe140(apTarget)
            || FUN_140dfe180(apTarget) == 0)
        {
            unsigned int targetFlags = apTarget->m_uFlags;
            if (((unsigned char)(targetFlags >> 0x1a) & 1) != 0)
            {
                float f = DAT_14371a538;
                float fSquared = f * f;
                float distance = FUN_14040f6f0(apTarget, DAT_145aa4388, 0, 0, 1);
                if (distance >= fSquared)
                {
                    goto fail;
                }
            }
            if ((char)((char(__fastcall*)(Actor*, int))(*(void***)apTarget)[0x600 / 8])(apTarget, 0))
            {
                goto fail;
            }
            unsigned int lifeState = apTarget->nLifeState;
            if ((lifeState & 0x1e0000) == 0x60000)
            {
                goto fail;
            }
            if (FUN_140dff960(apOwner, apTarget))
            {
                goto fail;
            }
            if (FUN_140d906e0(apOwner, apTarget, 255))
            {
                return true;
            }
        }
    }
fail:
    return false;
}
}   // namespace f4m_140e64360

// @f4 0x140e64600
namespace f4m_140e64600 {
struct Entity_140e64600
{
    void** vtable;
    uint8_t unk08[0x2c8];
    uint32_t flags2d0;
    uint8_t unk2d4[0x168];
    uint32_t flags43c;
};

extern void* DAT_145aa4388;

bool FUN_140dff2b0(Entity_140e64600* entity);
bool FUN_140dff960(Entity_140e64600* entity, Entity_140e64600* other);
bool FUN_140d828a0(Entity_140e64600* other);

bool FUN_140e64600(Entity_140e64600* other, Entity_140e64600* entity)
{
    bool result = false;

    if (entity != DAT_145aa4388) {
        if (!((bool (__fastcall *)(Entity_140e64600*))other->vtable[0x7f0 / 8])(other)) {
            if (FUN_140dff2b0(entity)) {
                if (!((uint8_t)(entity->flags2d0 >> 14) & 1)) {
                    if (!((bool (__fastcall *)(Entity_140e64600*, uint32_t))entity->vtable[0x600 / 8])(entity, 0)) {
                        if (!FUN_140dff960(entity, other)) {
                            if (!FUN_140d828a0(other)) {
                                if (!((uint8_t)(other->flags43c >> 3) & 1))
                                    result = true;
                            }
                        }
                    }
                }
            }
        }
    }

    return result;
}
}   // namespace f4m_140e64600

// @f4 0x140e64810
namespace f4m_140e64810 {
// src: PC_PDB_2019 0x140e64810

class TESPackage;
class AIProcess;

class TESAIForm
{
public:
    bool HasAnAggroRadius() const;
};

class TESActorBase
{
public:
    char pad000[0xf8];
    TESAIForm m_aiForm;             // +0x0f8
};

enum ACTOR_AGGRO_RADIUS
{
    AGGRO_RADIUS_NEAR = 2,
    AGGRO_RADIUS_FAR = 3
};

class Actor
{
public:
    void** m_vtbl;                  // +0x000
    char pad008[0x128];
    unsigned int m_stateFlags130;   // +0x130
    char pad134[0x19c];
    unsigned int m_uFlags;          // +0x2d0
    char pad2d4[0x2c];
    AIProcess* pCurrentProcess;     // +0x300
    char pad308[0x134];
    unsigned int uiFlags;           // +0x43c
    char pad440[0x50];

    TESActorBase* GetActorBase() const;
    bool IsKnockedOut() const;
    bool IsInCombatWithActor(Actor* apOther) const;
    bool IsTargetInAggroRadius(Actor* apOther, ACTOR_AGGRO_RADIUS aeRadius);
    bool GetShouldAttackActor(Actor* apOther, char a3);
};

class TESPackage
{
public:
    char pad000[0x24];
    unsigned char m_type24;         // +0x024
};

typedef bool (*VfnTwoArgs)(void*, int);
typedef bool (*VfnOneArg)(void*);

extern Actor* DAT_145aa4388;

extern "C" TESPackage* FUN_140e72bb0(AIProcess* apProcess);

namespace
{
bool CheckAggroRadius(Actor* apOwner, Actor* apTarget)
{
    bool bResult = false;

    if (!apOwner->GetActorBase()->m_aiForm.HasAnAggroRadius())
        goto done;
    if (((VfnTwoArgs*)apTarget->m_vtbl)[0xc0](apTarget, 0))
        goto done;
    if (apTarget->IsKnockedOut())
        goto done;
    {
        unsigned int uHigh = apTarget->m_uFlags >> 31;
        bool bHigh = (uHigh & 1) != 0;
        if (bHigh)
            goto done;
    }
    if ((apTarget->m_stateFlags130 & 0x1e0000) == 0x60000)
        goto done;
    if (apTarget == DAT_145aa4388)
    {
        unsigned int uHighOwner = apOwner->uiFlags >> 11;
        bool bHighOwner = (uHighOwner & 1) != 0;
        if (bHighOwner)
            goto done;
    }
    bool bFlag = ((VfnOneArg*)apOwner->m_vtbl)[0xfe](apOwner);
    ACTOR_AGGRO_RADIUS eRadius = (ACTOR_AGGRO_RADIUS)(3 + (bFlag ? -1 : 0));
    if (!apOwner->IsTargetInAggroRadius(apTarget, eRadius))
        goto done;
    if (apOwner->IsInCombatWithActor(apTarget))
        goto done;
    if (!apOwner->GetShouldAttackActor(apTarget, 1))
        goto done;
    {
        TESPackage* pPackage = FUN_140e72bb0(apOwner->pCurrentProcess);
        bResult = !(pPackage && pPackage->m_type24 == 0xe);
    }
done:
    return bResult;
}
}
}   // namespace f4m_140e64810

// @f4 0x140e64940
namespace f4m_140e64940 {
class Actor
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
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
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual bool IsCommandedActor(bool abFlag) const;

    bool IsProcessingTresPassAlarm();

    char pad8[0x2d0 - 8];
    uint32_t uiBoolBits;
    char pad2d4[0x43c - 0x2d4];
    uint32_t uiBoolFlags;

    bool IsBit26() const { return (uiBoolBits >> 26) & 1; }
    bool IsBit12() const { return (uiBoolFlags >> 12) & 1; }
};

extern Actor* DAT_145aa4388;

namespace {
bool CheckShouldCallTrespassAlarm(Actor* apOwner, Actor* apTarget)
{
    return !(apTarget == DAT_145aa4388 && apOwner->IsBit26()) && apTarget->IsBit12()
        && !apTarget->IsCommandedActor(false) && !apOwner->IsProcessingTresPassAlarm();
}
}

bool (*g_keep_140e64940)(Actor*, Actor*) = CheckShouldCallTrespassAlarm;
}   // namespace f4m_140e64940

// @f4 0x140e649b0
namespace f4m_140e649b0 {
// Bit flags owned by class Owner (src: PC_PDB_2019 type name; the member names are guesses).
template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(T auiBit) const { return ((m_uFlags >> auiBit) & 1) != 0; }
    void ClearBit(T auiBit) { m_uFlags &= ~(T(1) << auiBit); }

    T m_uFlags;
};

class TESFaction {
public:
    bool GetPCAnEnemy();
};

// Only the members this function uses are named. Virtual slots 0x00-0xBF, 0xC1-0xD8, 0xDA-0xFD and 0xFF-0x133 are
// unnamed placeholders: they only put the named virtuals at their real vtable offsets (checked against the
// PlayerCharacter vftable).
class Actor {
public:
    virtual void Unk000(); virtual void Unk001(); virtual void Unk002(); virtual void Unk003();
    virtual void Unk004(); virtual void Unk005(); virtual void Unk006(); virtual void Unk007();
    virtual void Unk008(); virtual void Unk009(); virtual void Unk00A(); virtual void Unk00B();
    virtual void Unk00C(); virtual void Unk00D(); virtual void Unk00E(); virtual void Unk00F();
    virtual void Unk010(); virtual void Unk011(); virtual void Unk012(); virtual void Unk013();
    virtual void Unk014(); virtual void Unk015(); virtual void Unk016(); virtual void Unk017();
    virtual void Unk018(); virtual void Unk019(); virtual void Unk01A(); virtual void Unk01B();
    virtual void Unk01C(); virtual void Unk01D(); virtual void Unk01E(); virtual void Unk01F();
    virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023();
    virtual void Unk024(); virtual void Unk025(); virtual void Unk026(); virtual void Unk027();
    virtual void Unk028(); virtual void Unk029(); virtual void Unk02A(); virtual void Unk02B();
    virtual void Unk02C(); virtual void Unk02D(); virtual void Unk02E(); virtual void Unk02F();
    virtual void Unk030(); virtual void Unk031(); virtual void Unk032(); virtual void Unk033();
    virtual void Unk034(); virtual void Unk035(); virtual void Unk036(); virtual void Unk037();
    virtual void Unk038(); virtual void Unk039(); virtual void Unk03A(); virtual void Unk03B();
    virtual void Unk03C(); virtual void Unk03D(); virtual void Unk03E(); virtual void Unk03F();
    virtual void Unk040(); virtual void Unk041(); virtual void Unk042(); virtual void Unk043();
    virtual void Unk044(); virtual void Unk045(); virtual void Unk046(); virtual void Unk047();
    virtual void Unk048(); virtual void Unk049(); virtual void Unk04A(); virtual void Unk04B();
    virtual void Unk04C(); virtual void Unk04D(); virtual void Unk04E(); virtual void Unk04F();
    virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053();
    virtual void Unk054(); virtual void Unk055(); virtual void Unk056(); virtual void Unk057();
    virtual void Unk058(); virtual void Unk059(); virtual void Unk05A(); virtual void Unk05B();
    virtual void Unk05C(); virtual void Unk05D(); virtual void Unk05E(); virtual void Unk05F();
    virtual void Unk060(); virtual void Unk061(); virtual void Unk062(); virtual void Unk063();
    virtual void Unk064(); virtual void Unk065(); virtual void Unk066(); virtual void Unk067();
    virtual void Unk068(); virtual void Unk069(); virtual void Unk06A(); virtual void Unk06B();
    virtual void Unk06C(); virtual void Unk06D(); virtual void Unk06E(); virtual void Unk06F();
    virtual void Unk070(); virtual void Unk071(); virtual void Unk072(); virtual void Unk073();
    virtual void Unk074(); virtual void Unk075(); virtual void Unk076(); virtual void Unk077();
    virtual void Unk078(); virtual void Unk079(); virtual void Unk07A(); virtual void Unk07B();
    virtual void Unk07C(); virtual void Unk07D(); virtual void Unk07E(); virtual void Unk07F();
    virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083();
    virtual void Unk084(); virtual void Unk085(); virtual void Unk086(); virtual void Unk087();
    virtual void Unk088(); virtual void Unk089(); virtual void Unk08A(); virtual void Unk08B();
    virtual void Unk08C(); virtual void Unk08D(); virtual void Unk08E(); virtual void Unk08F();
    virtual void Unk090(); virtual void Unk091(); virtual void Unk092(); virtual void Unk093();
    virtual void Unk094(); virtual void Unk095(); virtual void Unk096(); virtual void Unk097();
    virtual void Unk098(); virtual void Unk099(); virtual void Unk09A(); virtual void Unk09B();
    virtual void Unk09C(); virtual void Unk09D(); virtual void Unk09E(); virtual void Unk09F();
    virtual void Unk0A0(); virtual void Unk0A1(); virtual void Unk0A2(); virtual void Unk0A3();
    virtual void Unk0A4(); virtual void Unk0A5(); virtual void Unk0A6(); virtual void Unk0A7();
    virtual void Unk0A8(); virtual void Unk0A9(); virtual void Unk0AA(); virtual void Unk0AB();
    virtual void Unk0AC(); virtual void Unk0AD(); virtual void Unk0AE(); virtual void Unk0AF();
    virtual void Unk0B0(); virtual void Unk0B1(); virtual void Unk0B2(); virtual void Unk0B3();
    virtual void Unk0B4(); virtual void Unk0B5(); virtual void Unk0B6(); virtual void Unk0B7();
    virtual void Unk0B8(); virtual void Unk0B9(); virtual void Unk0BA(); virtual void Unk0BB();
    virtual void Unk0BC(); virtual void Unk0BD(); virtual void Unk0BE(); virtual void Unk0BF();
    virtual bool IsDead(bool abNotEssential) const;                    // slot 0xC0
    virtual void Unk0C1(); virtual void Unk0C2(); virtual void Unk0C3(); virtual void Unk0C4();
    virtual void Unk0C5(); virtual void Unk0C6(); virtual void Unk0C7(); virtual void Unk0C8();
    virtual void Unk0C9(); virtual void Unk0CA(); virtual void Unk0CB(); virtual void Unk0CC();
    virtual void Unk0CD(); virtual void Unk0CE(); virtual void Unk0CF(); virtual void Unk0D0();
    virtual void Unk0D1(); virtual void Unk0D2(); virtual void Unk0D3(); virtual void Unk0D4();
    virtual void Unk0D5(); virtual void Unk0D6(); virtual void Unk0D7(); virtual void Unk0D8();
    virtual uint32_t GetCrimeGoldValue(const TESFaction* apFaction) const;   // slot 0xD9
    virtual void Unk0DA(); virtual void Unk0DB(); virtual void Unk0DC(); virtual void Unk0DD();
    virtual void Unk0DE(); virtual void Unk0DF(); virtual void Unk0E0(); virtual void Unk0E1();
    virtual void Unk0E2(); virtual void Unk0E3(); virtual void Unk0E4(); virtual void Unk0E5();
    virtual void Unk0E6(); virtual void Unk0E7(); virtual void Unk0E8(); virtual void Unk0E9();
    virtual void Unk0EA(); virtual void Unk0EB(); virtual void Unk0EC(); virtual void Unk0ED();
    virtual void Unk0EE(); virtual void Unk0EF(); virtual void Unk0F0(); virtual void Unk0F1();
    virtual void Unk0F2(); virtual void Unk0F3(); virtual void Unk0F4(); virtual void Unk0F5();
    virtual void Unk0F6(); virtual void Unk0F7(); virtual void Unk0F8(); virtual void Unk0F9();
    virtual void Unk0FA(); virtual void Unk0FB(); virtual void Unk0FC(); virtual void Unk0FD();
    virtual bool Unk0FE();   // slot 0xFE, meaning unknown (the player version returns bit 1 of the byte at +0xDFF)
    virtual void Unk0FF(); virtual void Unk100(); virtual void Unk101(); virtual void Unk102();
    virtual void Unk103(); virtual void Unk104(); virtual void Unk105(); virtual void Unk106();
    virtual void Unk107(); virtual void Unk108(); virtual void Unk109(); virtual void Unk10A();
    virtual void Unk10B(); virtual void Unk10C(); virtual void Unk10D(); virtual void Unk10E();
    virtual void Unk10F(); virtual void Unk110(); virtual void Unk111(); virtual void Unk112();
    virtual void Unk113(); virtual void Unk114(); virtual void Unk115(); virtual void Unk116();
    virtual void Unk117(); virtual void Unk118(); virtual void Unk119(); virtual void Unk11A();
    virtual void Unk11B(); virtual void Unk11C(); virtual void Unk11D(); virtual void Unk11E();
    virtual void Unk11F(); virtual void Unk120(); virtual void Unk121(); virtual void Unk122();
    virtual void Unk123(); virtual void Unk124(); virtual void Unk125(); virtual void Unk126();
    virtual void Unk127(); virtual void Unk128(); virtual void Unk129(); virtual void Unk12A();
    virtual void Unk12B(); virtual void Unk12C(); virtual void Unk12D(); virtual void Unk12E();
    virtual void Unk12F(); virtual void Unk130(); virtual void Unk131(); virtual void Unk132();
    virtual void Unk133();
    virtual uint32_t GetViolentCrimeGold(const TESFaction* apFaction) const;      // slot 0x134 (guessed name)
    virtual uint32_t GetNonViolentCrimeGold(const TESFaction* apFaction) const;   // slot 0x135 (guessed name)

    bool IsFightingOrAlarmed() const;
    bool IsPlayerResistingArrest();
    TESFaction* GetCrimeTrackingFaction() const;

    // Unknown members (placeholders).
    uint64_t uiUnknown008, uiUnknown010, uiUnknown018, uiUnknown020, uiUnknown028, uiUnknown030;
    uint64_t uiUnknown038, uiUnknown040, uiUnknown048, uiUnknown050, uiUnknown058, uiUnknown060;
    uint64_t uiUnknown068, uiUnknown070, uiUnknown078, uiUnknown080, uiUnknown088, uiUnknown090;
    uint64_t uiUnknown098, uiUnknown0A0, uiUnknown0A8, uiUnknown0B0, uiUnknown0B8, uiUnknown0C0;
    uint64_t uiUnknown0C8, uiUnknown0D0, uiUnknown0D8, uiUnknown0E0, uiUnknown0E8, uiUnknown0F0;
    uint64_t uiUnknown0F8, uiUnknown100, uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    uint64_t uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148, uiUnknown150;
    uint64_t uiUnknown158, uiUnknown160, uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    uint64_t uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8, uiUnknown1B0;
    uint64_t uiUnknown1B8, uiUnknown1C0, uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0;
    uint64_t uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200, uiUnknown208, uiUnknown210;
    uint64_t uiUnknown218, uiUnknown220, uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240;
    uint64_t uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260, uiUnknown268, uiUnknown270;
    uint64_t uiUnknown278, uiUnknown280, uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0;
    uint64_t uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0, uiUnknown2C8;
    NiTFlags<unsigned int, Actor> m_uFlags;   // +0x2D0
    uint32_t uiUnknown2D4;
};

class PlayerCharacter : public Actor {
public:
    // Unknown members (placeholders).
    uint64_t uiUnknown2D8, uiUnknown2E0, uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300;
    uint64_t uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320, uiUnknown328, uiUnknown330;
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360;
    uint64_t uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380, uiUnknown388, uiUnknown390;
    uint64_t uiUnknown398, uiUnknown3A0, uiUnknown3A8, uiUnknown3B0, uiUnknown3B8, uiUnknown3C0;
    uint64_t uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0, uiUnknown3E8, uiUnknown3F0;
    uint64_t uiUnknown3F8, uiUnknown400, uiUnknown408, uiUnknown410, uiUnknown418, uiUnknown420;
    uint64_t uiUnknown428, uiUnknown430, uiUnknown438, uiUnknown440, uiUnknown448, uiUnknown450;
    uint64_t uiUnknown458, uiUnknown460, uiUnknown468, uiUnknown470, uiUnknown478, uiUnknown480;
    uint64_t uiUnknown488, uiUnknown490, uiUnknown498, uiUnknown4A0, uiUnknown4A8, uiUnknown4B0;
    uint64_t uiUnknown4B8, uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8, uiUnknown4E0;
    uint64_t uiUnknown4E8, uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508, uiUnknown510;
    uint64_t uiUnknown518, uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538, uiUnknown540;
    uint64_t uiUnknown548, uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568, uiUnknown570;
    uint64_t uiUnknown578, uiUnknown580, uiUnknown588, uiUnknown590, uiUnknown598, uiUnknown5A0;
    uint64_t uiUnknown5A8, uiUnknown5B0, uiUnknown5B8, uiUnknown5C0, uiUnknown5C8, uiUnknown5D0;
    uint64_t uiUnknown5D8, uiUnknown5E0, uiUnknown5E8, uiUnknown5F0, uiUnknown5F8, uiUnknown600;
    uint64_t uiUnknown608, uiUnknown610, uiUnknown618, uiUnknown620, uiUnknown628, uiUnknown630;
    uint64_t uiUnknown638, uiUnknown640, uiUnknown648, uiUnknown650, uiUnknown658, uiUnknown660;
    uint64_t uiUnknown668, uiUnknown670, uiUnknown678, uiUnknown680, uiUnknown688, uiUnknown690;
    uint64_t uiUnknown698, uiUnknown6A0, uiUnknown6A8, uiUnknown6B0, uiUnknown6B8, uiUnknown6C0;
    uint64_t uiUnknown6C8, uiUnknown6D0, uiUnknown6D8, uiUnknown6E0, uiUnknown6E8, uiUnknown6F0;
    uint64_t uiUnknown6F8, uiUnknown700, uiUnknown708, uiUnknown710, uiUnknown718, uiUnknown720;
    uint64_t uiUnknown728, uiUnknown730, uiUnknown738, uiUnknown740, uiUnknown748, uiUnknown750;
    uint64_t uiUnknown758, uiUnknown760, uiUnknown768, uiUnknown770, uiUnknown778, uiUnknown780;
    uint64_t uiUnknown788, uiUnknown790, uiUnknown798, uiUnknown7A0, uiUnknown7A8, uiUnknown7B0;
    uint64_t uiUnknown7B8, uiUnknown7C0, uiUnknown7C8, uiUnknown7D0, uiUnknown7D8, uiUnknown7E0;
    uint64_t uiUnknown7E8, uiUnknown7F0, uiUnknown7F8, uiUnknown800, uiUnknown808, uiUnknown810;
    uint64_t uiUnknown818, uiUnknown820, uiUnknown828, uiUnknown830, uiUnknown838, uiUnknown840;
    uint64_t uiUnknown848, uiUnknown850, uiUnknown858, uiUnknown860, uiUnknown868, uiUnknown870;
    uint64_t uiUnknown878, uiUnknown880, uiUnknown888, uiUnknown890, uiUnknown898, uiUnknown8A0;
    uint64_t uiUnknown8A8, uiUnknown8B0, uiUnknown8B8, uiUnknown8C0, uiUnknown8C8, uiUnknown8D0;
    uint64_t uiUnknown8D8, uiUnknown8E0, uiUnknown8E8, uiUnknown8F0, uiUnknown8F8, uiUnknown900;
    uint64_t uiUnknown908, uiUnknown910, uiUnknown918, uiUnknown920, uiUnknown928, uiUnknown930;
    uint64_t uiUnknown938, uiUnknown940, uiUnknown948, uiUnknown950, uiUnknown958, uiUnknown960;
    uint64_t uiUnknown968, uiUnknown970, uiUnknown978, uiUnknown980, uiUnknown988, uiUnknown990;
    uint64_t uiUnknown998, uiUnknown9A0, uiUnknown9A8, uiUnknown9B0, uiUnknown9B8, uiUnknown9C0;
    uint64_t uiUnknown9C8, uiUnknown9D0, uiUnknown9D8, uiUnknown9E0, uiUnknown9E8, uiUnknown9F0;
    uint64_t uiUnknown9F8, uiUnknownA00, uiUnknownA08, uiUnknownA10, uiUnknownA18, uiUnknownA20;
    uint64_t uiUnknownA28;
    uint32_t uiUnknownA30;   // +0xA30 meaning unknown
    uint32_t uiUnknownA34;
    uint64_t uiUnknownA38, uiUnknownA40, uiUnknownA48, uiUnknownA50, uiUnknownA58, uiUnknownA60;
    uint64_t uiUnknownA68, uiUnknownA70, uiUnknownA78, uiUnknownA80, uiUnknownA88, uiUnknownA90;
    uint64_t uiUnknownA98, uiUnknownAA0, uiUnknownAA8, uiUnknownAB0, uiUnknownAB8, uiUnknownAC0;
    uint64_t uiUnknownAC8, uiUnknownAD0, uiUnknownAD8, uiUnknownAE0, uiUnknownAE8, uiUnknownAF0;
    uint64_t uiUnknownAF8, uiUnknownB00, uiUnknownB08, uiUnknownB10, uiUnknownB18, uiUnknownB20;
    uint64_t uiUnknownB28, uiUnknownB30, uiUnknownB38, uiUnknownB40, uiUnknownB48, uiUnknownB50;
    uint64_t uiUnknownB58, uiUnknownB60, uiUnknownB68, uiUnknownB70, uiUnknownB78, uiUnknownB80;
    uint64_t uiUnknownB88, uiUnknownB90, uiUnknownB98, uiUnknownBA0, uiUnknownBA8, uiUnknownBB0;
    uint64_t uiUnknownBB8, uiUnknownBC0, uiUnknownBC8, uiUnknownBD0, uiUnknownBD8, uiUnknownBE0;
    uint64_t uiUnknownBE8, uiUnknownBF0, uiUnknownBF8, uiUnknownC00, uiUnknownC08, uiUnknownC10;
    uint64_t uiUnknownC18, uiUnknownC20, uiUnknownC28, uiUnknownC30, uiUnknownC38, uiUnknownC40;
    uint64_t uiUnknownC48, uiUnknownC50, uiUnknownC58, uiUnknownC60, uiUnknownC68, uiUnknownC70;
    uint64_t uiUnknownC78, uiUnknownC80, uiUnknownC88, uiUnknownC90, uiUnknownC98, uiUnknownCA0;
    uint64_t uiUnknownCA8, uiUnknownCB0, uiUnknownCB8, uiUnknownCC0, uiUnknownCC8, uiUnknownCD0;
    uint64_t uiUnknownCD8, uiUnknownCE0, uiUnknownCE8, uiUnknownCF0, uiUnknownCF8, uiUnknownD00;
    uint64_t uiUnknownD08, uiUnknownD10, uiUnknownD18, uiUnknownD20, uiUnknownD28, uiUnknownD30;
    uint64_t uiUnknownD38, uiUnknownD40, uiUnknownD48, uiUnknownD50, uiUnknownD58, uiUnknownD60;
    uint64_t uiUnknownD68, uiUnknownD70, uiUnknownD78, uiUnknownD80, uiUnknownD88, uiUnknownD90;
    uint64_t uiUnknownD98, uiUnknownDA0, uiUnknownDA8, uiUnknownDB0, uiUnknownDB8, uiUnknownDC0;
    uint64_t uiUnknownDC8, uiUnknownDD0, uiUnknownDD8, uiUnknownDE0, uiUnknownDE8, uiUnknownDF0;
    uint8_t ucUnknownDF8, ucUnknownDF9, ucUnknownDFA, ucUnknownDFB, ucUnknownDFC, ucUnknownDFD, ucUnknownDFE;
    uint8_t ucUnknownDFF;
    uint8_t ucUnknownE00;   // +0xE00 meaning unknown
};

extern PlayerCharacter* DAT_145aa4388;   // the player

extern SettingT<GameSettingCollection> iArrestOnSightNonViolent;
extern SettingT<GameSettingCollection> iArrestOnSightViolent;

namespace {

// src: PC_PDB_2019 0x140e649b0
bool CheckShouldArrest(Actor* apOwner, Actor* apTarget)
{
    bool bResult = false;

    if ((DAT_145aa4388->ucUnknownE00 & 2) == 0 && apOwner->m_uFlags.GetBit(30) && !apTarget->IsDead(false) &&
        !apOwner->IsFightingOrAlarmed() && !apOwner->IsPlayerResistingArrest() && apTarget == DAT_145aa4388 &&
        DAT_145aa4388->uiUnknownA30 <= 0) {
        if (DAT_145aa4388->Unk0FE() && DAT_145aa4388->m_uFlags.GetBit(15)) {
            bResult = true;
            DAT_145aa4388->m_uFlags.ClearBit(15);
        } else {
            TESFaction* pFaction = apOwner->GetCrimeTrackingFaction();
            if (pFaction) {
                if (pFaction->GetPCAnEnemy() && DAT_145aa4388->GetCrimeGoldValue(pFaction) != 0) {
                    bResult = true;
                } else {
                    uint32_t uiViolentGold = DAT_145aa4388->GetViolentCrimeGold(pFaction);
                    uint32_t uiNonViolentGold = DAT_145aa4388->GetNonViolentCrimeGold(pFaction);
                    if (iArrestOnSightNonViolent.uValue.i > 0 &&
                        uiNonViolentGold > (uint32_t)iArrestOnSightNonViolent.uValue.i) {
                        bResult = true;
                    } else if (iArrestOnSightViolent.uValue.i > 0 &&
                               (uint32_t)iArrestOnSightViolent.uValue.i < uiViolentGold) {
                        bResult = true;
                    }
                }
            }
        }
    }

    return bResult;
}

}  // namespace
}   // namespace f4m_140e649b0

// @f4 0x140e64b40
namespace f4m_140e64b40 {
extern uint32_t DAT_1438cce04;
extern float DAT_14371b8b8;

uint32_t *FUN_140da2610(void *owner, uint32_t *outHandle);
bool FUN_140d72590(void *owner);
bool FUN_1403f3ae0(void *target);
float FUN_14040f6f0(void *target, void *owner, int unkArg3, int unkArg4, bool flag);
bool FUN_140d72c90(void *owner, int state);
uint32_t *FUN_140d89690(void *target, uint32_t *outHandle);
bool FUN_140e78dd0(void *map, uint32_t *handle);

// The owner of the lookup table this check runs against.
struct LookupOwner {
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    void *unk300;
};

// The object being checked.
struct LookupTarget {
    void **vtable;
};

typedef bool (__fastcall *TargetCheck)(LookupTarget *, unsigned char);

bool FUN_140e64b40(LookupOwner *owner, LookupTarget *target)
{
    bool result = false;
    uint32_t handle;

    if (*FUN_140da2610(owner, &handle) == DAT_1438cce04 &&
        !FUN_140d72590(owner) &&
        ((TargetCheck)target->vtable[0xc0])(target, 1) &&
        !FUN_1403f3ae0(target))
    {
        float limit = DAT_14371b8b8;
        float distance = FUN_14040f6f0(target, owner, 0, 0, true);
        if (!(distance > limit * limit) && !FUN_140d72c90(owner, 3)) {
            void *map = owner->unk300;
            uint32_t *found = FUN_140d89690(target, &handle);
            if (!FUN_140e78dd0(map, found))
                result = true;
        }
    }

    return result;
}
}   // namespace f4m_140e64b40

// @f4 0x140e64c50
namespace f4m_140e64c50 {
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
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void vf250();
    virtual void vf251();
    virtual void vf252();
    virtual void vf253();
    virtual unsigned char vf254();
    uint8_t pad8[0xb0]; // +0x8
    Object3* mb8; // +0xb8
    uint8_t padc0[0x240]; // +0xc0
    Object2* m300; // +0x300
};

struct Object2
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
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(int);
    uint8_t pad8[0x128]; // +0x8
    uint32_t m130; // +0x130
    uint8_t pad134[0x19c]; // +0x134
    uint32_t m2d0; // +0x2d0
};

struct Object3
{
    uint8_t pad0[0x40]; // +0x0
    volatile uint8_t m40; // +0x40
};

extern "C" void* FUN_140e72bb0(void*);
extern "C" unsigned char FUN_1403b38d0(Object3*, Object*);
extern "C" unsigned char FUN_140d89d90(Object2*);
extern "C" unsigned char FUN_1403af7b0(Object3*, Object2*);
extern "C" bool FUN_140d906e0(Object*, Object2*, unsigned char);

bool FUN_140e64c50(Object* apOwner, Object2* apTarget)
{
    bool result = false;
    void* cellOwner = apOwner->m300;
    Object3* cell = cellOwner != 0 ? (Object3*)FUN_140e72bb0(cellOwner) : 0;
    if (apOwner->vf254() == 0 && cell == 0)
    {
        cell = apOwner->mb8;
        unsigned char af1 = (cell != 0) ? (unsigned char)(((uint8_t)cell->m40) & 1) : 0;
        if ((af1) != 0) {
                uint16_t flags16 = *(uint16_t*)&cell->m40;
                if (((uint8_t)(flags16 >> 9) & 1) != 0)
                {
                    if (FUN_1403b38d0(cell, apOwner) != 0)
                    {
                        if (apTarget->vf192(0) == 0)
                        {
                            uint32_t state = apTarget->m130;
                            state = state & 0x1e0000;
                            if (state != 0x20000)
                            {
                                if (FUN_140d89d90(apTarget) == 0)
                                {
                                    uint32_t state2 = apTarget->m2d0;
                                    state2 = state2 >> 31;
                                    if (((uint8_t)state2 & 1) == 0)
                                    {
                                        uint32_t state3 = apTarget->m130;
                                        state3 = state3 & 0x1e0000;
                                        if (state3 != 0x60000)
                                        {
                                            if (FUN_1403af7b0(cell, apTarget) == 0)
                                            {
                                                result = FUN_140d906e0(apOwner, apTarget, 1);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
    }
    return result;
}
}   // namespace f4m_140e64c50

// @f4 0x140e64d70
namespace f4m_140e64d70 {
struct Actor;

bool FUN_140e64600(Actor* apOwner, Actor* apTarget);
bool FUN_140e64810(Actor* apOwner, Actor* apTarget);
bool FUN_140e64360(Actor* apOwner, Actor* apTarget);
bool FUN_140e64460(Actor* apOwner, Actor* apTarget);
bool FUN_140e646c0(Actor* apOwner, Actor* apTarget);
bool FUN_140e64c50(Actor* apOwner, Actor* apTarget);
bool FUN_140e64940(Actor* apOwner, Actor* apTarget);
bool FUN_140e649b0(Actor* apOwner, Actor* apTarget);
bool FUN_140e64b40(Actor* apOwner, Actor* apTarget);

// src: PC_PDB_2019 0x140e64d70
bool CheckShouldListen(Actor* apOwner, Actor* apTarget)
{
    bool result = false;
    if (FUN_140e64600(apOwner, apTarget))
        result = true;
    else if (FUN_140e64810(apOwner, apTarget))
        result = true;
    else if (FUN_140e64360(apOwner, apTarget))
        result = true;
    else if (FUN_140e64460(apOwner, apTarget))
        result = true;
    else if (FUN_140e646c0(apOwner, apTarget))
        result = true;
    else if (FUN_140e64c50(apOwner, apTarget))
        result = true;
    else if (FUN_140e64940(apOwner, apTarget))
        result = true;
    else if (FUN_140e649b0(apOwner, apTarget))
        result = true;
    else if (FUN_140e64b40(apOwner, apTarget))
        result = true;
    return result;
}
}   // namespace f4m_140e64d70
