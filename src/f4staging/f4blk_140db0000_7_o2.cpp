// src/f4staging/f4blk_140db0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140db71e0
namespace f4m_140db71e0 {
// src: PC_PDB_2019 0x140db71e0
// Actor::GetAimVector: the direction the actor aims in, from the player's look angles, the animation graph's aim
// angles (turned into world space by the actor's orientation), or the actor's own pitch and heading.

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x, y, z;
};

class NiMatrix3
{
public:
    float entry[3][4];
};

// Row vector times matrix.
inline NiPoint3 operator*(const NiPoint3& pt, const NiMatrix3& mat)
{
    NiPoint3 result;
    result.x = pt.x * mat.entry[0][0] + pt.y * mat.entry[1][0] + pt.z * mat.entry[2][0];
    result.y = pt.x * mat.entry[0][1] + pt.y * mat.entry[1][1] + pt.z * mat.entry[2][1];
    result.z = pt.x * mat.entry[0][2] + pt.y * mat.entry[1][2] + pt.z * mat.entry[2][2];
    return result;
}

class CombatUtilities
{
public:
    static NiPoint3& CalculateHeadingVector(float afPitch, float afHeading, NiPoint3& arVector);
};

class IAnimationGraphManagerHolder
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual bool GetGraphVariableImplFloat(unsigned int auiVariable, float& arValue) const;
};

enum
{
    AnimationGraphVariable_AimPitch = 0x16,
    AnimationGraphVariable_AimHeading = 0x17
};

class TESObjectREFR
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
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
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual void Slot192();
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual float GetAimPitch() const;

    NiMatrix3& GetOrientation(NiMatrix3& arOrientation) const;

    void* formFields[8];                                  // +0x08
    IAnimationGraphManagerHolder animationGraphHolder;    // +0x48
};

class Actor : public TESObjectREFR
{
public:
    float GetLooking() const;
    void GetAimVector(NiPoint3& arAimVector) const;
};

class PlayerControls
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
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
    virtual bool IsFreeLooking();
};

// The player character, and the object that knows whether the player's view is detached from the aim.
extern Actor* DAT_1459d6fd0;
extern PlayerControls* DAT_145aa4388;

void Actor::GetAimVector(NiPoint3& arAimVector) const
{
    float faimLooking = 0.0f;
    float faimHeading = 0.0f;
    if (this == DAT_1459d6fd0 && !DAT_145aa4388->IsFreeLooking())
    {
        faimLooking = 0.0f;
        faimHeading = GetLooking();
    }
    else if (animationGraphHolder.GetGraphVariableImplFloat(AnimationGraphVariable_AimPitch, faimLooking) &&
             animationGraphHolder.GetGraphVariableImplFloat(AnimationGraphVariable_AimHeading, faimHeading))
    {
        faimLooking = -faimLooking;
        faimHeading = -faimHeading;
    }
    else
    {
        CombatUtilities::CalculateHeadingVector(GetAimPitch(), GetLooking(), arAimVector);
        return;
    }

    CombatUtilities::CalculateHeadingVector(faimLooking, faimHeading, arAimVector);
    NiMatrix3 actorOrientation;
    arAimVector = arAimVector * GetOrientation(actorOrientation);
}
}   // namespace f4m_140db71e0

