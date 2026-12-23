// src/f4staging/f4blk_141d90000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141d9c330
namespace f4m_141d9c330 {
extern float DAT_1438532a8;

struct hknpBodyId
{
	int m_value;
};

struct hknpMotionId
{
	int m_value;
};

struct hknpThreadSafetyCheck
{
	void acquireReadAccess();
	void releaseReadAccess();
};

struct hknpBody
{
	char m_transform[0x40];
	unsigned int m_flags;
	unsigned int m_collisionFilterInfo;
	const void* m_shape;
	char m_aabb[0x10];
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	char reserved6c[0x24];
};

struct hknpMotion
{
	char reserved00[0x20];
	hkHalf m_inverseInertia[4];
	char reserved28[0x80 - 0x28];
};

class hknpBSWorld
{
public:
	char reserved00[0x20];
	hknpBody* m_bodies;
	char reserved28[0xe0 - 0x28];
	hknpMotion* m_motions;
	char reservede8[0x690 - 0xe8];
	hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct bhkWorld
{
	char reserved00[0x60];
	struct WorldPointer
	{
		hknpBSWorld* m_pntr;
	} spWorldNP;
};

class bhkNPCollisionObject;
class bhkCharacterController;

struct hknpCharacterObjectInteractionEvent
{
	hkVector4f m_position;
	hkVector4f m_normal;
	float m_objectImpulse;
	float m_timestep;
	float m_projectedVelocity;
	float m_objectMassInv;
	hknpBodyId m_bodyId;
	char reserved34[0x40 - 0x34];
};

struct hknpCharacterObjectInteractionResult
{
	hkVector4f m_objectImpulse;
	hkVector4f m_impulsePosition;
};

class bhkICharOrientationController
{
public:
	virtual void ReservedVirtual00();
	virtual void ReservedVirtual01();
	virtual void ReservedVirtual02();
	virtual void ReservedVirtual03();
	virtual void ReservedVirtual04();
	virtual void AdjustMovingBumpedObjectImpl(bhkCharacterController* controller, const hkVector4f* position, float magnitude, hkVector4f* impulse);
};

class bhkNPCollisionObject
{
public:
	static bhkNPCollisionObject* Getbhk(const hknpBSWorld* world, const hknpBodyId& bodyId);
};

namespace BSCRC32
{
	void GenerateCRC(unsigned int& result, unsigned int value, unsigned int seed);
}

struct ScatterEntry
{
	unsigned int key;
	float value;
	ScatterEntry* next;
};

struct ScatterTable
{
	unsigned int reserved00;
	unsigned int size;
	unsigned long long reserved08;
	ScatterEntry* pTerminator;
	unsigned long long reserved18;
	ScatterEntry* pTable;
};

static bool GetAtInner(ScatterTable& expirationTable, unsigned int bodyKey, float& outVal)
{
	unsigned int expirationHash;
	BSCRC32::GenerateCRC(expirationHash, bodyKey, 0);
	ScatterEntry* foundEntry = nullptr;
	if (expirationTable.pTable != nullptr)
	{
		ScatterEntry* entry = &expirationTable.pTable[expirationHash & (expirationTable.size - 1)];
		if (entry != nullptr && entry->next != nullptr)
		{
			do
			{
				if (entry->key == bodyKey)
				{
					foundEntry = entry;
					break;
				}
				entry = entry->next;
			} while (entry != nullptr && entry != expirationTable.pTerminator);
		}
	}
	const bool bFound = (foundEntry != nullptr);
	if (bFound & bFound)
		outVal = foundEntry->value;
	return bFound;
}

struct NiPointerRef
{
	bhkNPCollisionObject* m_pObject;
};

struct ControllerFlags
{
	unsigned int reservedLow : 3;
	unsigned int adjustBumpedObject : 1;
	unsigned int reservedHigh : 28;
};

class bhkCharacterController
{
public:
	virtual void ReservedVirtual00();
	virtual void ReservedVirtual01();
	virtual void ReservedVirtual02();
	virtual void ReservedVirtual03();
	virtual void ReservedVirtual04();
	virtual void ReservedVirtual05();
	virtual void ReservedVirtual06();
	virtual void ReservedVirtual07();
	virtual void ReservedVirtual08();
	virtual void ReservedVirtual09();
	virtual void ReservedVirtual0a();
	virtual void ReservedVirtual0b();
	virtual void ReservedVirtual0c();
	virtual void ReservedVirtual0d();
	virtual void ReservedVirtual0e();
	virtual void ReservedVirtual0f();
	virtual void ReservedVirtual10();
	virtual void ReservedVirtual11();
	virtual void ReservedVirtual12();
	virtual void ReservedVirtual13();
	virtual void ReservedVirtual14();
	virtual void ReservedVirtual15();
	virtual void ReservedVirtual16();
	virtual void ReservedVirtual17();
	virtual void ReservedVirtual18();
	virtual void ReservedVirtual19();
	virtual void ReservedVirtual1a();
	virtual void ReservedVirtual1b();
	virtual void ReservedVirtual1c();
	virtual void ReservedVirtual1d();
	virtual void ReservedVirtual1e();
	virtual void ReservedVirtual1f();
	virtual void ReservedVirtual20();
	virtual void ReservedVirtual21();
	virtual void ReservedVirtual22();
	virtual void ReservedVirtual23();
	virtual void ReservedVirtual24();
	virtual void ReservedVirtual25();
	virtual void ReservedVirtual26();
	virtual void ReservedVirtual27();
	virtual void ReservedVirtual28();
	virtual void ReservedVirtual29();
	virtual void ReservedVirtual2a();
	virtual void ReservedVirtual2b();
	virtual void ReservedVirtual2c();
	virtual void ReservedVirtual2d();
	virtual void ReservedVirtual2e();
	virtual void ReservedVirtual2f();
	virtual void ReservedVirtual30();
	virtual void ReservedVirtual31();
	virtual void ReservedVirtual32();
	virtual void ReservedVirtual33();
	virtual void ReservedVirtual34();
	virtual void ReservedVirtual35();
	virtual void ReservedVirtual36();
	virtual void ReservedVirtual37();
	virtual void ReservedVirtual38();
	virtual void ReservedVirtual39();
	virtual void ReservedVirtual3a();
	virtual void ReservedVirtual3b();
	virtual void ReservedVirtual3c();
	virtual void ReservedVirtual3d();
	virtual void ReservedVirtual3e();
	virtual void ReservedVirtual3f();
	virtual bhkWorld* GetWorldImpl();
	void SetBumpedBody(bhkNPCollisionObject* bumpedBody);
	void HandleBumpedObject(const hknpCharacterObjectInteractionEvent& arInput, hknpCharacterObjectInteractionResult& arOutput);

