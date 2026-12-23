// src/f4staging/f4blk_140180000_2_f4_mnipoint3a-nipoint3copy-nipoint3-nipoint4-nirefobject.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "hkcdRay.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <DirectXMath.h>

// @f4 0x140182e10
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace f4m_140182e10 {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class TESObjectCELL;
class BGSTextureSet;

extern const __m128 DAT_142c4a520;   // g_XMInfinity

class NiAVObject : public NiRefObject
{
};

inline __m128 LoadRow(const NiPoint4& arRow)
{
	const NiPoint4* const& _r0 = &arRow + 0; (void)_r0;
	const NiPoint4* const& _r1 = &arRow + 1; (void)_r1;
	const NiPoint4* const& _r2 = &arRow + 2; (void)_r2;
	const NiPoint4* const& _r3 = &arRow + 3; (void)_r3;
	const NiPoint4* const& _r4 = &arRow + 4; (void)_r4;
	const NiPoint4* const& _r5 = &arRow + 5; (void)_r5;
	const NiPoint4* const& _r6 = &arRow + 6; (void)_r6;
	const NiPoint4* const& _r7 = &arRow + 7; (void)_r7;
	const NiPoint4* const& _r8 = &arRow + 8; (void)_r8;
	const NiPoint4* const& _r9 = &arRow + 9; (void)_r9;
	const NiPoint4* const& _r10 = &arRow + 10; (void)_r10;
	return _mm_load_ps(arRow.m_pt);
}

struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
	AlignedPoint3A() {}
	AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
	AlignedPoint3A(const AlignedPoint3A& pt) { *reinterpret_cast<__m128*>(this) = pt; }
	AlignedPoint3A(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; }

	void Unitize()
	{
		__m128 vValue = _mm_load_ps(&x);
		__m128 vSquared = _mm_mul_ps(vValue, vValue);
		__m128 vShuffle = _mm_shuffle_ps(vSquared, vSquared, 0x99);
		__m128 vSum = _mm_add_ss(vSquared, vShuffle);
		vShuffle = _mm_shuffle_ps(vShuffle, vShuffle, 0x55);
		vSum = _mm_add_ss(vSum, vShuffle);
		vSum = _mm_shuffle_ps(vSum, vSum, 0);
		__m128 vLength = _mm_sqrt_ps(vSum);
		vValue = _mm_div_ps(vValue, vLength);
		__m128 vZero = _mm_setzero_ps();
		__m128 vNotZero = _mm_cmpneq_ps(vLength, vZero);
		__m128 vNotInf = _mm_cmpneq_ps(vLength, DAT_142c4a520);
		vValue = _mm_and_ps(vValue, vNotZero);
		vValue = _mm_and_ps(vValue, vNotInf);
		_mm_store_ps(&x, vValue);
	}

	const AlignedPoint3A& operator=(const AlignedPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); return *this; }
	AlignedPoint3A operator-() const { AlignedPoint3A r; _mm_store_ps(&r.x, _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&x))); return r; }
	AlignedPoint3A operator+(const AlignedPoint3A& pt) const { AlignedPoint3A r; _mm_store_ps(&r.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x))); return r; }
	AlignedPoint3A operator*(float fScalar) const { AlignedPoint3A r; _mm_store_ps(&r.x, _mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(fScalar))); return r; }
};

namespace BSRandom
{
	float Float(float fMin, float fMax);
	float FloatTwoPi();
	int Int(int iMin, int iMax);
}

namespace DecalCaster
{
	enum CUSTOM_PICK
	{
		CUSTOM_PICK_DEFAULT = 0
	};
	unsigned __int64 GenerateDecalLayerCollisions(CUSTOM_PICK ePick, bool bGenerate);
}

class BSUtilities
{
public:
	static void GetRotationZToVectorTranspose(const NiPoint3A& av3Dir, NiMatrix3& arMat);
};

// src: Havok 2014.1.0 SDK, hknpBodyId
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
	enum Preset
	{
		INVALID = 0x7fffffff,
	};

	hknpBodyId() {}
	hknpBodyId(Preset aePreset) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