// @f4 0x140db7530
namespace f4m_140db7530 {
struct SubObject_140db7530;

struct ResultObject_140db7530
{
    uint8_t unk00[0x70];                
    uint8_t unk70[8];                   
};

struct Object_140db7530
{
    virtual void unk000(); virtual void unk008(); virtual void unk010(); virtual void unk018();
    virtual void unk020(); virtual void unk028(); virtual void unk030(); virtual void unk038();
    virtual void unk040(); virtual void unk048(); virtual void unk050(); virtual void unk058();
    virtual void unk060(); virtual void unk068(); virtual void unk070(); virtual void unk078();
    virtual void unk080(); virtual void unk088(); virtual void unk090(); virtual void unk098();
    virtual void unk0a0(); virtual void unk0a8(); virtual void unk0b0(); virtual void unk0b8();
    virtual void unk0c0(); virtual void unk0c8(); virtual void unk0d0(); virtual void unk0d8();
    virtual void unk0e0(); virtual void unk0e8(); virtual void unk0f0(); virtual void unk0f8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158();
    virtual void unk160(); virtual void unk168(); virtual void unk170(); virtual void unk178();
    virtual void unk180(); virtual void unk188(); virtual void unk190(); virtual void unk198();
    virtual void unk1a0(); virtual void unk1a8(); virtual void unk1b0(); virtual void unk1b8();
    virtual void unk1c0(); virtual void unk1c8(); virtual void unk1d0(); virtual void unk1d8();
    virtual void unk1e0(); virtual void unk1e8(); virtual void unk1f0(); virtual void unk1f8();
    virtual void unk200(); virtual void unk208(); virtual void unk210(); virtual void unk218();
    virtual void unk220(); virtual void unk228(); virtual void unk230(); virtual void unk238();
    virtual void unk240(); virtual void unk248(); virtual void unk250(); virtual void unk258();
    virtual void unk260(); virtual void unk268(); virtual void unk270(); virtual void unk278();
    virtual void unk280(); virtual void unk288(); virtual void unk290(); virtual void unk298();
    virtual void unk2a0(); virtual void unk2a8(); virtual void unk2b0(); virtual void unk2b8();
    virtual void unk2c0(); virtual void unk2c8(); virtual void unk2d0(); virtual void unk2d8();
    virtual void unk2e0(); virtual void unk2e8(); virtual void unk2f0(); virtual void unk2f8();
    virtual void unk300(); virtual void unk308(); virtual void unk310(); virtual void unk318();
    virtual void unk320(); virtual void unk328(); virtual void unk330(); virtual void unk338();
    virtual void unk340(); virtual void unk348(); virtual void unk350(); virtual void unk358();
    virtual void unk360(); virtual void unk368(); virtual void unk370(); virtual void unk378();
    virtual void unk380(); virtual void unk388(); virtual void unk390(); virtual void unk398();
    virtual void unk3a0(); virtual void unk3a8(); virtual void unk3b0(); virtual void unk3b8();
    virtual void unk3c0(); virtual void unk3c8(); virtual void unk3d0(); virtual void unk3d8();
    virtual void unk3e0(); virtual void unk3e8(); virtual void unk3f0(); virtual void unk3f8();
    virtual void unk400(); virtual void unk408(); virtual void unk410(); virtual void unk418();
    virtual void unk420(); virtual void unk428(); virtual void unk430(); virtual void unk438();
    virtual void unk440(); virtual void unk448(); virtual void unk450(); virtual void unk458();
    virtual void unk460(); virtual void unk468(); virtual void unk470(); virtual void unk478();
    virtual void unk480(); virtual void unk488(); virtual void unk490(); virtual void unk498();
    virtual void unk4a0(); virtual void unk4a8(); virtual void unk4b0(); virtual void unk4b8();
    virtual void unk4c0(); virtual void unk4c8(); virtual void unk4d0(); virtual void unk4d8();
    virtual void unk4e0(); virtual void unk4e8(); virtual void unk4f0(); virtual void unk4f8();
    virtual void unk500(); virtual void unk508();
    virtual void* unk510();

    uint8_t unk08[0x2f8];               
    SubObject_140db7530* subObject;     
};

void FUN_140dfff60(Object_140db7530* object, uint32_t* index);
ResultObject_140db7530* FUN_140e70ef0(SubObject_140db7530* sub, Object_140db7530* object, void* context, uint32_t index);
void FUN_141b926f0(void* target, float* out, float* inOutA, float* inOutB);
float FUN_140db6ec0(Object_140db7530* object);

float FUN_140db7530(Object_140db7530* object)
{
    float out48 = 0.0f;
    float out40 = 0.0f;
    uint32_t index;

    FUN_140dfff60(object, &index);
    if (index == UINT32_MAX)
        goto fail;

    SubObject_140db7530* sub = object->subObject;
    void* context = object->unk510();
    ResultObject_140db7530* result = FUN_140e70ef0(sub, object, context, index);
    if (!result)
        goto fail;

    FUN_141b926f0(&result->unk70, &out48, &out40, &out40);
    return out48;

fail:
    return FUN_140db6ec0(object);
}
}   // namespace f4m_140db7530