	char reserved08[0x268 - 0x08];
	bhkICharOrientationController* pOrientationCtrl;
	char reserved270[0x300 - 0x270];
	unsigned int iFlags;
	char reserved304[0x390 - 0x304];
	NiPointerRef spSupportBody;
	float fBumpedForce;
	char reserved39c[0x3b0 - 0x39c];
	char reserved3b0[8];
	ScatterTable BumpedBodyIdExpirationTable;
};

bool FUN_1405c9a50(void* table, ScatterEntry* entries, unsigned int hash, unsigned int* key, float* value, void* functor);
void FUN_1405d1450(void* table);

// src: PC_PDB_2019 0x141d9c330
void bhkCharacterController::HandleBumpedObject(const hknpCharacterObjectInteractionEvent& arInput, hknpCharacterObjectInteractionResult& arOutput)
{
	bhkWorld* world = GetWorldImpl();
	hknpBSWorld* npWorld = world->spWorldNP.m_pntr;
	int bodyId = arInput.m_bodyId.m_value;

	npWorld->m_threadSafetyCheck.acquireReadAccess();
	const hknpBody* body = &npWorld->m_bodies[bodyId];
	npWorld->m_threadSafetyCheck.releaseReadAccess();

	int motionId = body->m_motionId.m_value;

	npWorld->m_threadSafetyCheck.acquireReadAccess();
	const hknpMotion* motion = &npWorld->m_motions[motionId];
	npWorld->m_threadSafetyCheck.releaseReadAccess();

	__m128 inverseInertia = _mm_castsi128_ps(_mm_unpacklo_epi16(_mm_setzero_si128(), _mm_castpd_si128(_mm_load_sd((const double*)motion->m_inverseInertia))));
	__m128 inverseMass = _mm_shuffle_ps(inverseInertia, inverseInertia, 0xff);
	unsigned int collisionFilterInfo = body->m_collisionFilterInfo;
	__m128 massReciprocal = _mm_rcp_ps(inverseMass);
	__m128 equalsZero = _mm_cmpeq_ps(_mm_setzero_ps(), inverseMass);
	__m128 objectMass = _mm_andnot_ps(equalsZero, _mm_mul_ps(_mm_sub_ps(*(__m128*)hkMath::hkSse_floatTwo, _mm_mul_ps(massReciprocal, inverseMass)), massReciprocal));

	__m128 impulseSquared = _mm_mul_ps(arOutput.m_objectImpulse.m_quad, arOutput.m_objectImpulse.m_quad);
	__m128 impulseLengthSquared = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(impulseSquared, impulseSquared, 85), _mm_shuffle_ps(impulseSquared, impulseSquared, 0)), _mm_shuffle_ps(impulseSquared, impulseSquared, 170));
	__m128 impulseRsqrt = _mm_rsqrt_ps(impulseLengthSquared);
	__m128 impulseMagnitude = _mm_andnot_ps(_mm_cmple_ps(impulseLengthSquared, _mm_setzero_ps()), _mm_mul_ps(_mm_mul_ps(_mm_sub_ps(*(__m128*)hkMath::hkSse_floatThree, _mm_mul_ps(_mm_mul_ps(impulseRsqrt, impulseLengthSquared), impulseRsqrt)), _mm_mul_ps(impulseRsqrt, *(__m128*)hkMath::hkSse_floatHalf)), impulseLengthSquared));
	bhkNPCollisionObject* bumpedBody = bhkNPCollisionObject::Getbhk(npWorld, arInput.m_bodyId);
	if (!(_mm_cvtss_f32(objectMass) > 0.0f) || _mm_cvtss_f32(objectMass) >= DAT_1438532a8 || bumpedBody == nullptr || bumpedBody == spSupportBody.m_pObject)
	{
		arOutput.m_objectImpulse.m_quad = _mm_setzero_ps();
		return;
	}