class hknpShape;

// src: Havok 2014.1.0 SDK, hknpBody (the quality at its offset)
struct hknpBody
{
	hkTransform m_transform;          // 0x00
	hkUint32 m_flags;                 // 0x40
	hkUint16 m_materialId;            // 0x44
	hkUint16 m_qualityId;             // 0x46
	const hknpShape* m_shape;         // 0x48
	hkUint64 m_aabbMin;               // 0x50
	hkUint64 m_aabbMax;               // 0x58
	hknpBodyId m_id;                  // 0x60
	hkUint32 m_motionId;              // 0x64
	hkUint64 unknown068;
	hkUint64 unknown070;
	hkUint64 unknown078;
	hkUint64 unknown080;
	hkUint64 unknown088;
};

class hknpThreadSafetyCheck
{
public:
	void acquireReadAccess();
	void releaseReadAccess();
};

// src: Havok 2014.1.0 SDK, hknpWorld (the bodies and the thread check at their offsets)
class hknpBSWorld
{
public:
	__forceinline const hknpBody& getBody(hknpBodyId aId)
	{
		m_threadSafetyCheck.acquireReadAccess();
		const hknpBody& rBody = m_bodies[aId.value()];
		m_threadSafetyCheck.releaseReadAccess();
		return rBody;
	}

	hkUint64 unknown000;
	hkUint64 unknown008;
	hkUint64 unknown010;
	hkUint64 unknown018;
	hkArray<hknpBody> m_bodies;       // 0x20
	hkUint64 unknown030[0xcc];
	hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// src: PC_PDB_2019 (bhkWorld: the Havok world at its offset)
class bhkWorld
{
public:
	bool PickObject(class bhkPickData& arPickData);

	hkUint64 unknown000[0xc];
	hknpBSWorld* pWorld;   // 0x60
};

class TESObjectCELL
{
public:
	bhkWorld* GetHavokWorld();
	void AddDecal(class DECAL_CREATION_DATA& arDecalData, bool abForceAdd);
};

class TES
{
public:
	TESObjectCELL* GetCellForPoint(NiPoint3 kPoint);
};

extern TES* tes;

namespace bhkUtilFunctions
{
	NiAVObject* GetAVObjectFromBodyID(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

TESObjectREFR* FUN_140408580(NiAVObject* apObject);   // TESObjectREFR::FindReferenceFor3D

// src: Havok 2014.1.0 SDK, hknpCollisionResult
struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hkUint16 m_shapeMaterialId;
		hkPadSpu<hkUint32> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	hknpCollisionResult() { clear(); }

	void clear()
	{
		m_queryType = 0;
		m_position.setZero();
		m_normal.setZero();
		m_hitResult = 0;
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::INVALID;
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		(&m_queryBodyInfo.m_shapeMaterialId)[0] = 0xffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::INVALID;
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = 0xffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
	}

	hkVector4 m_position;
	hkVector4 m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hkUint32 m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

// src: Havok 2014.1.0 SDK, hknpCollisionQueryCollector.h
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	hknpCollisionQueryCollector() : m_hints(0) {}
	virtual ~hknpCollisionQueryCollector() {}
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

// src: Havok 2014.1.0 SDK, hknpAllHitsCollector.h
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
	__forceinline hknpAllHitsCollector() { reset(); }
	virtual __forceinline ~hknpAllHitsCollector() { reset(); }

	virtual void reset()
	{
		m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
		m_hits.clear();
	}
	virtual void addHit(const hknpCollisionResult& hit);
	virtual bool hasHit() const { return m_hits.getSize() > 0; }
	virtual int getNumHits() const { return m_hits.getSize(); }
	virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }

	hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

// src: PDB 1.10.155 (struct hknpCollisionQuery and its filter data: members at their offsets, the size, 0x20)
struct hknpQueryFilterData
{
	hkUint16 m_materialId;               // 00
	hkUint32 m_collisionFilterInfo;      // 04
	hkUint64 m_userData;                 // 08
};

struct hknpCollisionQuery
{
	void* m_filter;                      // 00
	hknpQueryFilterData m_filterData;    // 08
	hkUint8 m_levelOfDetail;             // 18
};

// src: PDB 1.10.155 (struct hknpRayCastQuery: the ray and the flags at their offsets, the size, 0x60)
struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;                       // 20
	hkUint32 m_flags;                    // 50
};

extern float DAT_1458d45d0;   // the scale from game units to Havok units

// src: PDB 1.10.155 (class bhkPickData: members at their offsets, the size, 0xe0)
class bhkPickData
{
public:
	enum COLLECTOR_TYPE
	{
		COLLECTOR_ALL_HITS = 0,
		COLLECTOR_CLOSEST = 3
	};

	bhkPickData();
	~bhkPickData();

	void SetStartEnd(const NiPoint3& arFrom, const NiPoint3& arTo)
	{
		hkVector4f kstart;
		hkVector4f kend;
		kend.m_quad.m128_f32[0] = arTo.x * DAT_1458d45d0;
		kend.m_quad.m128_f32[1] = arTo.y * DAT_1458d45d0;
		kend.m_quad.m128_f32[2] = (&arTo.z)[0] * DAT_1458d45d0;
		kend.m_quad.m128_f32[3] = 0.0f;
		kstart.m_quad.m128_f32[0] = arFrom.x * DAT_1458d45d0;
		kstart.m_quad.m128_f32[1] = arFrom.y * DAT_1458d45d0;
		kstart.m_quad.m128_f32[2] = arFrom.z * DAT_1458d45d0;
		kstart.m_quad.m128_f32[3] = 0.0f;
		hkcdRay& rray = npCastQuery.m_ray;
		hkVector4f kdir;
		kdir.setSub(kend, kstart);
		hkVector4f kdirection;
		kdirection.setXYZ_W(kdir, hkSimdReal::getConstant<HK_QUADREAL_1>());
		kdirection.zeroIfTrue(kdirection.equalZero());
		hkVector4f kinvDirection;
		kinvDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(kdirection);
		kinvDirection.setInt24W(kdirection.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
		rray.m_direction = kdirection;
		rray.m_origin = kstart;
		rray.m_invDirection = kinvDirection;
	}

	hknpRayCastQuery npCastQuery;                  // 00
	hknpCollisionResult npResult;                  // 60
	hkUint64 spCastWorld;                          // c0
	unsigned __int64 CustomCollideLayers;          // c8
	hknpCollisionQueryCollector* pnpCollector;     // d0
	COLLECTOR_TYPE eCollectorType;                 // d8
	bool IncrementPickTime;                        // dc
	bool AllowFailedPicks;                         // dd
	bool bPickFailed;                              // de
};

// the engine's colour: red, green and blue
class NiColor
{
public:
	NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}

	float r;
	float g;
	float b;
};

// src: PC_PDB_2019 (DECAL_CREATION_DATA: members at their offsets, the out-of-line constructor)
class DECAL_CREATION_DATA
{
public:
	DECAL_CREATION_DATA();