// @f4 0x140db75d0
namespace f4m_140db75d0 {
// src: PDB 1.10.155
class BipedAnim;
struct BSTSmartPointerIntrusiveRefCount {};
class Actor;
struct AIProcess;
class BGSEquipIndex;
class NiNode;

template <class T, class U>
class BSTSmartPointer
{
};

class NiMatrix3
{
public:
    bool ToEulerAnglesZXY(float&, float&, float&) const;
};

class NiNode
{
public:
    char pad[0x70];
    NiMatrix3 rotation;
};

class BGSEquipIndex
{
public:
    int m_index;
    BGSEquipIndex() : m_index(0) {}
};

class Actor
{
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
    virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
    virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
    virtual void v160(); virtual void v161();
    virtual BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>* GetBiped() const;

    char pad[0x300 - 8];
    AIProcess* m_aiProcess;

    BGSEquipIndex GetRangedWeaponEquipIndex() const;
    float GetAimLooking() const;
    float GetActualAimLooking() const;
};

struct AIProcess
{
public:
    NiNode* GetWeaponBone(const Actor&, const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>&, BGSEquipIndex);
};

float Actor::GetActualAimLooking() const
{
    float angle1 = 0.0f;
    float angle0 = 0.0f;
    BGSEquipIndex equipIndex = GetRangedWeaponEquipIndex();
    if (equipIndex.m_index != -1)
    {
        AIProcess* aiProcess = m_aiProcess;
        BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>* biped = GetBiped();
        NiNode* bone = aiProcess->GetWeaponBone(*this, *biped, equipIndex);
        if (bone)
        {
            bone->rotation.ToEulerAnglesZXY(angle0, angle1, angle0);
            return angle1;
        }
    }
    return GetAimLooking();
}
}   // namespace f4m_140db75d0

// @f4 0x140db7670
namespace f4m_140db7670 {
struct Object;

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x48];
	Member48_Object k48;
};

extern char DAT_1458d5270[];
extern char DAT_1458d5278[];
void FUN_14081d410(void*, void*, float);

void FUN_140db7670(Object* apThis, float afArg1, float afArg2)
{
	FUN_14081d410(&apThis->k48, DAT_1458d5270, afArg1);
	FUN_14081d410(&apThis->k48, DAT_1458d5278, afArg2);
}
}   // namespace f4m_140db7670

// @f4 0x140db76c0
namespace f4m_140db76c0 {
// Degrees to radians.
extern const float DAT_1437925d8;

// Graph variable indices the head tracking code reads.
enum
{
	GRAPH_VAR_HEADING_MAX_LEFT = 0x1D,
	GRAPH_VAR_HEADING_MAX_RIGHT = 0x1E,
	GRAPH_VAR_IS_WANTING_LEFT = 0x1F,
	GRAPH_VAR_IS_WANTING_RIGHT = 0x20
};

// The animation graph holder an object reference embeds: only the graph
// variable accessors this function can reach are declared, in the order the
// interface declares them.
class IAnimationGraphManagerHolder
{
public:
	virtual ~IAnimationGraphManagerHolder();
	virtual bool NotifyAnimationGraphImpl(const void* apEventName);
	virtual void EventSuccessfullyProcessed();
	virtual void ModifyInitialAnimationStateImpl(const bool abState);
	virtual bool GetAnimationGraphManagerImpl(void* apAnimGraphManager) const;
	virtual bool SetAnimationGraphManagerImpl(const void* apAnimGraphManager);
	virtual bool PopulateGraphNodesToTarget(void* apNodesToAnimate) const;
	virtual bool ConstructAnimationGraph(void* apAnimGraph);
	virtual bool InitializeAnimationGraphVariables(const void* apAnimGraph) const;
	virtual bool SetupAnimEventSinks(const void* apAnimGraph);
	virtual void DoFailedToLoadGraph() const;
	virtual bool CreateAnimationChannels(void* apChannels);
	virtual void PostCreateAnimationGraphManager(void* apAnimGraphManager);
	virtual void PostChangeAnimationManager(const void* apNewAnimGraphManager, const void* apOldAnimGraphManager);
	virtual bool ShouldUpdateAnimation();
	virtual unsigned int GetGraphVariableCacheSize() const;
	virtual bool GetGraphVariableImpl(unsigned int auiGraphVariableID, int& aiValue) const;
	virtual bool GetGraphVariableImpl(unsigned int auiGraphVariableID, bool& abValue) const;
	virtual bool GetGraphVariableImpl(unsigned int auiGraphVariableID, float& arfValue) const;
};

class TESObjectREFR
{
private:
	char m_pad008[0x48 - 0x08];

public:
	virtual ~TESObjectREFR();