	float scale = 1.0f;
	switch (collisionFilterInfo & 0x7f)
	{
	case 6:
		scale = 0.0f;
		break;
	case 10:
		if (_mm_cvtss_f32(objectMass) > DAT_1438532a8 * 0.5f)
			scale = 0.1f;
		break;
	case 14:
		scale = 0.1f;
		break;
	default:
		break;
	}

	bool adjustBumpedObject = (iFlags >> 3) & 1;
	if (adjustBumpedObject)
		pOrientationCtrl->AdjustMovingBumpedObjectImpl(this, &arInput.m_position, _mm_cvtss_f32(impulseMagnitude), &arOutput.m_objectImpulse);

	float scaledMagnitude = _mm_cvtss_f32(impulseMagnitude) * scale;
	arOutput.m_objectImpulse.m_quad = _mm_mul_ps(_mm_set_ps1(scale), arOutput.m_objectImpulse.m_quad);

	if (scaledMagnitude > fBumpedForce)
	{
		fBumpedForce = scaledMagnitude;
		SetBumpedBody(bumpedBody);
	}

	ScatterTable& expirationTable = BumpedBodyIdExpirationTable;
	float foundVal = 0.0f;
	if (GetAtInner(expirationTable, (unsigned int)body->m_id.m_value, foundVal) && foundVal == 3.402823466e38f)
		arOutput.m_objectImpulse.m_quad = _mm_setzero_ps();

	{
		struct NoOpPreviousValueFunctor
		{
		};
		NoOpPreviousValueFunctor functor;
		float expirationValue = 3.402823466e38f;
		unsigned int storedKey = (unsigned int)body->m_id.m_value;
		unsigned int insertHash;
		BSCRC32::GenerateCRC(insertHash, storedKey, 0);
		unsigned int hashCopy = insertHash;
		while (!FUN_1405c9a50(&expirationTable, expirationTable.pTable, hashCopy, &storedKey, &expirationValue, &functor))
			FUN_1405d1450(&expirationTable);
	}
}
}   // namespace f4m_141d9c330
