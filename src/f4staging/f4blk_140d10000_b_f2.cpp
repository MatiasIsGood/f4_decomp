// src/f4staging/f4blk_140d10000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140d1b490
namespace f4m_140d1b490 {
// BGSImpactManager::ApplyActorKnockEffect

class BGSAction;
class HitData;

struct __declspec(align(16)) NiPoint3A
{
	__forceinline NiPoint3A(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
	__forceinline __m128 GetSquaredDistance(const NiPoint3A& arPoint) const
	{
		__m128 kDelta = _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x));
		kDelta = _mm_mul_ps(kDelta, kDelta);
		__m128 kYZ = _mm_shuffle_ps(kDelta, kDelta, 0x99);
		kDelta = _mm_add_ss(kDelta, kYZ);
		kYZ = _mm_shuffle_ps(kYZ, kYZ, 0x55);
		return _mm_add_ss(kDelta, kYZ);
	}

	float x;
	float y;
	float z;
	float w;
};

class ActorValueOwner
{
public:
	virtual ~ActorValueOwner();
};

enum STAGGER_MAGNITUDE
{
	STAGGER_NONE = 0
};


class Actor
{
public:
	void Stagger(STAGGER_MAGNITUDE aeMagnitude, BGSAction* apAction, const HitData* apHitData);

	char cPad00[0x58];
	ActorValueOwner kActorValueOwner;   // 0x58
	char cPad60[0xd0 - 0x60];
	NiPoint3A kLocation;   // 0xd0
};

class BGSDefaultObjectManager
{
public:
	char cPad[0x218];
	BGSAction* pStaggerAction;   // 0x218
};

template <class T>
struct BSTSingletonImplicit
{
	static T& QInstance();
};

class BGSImpactManager
{
public:
	void ApplyActorKnockEffect(Actor* apActor, const NiPoint3& arSourceLocation, float afMagnitude, float afRadiusSqr);
};


class CombatFormulas
{
public:
	static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStaggerAmount);
};

// src: PC_PDB_2019 0x140d1b490
// The squared distance stays a vector; the radius test reads its low lane with _mm_cvtss_f32, which keeps the stack argument load next to comiss.
void BGSImpactManager::ApplyActorKnockEffect(Actor* apActor, const NiPoint3& arSourceLocation, float afMagnitude, float afRadiusSqr)
{
	const __m128 kDist = apActor->kLocation.GetSquaredDistance(NiPoint3A(arSourceLocation));
	const float fDistSqr = _mm_cvtss_f32(kDist);
	if (_mm_cvtss_f32(kDist) > afRadiusSqr)
		return;
	const float fStagger = (afRadiusSqr - fDistSqr) / afRadiusSqr * afMagnitude;
	if (fStagger == 0.0f)
		return;
	ActorValueOwner* pTarget = apActor ? &apActor->kActorValueOwner : 0;
	BGSAction* pAction = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pStaggerAction;
	apActor->Stagger(CombatFormulas::CalcStagger(0, pTarget, (int)fStagger), pAction, 0);
}
}   // namespace f4m_140d1b490

// @f4 0x140d1bd20
namespace f4m_140d1bd20 {
// The object whose position is being tested.
struct PositionTestTag;

extern "C" {
bool  FUN_1404bf080(PositionTestTag* a1, float* target);
void* FUN_141ac9a70();
float* FUN_141acceb0(void* a1);
float FUN_1404bf060(PositionTestTag* a1);
}

// FUN_140d1bd20: tests whether a 3-component position is within an object's tolerance of the current position.
bool FUN_140d1bd20(PositionTestTag* self, float* target)
{
    bool result = FUN_1404bf080(self, target);
    if (!result) {
        float* current = FUN_141acceb0(FUN_141ac9a70());
        float epsilon = FUN_1404bf060(self);
        result = (fabsf(target[0] - current[0]) < epsilon &&
                  fabsf(target[1] - current[1]) < epsilon &&
                  fabsf(target[2] - current[2]) < epsilon);
    }
    return result;
}
}   // namespace f4m_140d1bd20