	IAnimationGraphManagerHolder unk048;
};

class Actor : public TESObjectREFR
{
public:
	// Reads the largest left and right aim heading angles the animation graph
	// allows, converted from degrees to radians.
	// src: PC_PDB_2019 0x140db76c0
	bool GetMaximumAimHeadingAngles(float& arfHeadingMaxLeft, float& arfHeadingMaxRight) const;
};

bool Actor::GetMaximumAimHeadingAngles(float& arfHeadingMaxLeft, float& arfHeadingMaxRight) const
{
	bool bWantsLeft = false;
	bool bWantsRight = true;

	unk048.GetGraphVariableImpl(GRAPH_VAR_IS_WANTING_LEFT, bWantsLeft);
	unk048.GetGraphVariableImpl(GRAPH_VAR_IS_WANTING_RIGHT, bWantsRight);

	bool bResult = false;
	if (bWantsLeft && bWantsRight
		&& unk048.GetGraphVariableImpl(GRAPH_VAR_HEADING_MAX_LEFT, arfHeadingMaxLeft)
		&& unk048.GetGraphVariableImpl(GRAPH_VAR_HEADING_MAX_RIGHT, arfHeadingMaxRight))
	{
		const float fDegreesToRadians = DAT_1437925d8;
		arfHeadingMaxLeft *= fDegreesToRadians;
		arfHeadingMaxRight *= fDegreesToRadians;
		bResult = true;
	}
	else
	{
		arfHeadingMaxRight = 0.0f;
		arfHeadingMaxLeft = 0.0f;
	}

	return bResult;
}
}   // namespace f4m_140db76c0

// @f4 0x140db77a0
namespace f4m_140db77a0 {
// src: PC_PDB_2019 0x140db77a0 (Game/AI/Actor.cpp)
// Actor::GetMaximumAimLookingAngles: when the animation graph allows aim looking, reads the maximum down/up looking
// angles (degrees) from the graph and converts them to radians; otherwise zeroes both and returns false.

extern const float DAT_145ac66e0;          // DEG_1 (one degree in radians)
extern BSFixedString DAT_1458d5288;        // graph variable: maximum looking angle down
extern BSFixedString DAT_1458d5280;        // graph variable: maximum looking angle up

// src: PC_PDB_2019 (BSHandleRefObject: NiRefObject with the handle count in the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    volatile long m_uiRefCount;  // 08
};

// src: RTTI (BSTEventSink<Event>)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent;

// src: PC_PDB_2019 (IAnimationGraphManagerHolder; slots 17 and 19 read cached bool / named float graph variables)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual bool GetGraphVariableCacheBool(uint32_t auiIndex, bool& arbValue) const;          // 17
    virtual void Unk18();
    virtual bool GetGraphVariableFloat(const BSFixedString& arName, float& arfValue) const;   // 19
};

// src: PC_PDB_2019 (TESObjectREFR, the bases up to the animation graph holder at +0x48)
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent>,
                      public IAnimationGraphManagerHolder
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool GetMaximumAimLookingAngles(float& arfLookingMaxDown, float& arfLookingMaxUp) const;
};

// src: PC_PDB_2019 0x140db77a0
bool Actor::GetMaximumAimLookingAngles(float& arfLookingMaxDown, float& arfLookingMaxUp) const
{
    bool bAimLookingAllowed = false;
    bool bAimLookingActive = true;
    GetGraphVariableCacheBool(31, bAimLookingAllowed);
    GetGraphVariableCacheBool(32, bAimLookingActive);
    bool bResult = false;
    if (bAimLookingAllowed && bAimLookingActive
        && GetGraphVariableFloat(DAT_1458d5288, arfLookingMaxDown)
        && GetGraphVariableFloat(DAT_1458d5280, arfLookingMaxUp))
    {
        const float fDegToRad = DAT_145ac66e0;
        arfLookingMaxDown *= fDegToRad;
        arfLookingMaxUp *= fDegToRad;
        bResult = true;
    }
    else
    {
        arfLookingMaxDown = arfLookingMaxUp = 0.0f;
    }
    return bResult;
}
}   // namespace f4m_140db77a0