	NiMatrix3 kProjection;                  // 0x00
	AlignedPoint3A pOrigin;                      // 0x30
	AlignedPoint3A pDirection;                   // 0x40
	AlignedPoint3A pSurfaceNormal;               // 0x50
	unsigned int hObjRefr;                  // 0x60
	NiPointer<NiAVObject> spAVObj;          // 0x68
	NiAVObject* pClone;                     // 0x70
	BGSTextureSet* pTexSet;                 // 0x78
	BGSTextureSet* pTexSet2;                // 0x80
	int iIndex;                             // 0x88
	float fDecalWidth;                      // 0x8c
	float fDecalHeight;                     // 0x90
	float fDecalDepth;                      // 0x94
	TESObjectCELL* pParentCell;             // 0x98
	float fParallaxOcclusionScale;          // 0xa0
	NiAVObject* pSkinnedDecalNode;          // 0xa8
	float fSpecular;                        // 0xb0
	float fDecalEpsilon;                    // 0xb4
	float fPlacementRadius;                 // 0xb8
	NiColor kVertexColor;                   // 0xbc
	int iBodyParts;                         // 0xc8
	unsigned char cSubTex;                  // 0xcc
	bool bPermanent;                        // 0xcd
	bool bParallaxOcclusionShadows;         // 0xce
	bool bAlphaTesting;                     // 0xcf
	bool bAlphaBlending;                    // 0xd0
	bool bMultiplicativeBlending;           // 0xd1
	unsigned char ucParallaxOcclusionMaxPasses;   // 0xd2
	bool bModelSpace;                       // 0xd3
	bool bForceFade;                        // 0xd4
	bool bTwoSided;                         // 0xd5
	bool bPreprocessed;                     // 0xd6
	bool bManualSaveLoad;                   // 0xd7
	unsigned int uiSceneGraphIndex;         // 0xd8
	float fDecalLifetime;                   // 0xdc
	bool bDynamic;                          // 0xe0
};

class BGSDecalManager
{
public:
	static bool IsValidDecalImpact(TESObjectREFR* apReference);
};

// src: PC_PDB_2019 (DecalData: the sizes, the parallax values, the flags and the colour)
struct DecalData
{
	float fDecalMinWidth;                 // 0x00
	float fDecalMaxWidth;                 // 0x04
	float fDecalMinHeight;                // 0x08
	float fDecalMaxHeight;                // 0x0c
	float fDepth;                         // 0x10
	float fShininess;                     // 0x14
	float fParallaxScale;                 // 0x18
	unsigned char cParallaxPasses;        // 0x1c
	unsigned char cFlags;                 // 0x1d
	unsigned char unknown01E;
	unsigned char unknown01F;
	unsigned char ucColorR;               // 0x20
	unsigned char ucColorG;               // 0x21
	unsigned char ucColorB;               // 0x22
};

// src: PC_PDB_2019 (BGSImpactData: Data, the texture sets and DData at their offsets)
class BGSImpactData
{
public:
	hkUint64 unknown000[0xa];
	float fEffectDuration;                // 0x50
	unsigned int eOrient;                 // 0x54
	float fAngleThreshold;                // 0x58
	float fPlacementRadius;               // 0x5c
	hkUint64 unknown060;
	BGSTextureSet* pDecalTextureSet;      // 0x68
	BGSTextureSet* pDecalTextureSet2;     // 0x70
	hkUint64 unknown078[4];
	DecalData DData;                      // 0x98
};

// src: PC_PDB_2019 (NiAVObject: the world transform at its offset)
class NiAVObjectWorld
{
public:
	hkUint64 unknown000[0xe];
	NiMatrix3 kWorldRotate;               // 0x70
	NiPoint3 kWorldTranslate;             // 0xa0
	float fWorldScale;                    // 0xac
};

// src: PC_PDB_2019 (BSTempEffect: the lifetime, the cell and the age; BSTempEffectParticle: the particle object)
class BSTempEffectParticle : public NiRefObject
{
public:
	float fLifetime;                      // 0x10
	TESObjectCELL* pParentCell;           // 0x18
	float fAge;                           // 0x20
	bool bInitialized;                    // 0x24
	unsigned int uiEffectID;              // 0x28
	NiAVObjectWorld* spParticleObject;    // 0x30
};

class BGSDecalEmitter
{
public:
	int iDecalsToEmit;
	bool bFinished;
	BGSImpactData* pDecalImpactData;
	NiPointer<BSTempEffectParticle> spParticleData;

