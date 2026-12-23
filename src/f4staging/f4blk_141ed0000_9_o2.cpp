// src/f4staging/f4blk_141ed0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ed9080
namespace f4m_141ed9080 {
class hkbNode;
class hkbBehaviorGraph
{
public:
    hkbNode* getNodeTemplate(const hkbNode* node) const;
    char pad00[0xf0];
    void* pad;
};

struct hkbEventQueue;

struct hkbEvent
{
    int m_id;                   // 0x00
    void* m_payload;            // 0x08
    hkbNode* m_sender;          // 0x10
};

void FUN_14164a090(hkbEventQueue* queue, const hkbEvent* event);

class hkbCharacterOwner
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual int mapEventId(int id);     // 0x20
};

struct hkbBehaviorHolder
{
    char pad00[0xf0];
    hkbCharacterOwner* m_owner;         // 0xf0
};

struct hkbCharacter
{
    char pad00[0x80];
    hkbBehaviorGraph* m_behavior;       // 0x80
    char pad88[0xb8 - 0x88];
    hkbEventQueue* m_eventQueue;        // 0xb8
};

struct hkbContext
{
    hkbCharacter* m_character;          // 0x00
    hkbBehaviorGraph* m_rootBehavior;   // 0x08
    hkbBehaviorHolder* m_behavior;      // 0x10
    char pad18[8];
    hkbEventQueue* m_eventQueue;        // 0x20
};

struct hkbFootIkLeg
{
    char pad00[0x50];
    int m_footIkEventId;                // 0x50
    char pad54[4];
    void* m_payload;                    // 0x58
    char pad60[0x82 - 0x60];
    bool m_isTrackingOff;               // 0x82
    bool m_isTrackingOn;                // 0x83
    char pad84[0x90 - 0x84];
};

class hkbModifier
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void update(const hkbContext& context, float timestep);
    char pad08[0x88 - 0x08];
};

class hkbFootIkModifier : public hkbModifier
{
public:
    virtual void update(const hkbContext& context, float timestep);

    hkbFootIkLeg* m_legsData;           // 0x88
    int m_legsSize;                     // 0x90
};

// src: PC_PDB_2019 0x141ed9080
void hkbFootIkModifier::update(const hkbContext& context, float timestep)
{
    hkbEventQueue* queue = context.m_eventQueue;
    if (!queue)
        queue = context.m_character->m_eventQueue;
    const int numLegs = m_legsSize;
    for (int i = 0; i < numLegs; i++)
    {
        hkbFootIkLeg& leg = m_legsData[i];
        if (leg.m_isTrackingOn && !leg.m_isTrackingOff && leg.m_footIkEventId != -1)
        {
            hkbBehaviorHolder* holder = context.m_behavior;
            hkbCharacterOwner* owner = holder->m_owner;
            hkbBehaviorGraph* root = context.m_rootBehavior;
            if (!root)
                root = context.m_character->m_behavior;
            hkbEvent event;
            hkbNode* sender = root->getNodeTemplate((const hkbNode*)this);
            event.m_id = leg.m_footIkEventId;
            event.m_payload = leg.m_payload;
            event.m_sender = sender;
            if (owner)
                event.m_id = owner->mapEventId(event.m_id);
            FUN_14164a090(queue, &event);
        }
    }
}
}   // namespace f4m_141ed9080

// @f4 0x141ed9190
namespace f4m_141ed9190 {
// src: PC_PDB_2019 0x141ed9190
class hkaFootPlacementIkSolver : public hkReferencedObject
{
public:
    virtual ~hkaFootPlacementIkSolver();
};

class hkbContext;

class hkbModifier
{
public:
    virtual ~hkbModifier();
    char pad08[0x50];
};

class hkbFootIkModifier : public hkbModifier
{
public:
    struct InternalLegData
    {
        hkVector4 m_groundPosition;                // +0x00
        hkaFootPlacementIkSolver* m_footIkSolver;  // +0x10
    };
    virtual void deactivate(const hkbContext& context);
    char pad58[0x70];
    hkArray<InternalLegData, hkContainerHeapAllocator> m_internalLegData;    // +0xc8
    float m_prevIsFootIkEnabled;                   // +0xd8
    hkBool m_isSetUp;                                // +0xdc
    hkBool m_isGroundPositionValid;                  // +0xdd
};

void hkbFootIkModifier::deactivate(const hkbContext& context)
{
    for (int i = 0; i < m_internalLegData.getSize(); i++)
    {
        if (m_internalLegData[i].m_footIkSolver)
            delete m_internalLegData[i].m_footIkSolver;
        m_internalLegData[i].m_footIkSolver = 0;
        m_internalLegData[i].m_groundPosition.setZero();
    }
    m_isSetUp = false;
    m_prevIsFootIkEnabled = 0.0f;
}
}   // namespace f4m_141ed9190

// @f4 0x141ed9250
#pragma push_macro("g_vectorfConstants")
namespace f4m_141ed9250 {
// src: PC_PDB_2019 0x141ed9250
// hkbFootIkModifier::isValid
#define g_vectorfConstants DAT_143828450

extern const char DAT_142dd0060[];
extern const char DAT_142dd00d0[];
extern const char DAT_142dd0120[];
extern const char DAT_142dd0180[];
extern const char DAT_142dd01e0[];

class hkbCharacter;

class hkbVariableBindingSet
{
public:
	struct Binding;