// @f4 0x140db7880
namespace f4m_140db7880 {
class BSFixedString;
extern const BSFixedString DAT_1458d5288;  // AimPitchMaxDown
extern const BSFixedString DAT_1458d5280;  // AimPitchMaxUp
extern const float DAT_1437925d8;  // Degrees to radians

class IAnimationGraphManagerHolder {
public:
    enum CachedVariable : unsigned {
        kAimYawMaxLeft = 0x1D,
        kAimYawMaxRight,
        kAimActive,
        kAimLimitsEnabled
    };

    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& event);
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual bool GetGraphVariable(CachedVariable variable, int& value) const;
    virtual bool GetGraphVariable(CachedVariable variable, bool& value) const;
    virtual bool GetGraphVariable(CachedVariable variable, float& value) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& variable, float& value) const;
};

class TESObjectREFRPrimaryBases {
protected:
    uint8_t layout[0x40];
public:
    virtual ~TESObjectREFRPrimaryBases();
};

class TESObjectREFR : public TESObjectREFRPrimaryBases, public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {
public:
    bool GetMaximumAimAngles(float& yawLeft, float& yawRight, float& pitchDown, float& pitchUp) const;
};

// src: PC_PDB_2019 0x140db7880
bool Actor::GetMaximumAimAngles(float& yawLeft, float& yawRight, float& pitchDown, float& pitchUp) const {
    bool aimActive = false;
    bool limitsEnabled = true;
    GetGraphVariable(kAimActive, aimActive);
    GetGraphVariable(kAimLimitsEnabled, limitsEnabled);
    bool valid = false;
    if (aimActive && limitsEnabled && GetGraphVariable(kAimYawMaxLeft, yawLeft) &&
        GetGraphVariable(kAimYawMaxRight, yawRight) && GetGraphVariableImpl(DAT_1458d5288, pitchDown) &&
        GetGraphVariableImpl(DAT_1458d5280, pitchUp)) {
        const float degreesToRadians = DAT_1437925d8;
        yawLeft = degreesToRadians * yawLeft;
        yawRight = degreesToRadians * yawRight;
        pitchDown = degreesToRadians * pitchDown;
        pitchUp = degreesToRadians * pitchUp;
        valid = true;
    } else {
        yawLeft = yawRight = pitchDown = pitchUp = 0.0f;
    }
    return valid;
}
}   // namespace f4m_140db7880