	void Update();
};

struct DecalCountHolder
{
	hkUint64 unknown000[0x3c];
	unsigned int uiCount;                 // 0x1e0
};

extern DecalCountHolder* DAT_1458d0898;
extern SettingT<GameSettingCollection> fSprayDecalsDistance;
extern SettingT<GameSettingCollection> fSprayDecalsGravity;
extern AlignedPoint3A DAT_1458d4630;   // the scale from Havok units to game units
extern unsigned __int64 DAT_1458d4650;
extern unsigned int DAT_1458d4658;

inline void MakeZRotation(NiMatrix3& arMatrix, float afAngle)
{
	float fSin;
	float fCos;
	DirectX::XMScalarSinCos(&fSin, &fCos, -afAngle);
	__m128 vSin = _mm_set_ss(fSin);
	__m128 vCos = _mm_set_ss(fCos);
	vCos = _mm_unpacklo_ps(vCos, vSin);
	DirectX::XMMATRIX kRotation;
	kRotation.r[0] = vCos;
	vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
	vCos = _mm_mul_ps(vCos, DirectX::g_XMNegateX);
	kRotation.r[1] = vCos;
	_mm_store_ps(arMatrix.m_pEntry[0].m_pt, kRotation.r[0]);
	_mm_store_ps(arMatrix.m_pEntry[1].m_pt, kRotation.r[1]);
	_mm_store_ps(arMatrix.m_pEntry[2].m_pt, DirectX::g_XMIdentityR2);
}

inline NiMatrix3 MulMatrix3(const NiMatrix3& arA, const NiMatrix3& arB)
{
	__m128 kR0 = LoadRow(arA.m_pEntry[0]);
	__m128 kR1 = LoadRow(arA.m_pEntry[1]);
	__m128 kR2 = LoadRow(arA.m_pEntry[2]);
	NiMatrix3 kRes;
	__m128 w = LoadRow(arB.m_pEntry[0]);
	__m128 x = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x00), kR0);
	__m128 y = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x55), kR1);
	__m128 z = _mm_mul_ps(_mm_shuffle_ps(w, w, 0xaa), kR2);
	w = LoadRow(arB.m_pEntry[1]);
	_mm_store_ps(kRes.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(y, x), z));
	x = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x00), kR0);
	y = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x55), kR1);
	z = _mm_mul_ps(_mm_shuffle_ps(w, w, 0xaa), kR2);
	_mm_store_ps(kRes.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(y, x), z));
	w = LoadRow(arB.m_pEntry[2]);
	x = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x00), kR0);
	y = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x55), kR1);
	z = _mm_mul_ps(_mm_shuffle_ps(w, w, 0xaa), kR2);
	_mm_store_ps(kRes.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(y, x), z));
	return kRes;
}

