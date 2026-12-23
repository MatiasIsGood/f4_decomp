// src/f4staging/f4blk_141010000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1410110b0
namespace f4m_1410110b0 {
extern const float DAT_142c4b1a0;

struct RangeSource {
    float FUN_140d86590();
    float FUN_140d86660();
    float FUN_1410110b0();
};

// The larger of the base value and the scaled secondary value.
float RangeSource::FUN_1410110b0() {
    float base = FUN_140d86660();
    float scaled = FUN_140d86590() * DAT_142c4b1a0;
    return scaled > base ? scaled : base;
}
}   // namespace f4m_1410110b0

// @f4 0x1410110f0
namespace f4m_1410110f0 {
struct Object;
struct Type1_328;

struct Object
{
	char pad00[0x328];
	Type1_328* p328;
};

struct Type1_328
{
	char pad00[0x58];
	unsigned __int64 u58;
};

extern char DAT_145ad7480[];
unsigned char FUN_141016390(unsigned __int64, void*);

unsigned char FUN_1410110f0(Object* apThis)
{
	Type1_328* v0 = apThis->p328;
	if (v0)
	{
	unsigned char r0 = FUN_141016390(v0->u58, DAT_145ad7480);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1410110f0

// @f4 0x141011130
namespace f4m_141011130 {
void* FUN_141011160(void);
void FUN_141020780(void*);

void FUN_141011130(void)
{
    void* result = FUN_141011160();
    if (result != 0)
    {
        FUN_141020780(result);
    }
}
}   // namespace f4m_141011130

// @f4 0x1410114e0
namespace f4m_1410114e0 {
enum ACTOR_STANCE : int {};
enum COVER_TYPE : int {};

class ActorStance {
public:
    ActorStance(unsigned char aucStance, unsigned char aucStanceModifier, bool abMirrored)
        : ucStance(aucStance), ucStanceModifier(aucStanceModifier), bMirrored(abMirrored) {}

    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

class Actor {
public:
    ActorStance GetFullStance() const;
    bool CanSneak() const;
    float GetSneakHeight(bool abIgnoreSneakState) const;
    float GetHeight() const;
};

template <class T>
class CombatFlagsT {
public:
    bool IsFlagSet(unsigned int auiBit) const { return ((static_cast<unsigned int>(Flags) >> auiBit) & 1) != 0; }

    T Flags;
};

class CombatCoverData {
public:
    COVER_TYPE eCoverType;
    unsigned char ucMinCoverHeight;
    unsigned char ucMaxCoverHeight;
    CombatFlagsT<short> Flags;
};

class CombatCoverEdgeSegment : public CombatCoverData {
public:
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

class CombatCoverEdge {
public:
    void* hEdge[3];
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

class CombatObject {
public:
    virtual ~CombatObject();
    unsigned int uiRefCount;
};

class CombatCoverLocation : public CombatObject {
public:
    CombatCoverEdge CoverEdge;
    CombatCoverEdgeSegment CoverEdgeSegment;
    NiPoint3 CoverLocation;
    NiPoint3 AttackLocation;
    NiPoint3 ThreatLocation;
    unsigned int hActor;
    ACTOR_STANCE eActorStance;
    CombatFlagsT<int> Flags;
    float fCoverOffset;
    float fAttackOffset;
    unsigned char ucMinHeight;
    unsigned char ucMaxHeight;

    const NiPoint3& QStanceLocation() const
    {
        switch (eActorStance) {
        case 2:
        case 3:
        case 4:
        case 5:
            return AttackLocation;
        default:
            return CoverLocation;
        }
    }
};

class CombatCoverUtilities {
public:
    static bool CheckCover(const CombatCoverEdge& arEdge, const CombatCoverEdgeSegment& arSegment, const NiPoint3& arLocation,
        unsigned int auiSide, const NiPoint3& arThreatLocation);
    static bool CheckCoverAngle(const CombatCoverEdge& arEdge, const NiPoint3& arLocation, const NiPoint3& arThreatLocation,
        bool abStanding, unsigned int auiSide, float afAngle);
    static bool CheckLedgeCover(const CombatCoverEdge& arEdge, const NiPoint3& arLocation, const NiPoint3& arThreatLocation,
        float afHeight);
};

extern const float DAT_145ad7400;  // DEG_1
extern const float DAT_1437202d0;
extern const float DAT_1437202b8;
extern const float DAT_143720228;
extern const float DAT_142c48d60;

namespace CombatCoverActorUtilities {

bool CheckCoverSafe(const Actor* apActor, const CombatCoverLocation* apCoverLocation, const NiPoint3& arThreatLocation);

// src: PC_PDB_2019 0x1410114e0
bool CheckCoverSafe(const Actor* apActor, const CombatCoverLocation* apCoverLocation, const NiPoint3& arThreatLocation)
{
    bool bSafe = true;
    ActorStance coverStance = apCoverLocation->Flags.IsFlagSet(13)
        ? apActor->GetFullStance()
        : ActorStance((unsigned char)apCoverLocation->eActorStance, 1, apCoverLocation->Flags.IsFlagSet(3));

    if ((!apCoverLocation->Flags.IsFlagSet(10) || !apCoverLocation->CoverEdgeSegment.Flags.IsFlagSet(2))
        && !CombatCoverUtilities::CheckCover(apCoverLocation->CoverEdge, apCoverLocation->CoverEdgeSegment,
               apCoverLocation->QStanceLocation(), !coverStance.bMirrored, arThreatLocation)) {
        bSafe = false;
    } else if (apCoverLocation->CoverEdgeSegment.Flags.IsFlagSet(2)
        && !CombatCoverUtilities::CheckCoverAngle(apCoverLocation->CoverEdge, apCoverLocation->AttackLocation,
               arThreatLocation, coverStance.ucStance >= 4, !coverStance.bMirrored,
               (apCoverLocation->Flags.IsFlagSet(10) ? DAT_1437202d0 : DAT_1437202b8) * DAT_145ad7400)) {
        bSafe = false;
    } else if (apCoverLocation->Flags.IsFlagSet(1)) {
        const float height = apActor->CanSneak() ? apActor->GetSneakHeight(false) : apActor->GetHeight();
        const unsigned int uiFlags = apCoverLocation->Flags.Flags;
        const float ledgeHeight = (((uiFlags >> 10) & 1) ? DAT_143720228 : DAT_142c48d60) * height;
        if (!CombatCoverUtilities::CheckLedgeCover(apCoverLocation->CoverEdge, apCoverLocation->QStanceLocation(),
                arThreatLocation, ledgeHeight) != ((unsigned char)(uiFlags >> 10) & 1))
            bSafe = false;
    }
    return bSafe;
}

}
}   // namespace f4m_1410114e0

// @f4 0x141011920
namespace f4m_141011920 {
struct Object {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    uint32_t unk130;
    uint32_t flags134;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3a0;
    void* unk3a8;
    void* unk3b0;
    void* unk3b8;
    void* unk3c0;
    void* unk3c8;
    void* unk3d0;
    void* unk3d8;
    void* unk3e0;
    void* unk3e8;
    void* unk3f0;
    void* unk3f8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    uint32_t unk438;
    uint32_t flags43c;
};

bool FUN_140ffa0d0(Object* self, uint32_t id, uint32_t value) throw();

bool FUN_141011920(Object* self)
{
    uint32_t flags = self->flags134;
    if (((flags >> 11) & 7) - 2 <= 3) {
        if ((((flags >> 14) & 0xf) - 6 & 0xfffffffd) != 0) {
            float zero = 0.0f;
            if (!FUN_140ffa0d0(self, 0x15, *(uint32_t*)&zero))
                return false;
        }
        self->flags43c &= 0xffefffff;
    }
    return true;
}
}   // namespace f4m_141011920

// @f4 0x141011990
namespace f4m_141011990 {
extern uint32_t DAT_1436e000c;

struct Actor_141011990
{
    char pad000[0x134];
    volatile uint32_t flags134;
    char pad138[0x43c - 0x138];
    volatile uint32_t flags43c;
};

void FUN_140e01170(Actor_141011990* self, uint32_t v) throw();
void FUN_140ffa0d0(Actor_141011990* self, uint32_t id, uint32_t v) throw();

void FUN_141011990(Actor_141011990* self)
{
    if (((self->flags134 >> 11) & 7) - 2 <= 3)
    {
        self->flags43c |= 0x100000;
        if ((((self->flags134 >> 14) & 0xf) - 6 & 0xfffffffd) == 0)
        {
            FUN_140e01170(self, DAT_1436e000c);
            union { float f; uint32_t u; } zero;
            zero.f = 0.0f;
            FUN_140ffa0d0(self, 0x16, zero.u);
        }
    }
}
}   // namespace f4m_141011990

// @f4 0x141011a10
namespace f4m_141011a10 {
extern uint32_t DAT_1436e000c;

// A float passed in an integer register (a one-member struct).
struct FUN_141011a10_Value
{
    float value;
};

// A flag word set through its own member.
struct FUN_141011a10_Flags
{
    uint32_t bits;
    void Set(uint32_t flag) { bits |= flag; }
};

// Reasoned: an actor whose state bits at 0x134 gate the update.
struct FUN_141011a10_Actor
{
    void FUN_140e01170(uint32_t value);
    bool FUN_140ffa0d0(int32_t id, FUN_141011a10_Value value);
    bool FUN_141011a10();

    uint8_t  unk000[0x134];
    uint32_t unk134Low : 11;  // 0x134
    uint32_t state     : 3;   // bits 11-13
    uint32_t mode      : 4;   // bits 14-17
    uint32_t unk134High : 14;
    uint8_t  unk138[0x304];
    FUN_141011a10_Flags flags43C; // 0x43c
};

bool FUN_141011a10_Actor::FUN_141011a10()
{
    if (state - 2u <= 3)
    {
        flags43C.Set(0x100000);
        if (mode == 6 || mode == 8)
        {
            FUN_140e01170(DAT_1436e000c);
            FUN_141011a10_Value zero = { 0.0f };
            return FUN_140ffa0d0(0x1f, zero);
        }
    }
    return false;
}
}   // namespace f4m_141011a10

// @f4 0x141011a90
namespace f4m_141011a90 {
// What the animation graph currently reports for the actor's aim (returned by value).
struct AimGraphState {
    uint8_t mode;
    bool unk01;
    bool flipped;
};

// A handle returned by value from the actor's process.
struct ObjectHandle {
    ObjectHandle();

    uint32_t value;
};

// The offsets the aim update reads.
struct AimData {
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
    uint32_t unk68;
    uint16_t unk6c;
    int16_t aimFlags;
    uint64_t unk70;
    float offsets[2];
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    float baseOffset;
    float centre;

    bool UsesOffsets() const { return (static_cast<uint32_t>(aimFlags) >> 2) & 1; }
};

struct Actor {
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint32_t unk130;
    uint32_t unk134Low : 11;
    uint32_t aimMode : 3;
    uint32_t unk134High : 18;

    AimGraphState FUN_140db8e40();
    ObjectHandle FUN_140dfff60();
    void FUN_141011a90(AimData* data);
};

float FUN_140d864d0(Actor* actor);
float FUN_140e04a80(Actor* actor, ObjectHandle handle, const AimGraphState* state);
float FUN_14123bad0(float value, float inMin, float inMid, float inMax, float outMin, float outMid, float outMax);
void FUN_140db7670(Actor* actor, float first, float second);

// Pushes the actor's aim angles to its animation graph: fixed values in modes 2 and 3, and in modes 4 and 5 the
// aim offset remapped into the graph's range (the two angles swap places when the graph reports the aim flipped).
void Actor::FUN_141011a90(AimData* data)
{
    uint32_t mode = aimMode;
    if (mode < 2 || mode > 5) {
        return;
    }
    if (mode >= 4) {
        AimGraphState state = FUN_140db8e40();
        float limit = FUN_140d864d0(this);
        float offset;
        if (data->UsesOffsets()) {
            offset = data->offsets[state.flipped ? 0 : 1];
            offset -= FUN_140e04a80(this, FUN_140dfff60(), &state);
        } else {
            offset = data->baseOffset;
        }
        float delta;
        if (state.flipped) {
            delta = offset - data->centre;
        } else {
            delta = data->centre - offset;
        }
        float angle = FUN_14123bad0(delta, -limit, 0.0f, limit, -30.0f, 10.0f, 30.0f);
        FUN_140db7670(this, state.flipped ? 60.0f : angle, state.flipped ? angle : 60.0f);
    } else {
        FUN_140db7670(this, 65.0f, 65.0f);
    }
}
}   // namespace f4m_141011a90

// @f4 0x141011ed0
namespace f4m_141011ed0 {
class Actor;
enum ACTOR_STANCE { kStance_Normal = 0 };

namespace ActionInput
{
	struct Data
	{
		Data() { bytes[0] = bytes[1] = bytes[2] = bytes[3] = 0; }
		uint8_t bytes[4];
	};
}

class CombatAnimation
{
public:
	enum ANIM { kMantle = 0x1C };
	static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data akData);
};

class CombatCoverLocation
{
public:
	float GetCoverWorldHeight() const;
};

class IAnimationGraphManagerHolder
{
public:
	bool SetGraphVariable(const BSFixedString& arName, float afValue);
};

class AIProcess
{
public:
	bool FUN_14089ed40(uint32_t auiFlag);
};

extern const BSFixedString DAT_1458d5488;  // mantle height graph variable
extern const BSFixedString DAT_1458d5490;  // second mantle graph variable

class Actor
{
public:
	void SetStance(ACTOR_STANCE aeStance);

	uint8_t unk000[0x48];
	IAnimationGraphManagerHolder animGraphHolder;  // 48
	uint8_t unk49[0x8F];
	float fLocationZ;                              // D8
	uint8_t unkDC[0x24C];
	AIProcess* currentProcess;                     // 328
};

namespace CombatCoverActorUtilities
{
	bool StartMantleAnimation(Actor& arActor, const CombatCoverLocation* apCoverLocation);

	// src: PC_PDB_2019 0x141011ed0
	bool StartMantleAnimation(Actor& arActor, const CombatCoverLocation* apCoverLocation)
	{
		if (!arActor.currentProcess)
			return false;
		ActionInput::Data kData;
		if (CombatAnimation::Execute(&arActor, CombatAnimation::kMantle, kData)) {
			const float fHeight = apCoverLocation ? apCoverLocation->GetCoverWorldHeight() - arActor.fLocationZ : 0.0f;
			arActor.animGraphHolder.SetGraphVariable(DAT_1458d5488, fHeight);
			arActor.animGraphHolder.SetGraphVariable(DAT_1458d5490, 0.0f);
			if (arActor.currentProcess->FUN_14089ed40(1))
				arActor.SetStance(kStance_Normal);
			return true;
		}
		return false;
	}
}
}   // namespace f4m_141011ed0

// @f4 0x141011f90
namespace f4m_141011f90 {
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

extern char DAT_1458d5488[];
extern char DAT_1458d5490[];
void FUN_14081d410(void*, void*, float);

void FUN_141011f90(Object* apThis, float afArg1, float afArg2)
{
	FUN_14081d410(&apThis->k48, DAT_1458d5488, afArg1);
	FUN_14081d410(&apThis->k48, DAT_1458d5490, afArg2);
}
}   // namespace f4m_141011f90

// @f4 0x141011fe0
namespace f4m_141011fe0 {
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x, y, z;

    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
};

class BSNavmesh;
struct BSFastNavmeshTriangleHandle {
    BSNavmesh* navmesh;
    uint16_t triangleIndex;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriangleHandle {
public:
    enum TYPE : uint8_t { kTriangle, kCoverEdges, kCoverLocation };

    NiPoint3 position;
    unsigned char searchData[0xa];
    TYPE type;
};

struct BSFastNavmeshTriLocation;
struct BSFastNavmeshEdgeHandle;
template <class Node, class Edge> class AStarNode;
template <class T, unsigned int Capacity> class BSTSmallArray;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CoverSearchNode;

class CombatNavmeshSearch {
public:
    virtual ~CombatNavmeshSearch();
    virtual bool GetNodeConnections(const CoverSearchNode*, BSTSmallArray<CoverSearchNode*, 3>&);
    virtual bool IsGoalNode(const CoverSearchNode*);
    virtual CoverSearchNode* AddStartNode(const BSFastNavmeshTriLocation&, float);
    virtual void AddStartNodes();
    virtual CoverSearchNode* AddNode(const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, CoverSearchNode*, float);
    virtual CoverSearchNode* AddGoalNode(CoverSearchNode&, const NiPoint3&, uint16_t);

    unsigned char searchData[0x110];
    CoverSearchNode* currentNode;
};

class CombatCoverEdge {
public:
    NiPoint3 GetPosition(float distance) const { return start + direction * distance; }

    unsigned char edgeData[0x18];
    NiPoint3 start;
    NiPoint3 end;
    unsigned char navmeshData[0xc];
    NiPoint3 direction;
    unsigned char coverData[0x10];
};

class CombatCoverEdgeLocation {
public:
    uint16_t edgeIndex;
    uint16_t segmentIndex;
    float distance;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* GetData() const { return static_cast<const T*>(this->data); }
};

class CombatCoverEdgeSegmentArray : public BSTArray<unsigned char> {};
class CombatCoverSearch {
public:
    const CombatCoverEdge* GetCoverEdges() const { return coverEdges.GetData(); }
    const CombatCoverEdgeLocation* GetCoverEdgeLocations() const { return coverLocations.GetData(); }

    unsigned char searchData[0x88];
    BSTArray<CombatCoverEdge> coverEdges;
    CombatCoverEdgeSegmentArray coverSegments;
    BSTArray<CombatCoverEdgeLocation> coverLocations;
};

class CombatCoverUtilities {
public:
    static bool CheckCover(const CombatNavmeshSearchNode&, CombatCoverSearch*);
    static bool CheckCoverEdges(const CombatNavmeshSearchNode&, CombatCoverSearch*);
    static bool CheckCoverLocation(const CombatNavmeshSearchNode&, CombatCoverSearch*);
};

class CombatPathingGoalPolicy {
public:
    enum RESULT { kNotGoal, kGoal, kPartialGoal, kRequeue, kAddedGoals };
};

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    RESULT IsGoal(const CombatNavmeshSearchNode& node) const;
private:
    CombatNavmeshSearch* navmeshSearch;
    CombatCoverSearch* coverSearch;
};

// src: PC_PDB_2019 0x141011fe0
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyFindCover::IsGoal(const CombatNavmeshSearchNode& node) const {
    RESULT result = kNotGoal;
    switch (node.type) {
    case CombatNavmeshSearchNode::kTriangle:
        result = CombatCoverUtilities::CheckCover(node, coverSearch) ? kRequeue : kNotGoal;
        break;
    case CombatNavmeshSearchNode::kCoverEdges: {
        const unsigned int previousCount = coverSearch->coverLocations.size;
        if (CombatCoverUtilities::CheckCoverEdges(node, coverSearch)) {
            for (unsigned int locationIndex = previousCount; locationIndex < coverSearch->coverLocations.size; ++locationIndex) {
                CombatNavmeshSearch& navSearch = *navmeshSearch;
                const CombatCoverEdgeLocation* location = coverSearch->GetCoverEdgeLocations() + locationIndex;
                const uint16_t edgeIndex = location->edgeIndex;
                const float distance = location->distance;
                const NiPoint3 position = coverSearch->GetCoverEdges()[edgeIndex].GetPosition(distance);
                navSearch.AddGoalNode(*navSearch.currentNode, position, static_cast<uint16_t>(locationIndex));
            }
            result = kAddedGoals;
        }
        break;
    }
    case CombatNavmeshSearchNode::kCoverLocation:
        result = CombatCoverUtilities::CheckCoverLocation(node, coverSearch) ? kGoal : kNotGoal;
        break;
    }
    return result;
}
}   // namespace f4m_141011fe0