// @f4 0x140db79c0
namespace f4m_140db79c0 {
extern "C" {
    bool FUN_140e47ab0(void* param_rcx);
}

bool FUN_140db79c0(void* param_rcx)
{
    
    void* ptr = *(void**)((uint8_t*)param_rcx + 0x300);

    if (ptr != nullptr)
    {
        if (FUN_140e47ab0(ptr))
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140db79c0

// @f4 0x140db79f0
namespace f4m_140db79f0 {
struct Part;

// An object holding an optional part at +0x300.  src: reasoned name
struct Owner {
    char unknown000[0x300];
    Part* part;
};

void FUN_140e47ad0(Part* part);

// Passes the part on when there is one.
void FUN_140db79f0(Owner* owner)
{
    if (owner->part)
        FUN_140e47ad0(owner->part);
}
}   // namespace f4m_140db79f0

// @f4 0x140db7a10
namespace f4m_140db7a10 {
extern "C" {
    bool FUN_140e47af0(void* param_rcx);
}

bool FUN_140db7a10(void* param_rcx)
{
    
    void* ptr = *(void**)((uint8_t*)param_rcx + 0x300);

    if (ptr != nullptr)
    {
        if (FUN_140e47af0(ptr))
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140db7a10

// @f4 0x140db7a60
namespace f4m_140db7a60 {
extern "C" void* DAT_146594698;

struct VTable_140db7a60 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern "C" void FUN_140db7a60(void* self)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x318);
    if (obj == nullptr) {
        return;
    }
    VTable_140db7a60* vt = *reinterpret_cast<VTable_140db7a60**>(obj);
    typedef void* (*GetFunc)(void*, void*);
    void* result = reinterpret_cast<GetFunc>(vt->unk18)(obj, &DAT_146594698);
    if (result == nullptr) {
        return;
    }
    VTable_140db7a60* rvt = *reinterpret_cast<VTable_140db7a60**>(result);
    reinterpret_cast<void (*)(void*)>(rvt->unk10)(result);
}
}   // namespace f4m_140db7a60

// @f4 0x140db7aa0
namespace f4m_140db7aa0 {
// src: PC_PDB_2019 0x140db7aa0

struct RefObj {
    virtual ~RefObj() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual void Release() {}
};

struct MovementControllerNPC {
    virtual ~MovementControllerNPC() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual RefObj* QueryTarget(const void* typeId);
    long refCount;
};

extern char DAT_146594698;

template <class T>
struct SmartPtr {
    T* ptr;
    SmartPtr(const SmartPtr& rhs) : ptr(rhs.ptr) {
        if (rhs.ptr) _InterlockedIncrement(&rhs.ptr->refCount);
    }
};

class Actor {
public:
    char pad_0000[0x318];
    SmartPtr<MovementControllerNPC> spMovementController;
    void InitTweeningCorrection();
};

void Actor::InitTweeningCorrection() {
    SmartPtr<MovementControllerNPC> controller(spMovementController);
    if (controller.ptr) {
        RefObj* r = controller.ptr->QueryTarget(&DAT_146594698);
        if (r) r->Release();
        if (_InterlockedDecrement(&controller.ptr->refCount) == 0) delete controller.ptr;
    }
}
}   // namespace f4m_140db7aa0

// @f4 0x140db7b00
namespace f4m_140db7b00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x318];
    Object2* m318;
};

struct Object2
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object3* vf3(void*);
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual uint8_t vf5();
};

extern unsigned char DAT_146594740[];

uint8_t FUN_140db7b00(Object* apArg1)
{
    uint8_t value8 = 0;
    if (apArg1->m318 != 0)
    {
        Object2* value = apArg1->m318;
        _InterlockedIncrement((long*)&value->m8);
        if (value != 0)
        {
            Object3* result = value->vf3(DAT_146594740);
            if (result != 0)
            {
                value8 = result->vf5();
            }
            if (_InterlockedDecrement((long*)&value->m8) == 0)
            {
                value->vf0(1);
            }
        }
    }
    return value8;
}
}   // namespace f4m_140db7b00

// @f4 0x140db7b70
namespace f4m_140db7b70 {
struct Object2;
struct Object3;

struct Actor
{
    uint8_t pad318[0x318];
    Object2* spMovementController; // +0x318
};

struct Object2
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual Object3* vf3(void*);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual float vf6();
};

extern unsigned char DAT_146594740[];

float FUN_140db7b70(Actor* apActor)
{
    float result = 0.0f;
    if (apActor->spMovementController != 0)
    {
        Object2* value = apActor->spMovementController;
        _InterlockedIncrement((long*)&value->m8);
        if (value != 0)
        {
            Object3* obj3 = value->vf3(DAT_146594740);
            if (obj3 != 0)
            {
                result = obj3->vf6();
            }
            if (_InterlockedDecrement((long*)&value->m8) == 0)
            {
                value->vf0(1);
            }
        }
    }
    return result;
}
}   // namespace f4m_140db7b70

// @f4 0x140db7be0
namespace f4m_140db7be0 {
class TESObjectREFR;

class NiPoint3 {
public:
  float x, y, z;
  bool CloseEnoughXY(const NiPoint3 &aptOther, float afDelta) const throw();
};

class BSPathingLocation {
public:
  NiPoint3 pt;
  char data[0x30 - 0xc];
  BSPathingLocation() throw();
  ~BSPathingLocation() throw();
};

extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

class BSPathingSolution {
public:
  volatile long refCount;
  ~BSPathingSolution() throw();
  void operator delete(void *apMem) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(apMem, false);
  }
  bool FindClosestPointOnVirtualPath(BSPathingLocation &arLocation, BSPathingLocation &arRetClosestPoint,
                                     float &arfRetParameter) throw();
};