// src: PC_PDB_2019 0x140182e10
void BGSDecalEmitter::Update()
{
	BGSTextureSet* pTexSet = pDecalImpactData ? pDecalImpactData->pDecalTextureSet : 0;
	if (DAT_1458d0898->uiCount > 0 || !pTexSet)
		return;
	if (spParticleData->pParentCell && spParticleData->spParticleObject && iDecalsToEmit > 0 && pDecalImpactData &&
		spParticleData->fAge <= spParticleData->fLifetime)
	{
		AlignedPoint3A dir(LoadRow(spParticleData->spParticleObject->kWorldRotate.m_pEntry[2]));
		dir.Unitize();
		AlignedPoint3A origin = spParticleData->spParticleObject->kWorldTranslate;

		float fSize = BSRandom::Float(pDecalImpactData->DData.fDecalMinWidth, pDecalImpactData->DData.fDecalMaxWidth);

		TESObjectCELL* pCell = spParticleData->pParentCell;
		bhkWorld* pWorld = pCell ? pCell->GetHavokWorld() : 0;

		bhkPickData pd;
		if (pWorld)
		{
			AlignedPoint3A to = dir * fSprayDecalsDistance.Float() + origin;
			to.x += BSRandom::Float(-20.0f, 20.0f);
			to.y += BSRandom::Float(-20.0f, 20.0f);
			float fRandZ = BSRandom::Float(-20.0f, 20.0f);
			float fZ = fRandZ + to.z;
			float fDrop = -(spParticleData->fAge / spParticleData->fLifetime * fSprayDecalsGravity.Float());
			to.z = fDrop + fZ;

			pd.npCastQuery.m_filterData.m_collisionFilterInfo = 0x60000;
			pd.SetStartEnd(origin, to);
			hknpAllHitsCollector collector;
			pd.pnpCollector = &collector;
			pd.eCollectorType = bhkPickData::COLLECTOR_ALL_HITS;

			if ((DAT_1458d4658 & 1) == 0)
			{
				DAT_1458d4658 |= 1;
				DAT_1458d4650 = DecalCaster::GenerateDecalLayerCollisions(DecalCaster::CUSTOM_PICK_DEFAULT, true);
			}
			pd.CustomCollideLayers = DAT_1458d4650;

			pWorld->PickObject(pd);

			bool bDecalAdded = false;
			unsigned int uiNumHits = collector.getNumHits();
			for (unsigned int i = 0; !bDecalAdded && i < uiNumHits; ++i)
			{
				const hknpCollisionResult& rHit = collector.getHits()[i];
				hknpBSWorld* pHkWorld = pWorld->pWorld;
				const hknpBody& rBody = pHkWorld->getBody(rHit.m_hitBodyInfo.m_bodyId);

				AlignedPoint3A hitpos(_mm_mul_ps(rHit.m_position.m_quad, DAT_1458d4630));
				AlignedPoint3A hitnormal(rHit.m_normal.m_quad);
				bool bIsCharacter = (rBody.m_qualityId == 1 || (&rBody.m_qualityId)[0] == 7);

				NiPointer<TESObjectREFR> spReference = FUN_140408580(bhkUtilFunctions::GetAVObjectFromBodyID(*pWorld->pWorld, rHit.m_hitBodyInfo.m_bodyId));

				if (!bIsCharacter && (!spReference || !BGSDecalManager::IsValidDecalImpact(spReference)))
					continue;
				NiMatrix3 rot;
				BSUtilities::GetRotationZToVectorTranspose(-hitnormal, rot);

				NiMatrix3 kzrot;
				MakeZRotation(kzrot, BSRandom::FloatTwoPi());
				rot = MulMatrix3(rot, kzrot);

				int iSubTex = BSRandom::Int(0, 4);

				TESObjectCELL* pHitCell = tes->GetCellForPoint(hitpos);

				DECAL_CREATION_DATA data;
				data.fDecalWidth = fSize;
				data.fDecalHeight = fSize;
				data.kProjection = rot;
				data.pOrigin = hitpos;
				data.fDecalDepth = 48.0f;
				data.pDirection = -hitnormal;
				data.pSurfaceNormal = hitnormal;
				data.cSubTex = (pDecalImpactData->DData.cFlags & 8) ? 0xff : static_cast<unsigned char>(iSubTex);
				data.spAVObj = 0;
				data.pTexSet = pTexSet;
				data.pTexSet2 = pDecalImpactData->pDecalTextureSet2;
				data.bParallaxOcclusionShadows = pDecalImpactData->DData.cFlags & 1;
				data.fParallaxOcclusionScale = pDecalImpactData->DData.fParallaxScale;
				data.ucParallaxOcclusionMaxPasses = pDecalImpactData->DData.cParallaxPasses;
				data.bAlphaTesting = (pDecalImpactData->DData.cFlags >> 2) & 1;
				data.bAlphaBlending = (pDecalImpactData->DData.cFlags >> 1) & 1;
				data.bMultiplicativeBlending = (pDecalImpactData->DData.cFlags >> 4) & 1;
				data.fSpecular = pDecalImpactData->DData.fShininess;
				data.fDecalEpsilon = pDecalImpactData->fAngleThreshold;
				data.fPlacementRadius = pDecalImpactData->fPlacementRadius;
				data.kVertexColor = NiColor(pDecalImpactData->DData.ucColorR * (1.0f / 255.0f), pDecalImpactData->DData.ucColorG * (1.0f / 255.0f),
					(&pDecalImpactData->DData.ucColorB)[0] * (1.0f / 255.0f));

				pHitCell->AddDecal(data, false);

				bDecalAdded = true;
			}
			if (bDecalAdded)
				--iDecalsToEmit;
		}
	}
	else
	{
		bFinished = true;
	}
}
}   // namespace f4m_140182e10
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