	const Binding* findBindingByMemberPath(const char* memberPath) const;
};

class hkbModifier
{
public:
	virtual ~hkbModifier();

	hkUint16 m_memSizeAndFlags;
	hkInt16 m_referenceCount;
	hkbVariableBindingSet* m_variableBindingSet;
	hkArray<void*> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
	hkUlong m_userData;
	hkStringPtr m_name;
	hkInt16 m_id;
	hkInt8 m_cloneState;
	hkInt8 m_type;
	void* m_nodeInfo;
	hkBool m_enable;
	hkBool m_padModifier[3];
};

struct hkbEventProperty
{
	int m_id;
	void* m_payload;
};

class hkbFootIkModifier : public hkbModifier
{
public:
	struct Leg
	{
		hkQsTransformf m_originalAnkleTransformMS;
		hkVector4f m_kneeAxisLS;
		hkVector4f m_footEndLS;
		hkbEventProperty m_ungroundedEvent;
		float m_footPlantedAnkleHeightMS;
		float m_footRaisedAnkleHeightMS;
		float m_maxAnkleHeightMS;
		float m_minAnkleHeightMS;
		float m_maxKneeAngleDegrees;
		float m_minKneeAngleDegrees;
		float m_verticalError;
		hkInt16 m_hipIndex;
		hkInt16 m_kneeIndex;
		hkInt16 m_ankleIndex;
		hkBool m_hitSomething;
		hkBool m_isPlantedMS;
		hkBool m_isOriginalAnkleTransformMSSet;
	};

	struct hkbFootIkGains
	{
		float m_onOffGain;
		float m_groundAscendingGain;
		float m_groundDescendingGain;
		float m_footPlantedGain;
		float m_footRaisedGain;
		float m_footLockingGain;
		float m_ankleRotationGain;
		float m_worldFromModelFeedbackGain;
		float m_errorUpDownBias;
		float m_alignWorldFromModelGain;
		float m_hipOrientationGain;
		float m_maxKneeAngleDifference;
	};

	virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

	hkbFootIkGains m_gains;
	hkArray<Leg> m_legs;
};

bool hkbFootIkModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
	const hkbVariableBindingSet* bindings = m_variableBindingSet;

	for (int i = 0; i < m_legs.getSize(); i++)
	{
		const Leg& leg = m_legs[i];

		char ankleMemberPath[32];
		char kneeMemberPath[32];
		char hipMemberPath[32];
		hkString::sprintf(ankleMemberPath, "legs:%d/ankleIndex", i);
		hkString::sprintf(kneeMemberPath, "legs:%d/kneeIndex", i);
		hkString::sprintf(hipMemberPath, "legs:%d/hipIndex", i);

		const bool ankleSet = leg.m_ankleIndex >= 0 || (bindings && bindings->findBindingByMemberPath(ankleMemberPath));
		const bool kneeSet = leg.m_kneeIndex >= 0 || (bindings && bindings->findBindingByMemberPath(kneeMemberPath));
		const bool hipSet = leg.m_hipIndex >= 0 || (bindings && bindings->findBindingByMemberPath(hipMemberPath));

		if (!ankleSet || !kneeSet || !hipSet)
		{
			errorString = "You must specify the three bones for each leg.";
			return false;
		}

		if (leg.m_ankleIndex >= 0 && leg.m_kneeIndex >= 0 && leg.m_hipIndex >= 0)
		{
			if (leg.m_ankleIndex == leg.m_kneeIndex || leg.m_kneeIndex == leg.m_hipIndex || leg.m_hipIndex == leg.m_ankleIndex)
			{
				errorString = DAT_142dd0060;
				return false;
			}
		}

		if (!leg.m_kneeAxisLS.isNormalized<3>())
		{
			errorString = "The kneeAxisLS must be normalized.";
			return false;
		}

		if (leg.m_minKneeAngleDegrees >= leg.m_maxKneeAngleDegrees)
		{
			errorString = DAT_142dd00d0;
			return false;
		}

		if (!(leg.m_footPlantedAnkleHeightMS >= leg.m_minAnkleHeightMS) || leg.m_footPlantedAnkleHeightMS > leg.m_maxAnkleHeightMS)
		{
			errorString = DAT_142dd0120;
			return false;
		}

		if (!(leg.m_footRaisedAnkleHeightMS >= leg.m_minAnkleHeightMS) || leg.m_footRaisedAnkleHeightMS > leg.m_maxAnkleHeightMS)
		{
			errorString = DAT_142dd0180;
			return false;
		}

		if (leg.m_footPlantedAnkleHeightMS > leg.m_footRaisedAnkleHeightMS)
		{
			errorString = DAT_142dd01e0;
			return false;
		}
	}

	return true;
}
}   // namespace f4m_141ed9250
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141ed9520
namespace f4m_141ed9520 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_141ed8a80(uint64_t, uint64_t);

void FUN_141ed9520(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xe0));
  if (value1 == 0) {
    return;
  }
  FUN_141ed8a80((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_141ed9520