template <class T> class BSTSmartPointer {
public:
  T *_ptr;
  BSTSmartPointer() throw() : _ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *p = _ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
  T *operator->() const throw() { return _ptr; }
  operator bool() const throw() { return _ptr != 0; }
};

class IMovementPathInterface {
public:
  virtual void v0();
  virtual void v1();
  virtual void GetPathSolution(BSTSmartPointer<BSPathingSolution> &arspSolution);
  void GetPathSolutionNoThrow(BSTSmartPointer<BSPathingSolution> &arspSolution) throw() {
    GetPathSolution(arspSolution);
  }
};
class MovementControllerNPC {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual IMovementPathInterface *QueryInterface(const void *apID);
  IMovementPathInterface *QueryInterfaceNoThrow(const void *apID) throw() { return QueryInterface(apID); }
};
extern char DAT_146594838[];

class Pathing {
public:
  BSPathingLocation MakePathingLocation(const class Actor *apActor) throw();
  BSPathingLocation MakePathingLocation(const TESObjectREFR *apRef) throw();
};
extern Pathing *DAT_1458cd038;

class Actor {
public:
  char pad0[0x318];
  MovementControllerNPC *spMovementController;
  bool IsEscortingPlayer() throw();
  bool ShouldEscortPlayerToRef(TESObjectREFR &arMarker);
};

// src: PC_PDB_2019 0x140db7be0
bool Actor::ShouldEscortPlayerToRef(TESObjectREFR &arMarker) {
  bool bresult = false;
  if (IsEscortingPlayer()) {
    IMovementPathInterface *pPath = spMovementController->QueryInterfaceNoThrow(DAT_146594838);
    if (pPath) {
      BSTSmartPointer<BSPathingSolution> sppath;
      pPath->GetPathSolutionNoThrow(sppath);
      if (sppath) {
        BSPathingLocation current = DAT_1458cd038->MakePathingLocation(this);
        BSPathingLocation marker = DAT_1458cd038->MakePathingLocation(&arMarker);
        BSPathingLocation currentOnPath;
        BSPathingLocation markerOnPath;
        float fparamCurrent;
        float fparamMarker;
        if (sppath->FindClosestPointOnVirtualPath(current, currentOnPath, fparamCurrent) &&
            sppath->FindClosestPointOnVirtualPath(marker, markerOnPath, fparamMarker))
          bresult = fparamMarker > fparamCurrent && markerOnPath.pt.CloseEnoughXY(marker.pt, 5000.0f);
      }
    }
  }
  return bresult;
}
}   // namespace f4m_140db7be0

// @f4 0x140db7d90
namespace f4m_140db7d90 {
extern "C" void FUN_140e74920(void* object, uint32_t mode);

// The settings object hung off +0x300.
// src: reasoned name
struct DoorSettings {
    char pad0[0xdf];
    uint8_t level;  // +0xdf
};

// The owner of the settings object.
// src: reasoned name
struct DoorOwner {
    char pad0[0x300];
    DoorSettings* settings;  // +0x300
};

// Chooses the door mode when the settings allow it.
// src: reasoned name
void SetDoorMode(DoorOwner* self, bool open)
{
    DoorSettings* settings = self->settings;
    if (settings != NULL && settings->level <= 1) {
        uint32_t mode = open ? 0x241 : 0x41;
        FUN_140e74920(settings, mode);
    }
}
}   // namespace f4m_140db7d90

// @f4 0x140db7fa0
namespace f4m_140db7fa0 {
char* FUN_140db7eb0();
uint8_t FUN_1406029d0(char*, char*, char*);
void FUN_140dc3cd0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140db7fa0(char* arg0, char* arg1)
{
    char* result1 = FUN_140db7eb0();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x418));
        if (value2 != 0) {
            uint8_t result3 = FUN_1406029d0(value2, result1, arg1);
            if (result3 != 0) {
                FUN_140dc3cd0(arg0, arg1);
                return true;
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_140db7fa0
