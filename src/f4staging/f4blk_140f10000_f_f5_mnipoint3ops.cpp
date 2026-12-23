// src/f4staging/f4blk_140f10000_f_f5_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "IMovementInterface.h"
#include "MemoryManager.h"

// @f4 0x140f1ff70
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140f1ff70 {
// src: PC_PDB_2019 0x140f1ff70 (ActorMover::RequestRotateActor, Game/AI/Movement/ActorMover.cpp:397-433)
// src: fnv_decomp src/fallout/ai/movement/actormover.cpp:491 (structure only); sibling 0x140f1fc80
// Layouts: PC_PDB_2019 (BSPathingRequest, BSPathingGoal, BSPathingStart, BSPathingFaceTarget, RACE_DATA, IMovementSetGoal)
#define NIPOINT3OPS_SPECIAL_MEMBERS

class Actor;
class BSPathingRequest;
class TESRace;

extern __declspec(thread) int DAT_146a8c9c0;

struct AllocationTagScope
{
	int previous;
	AllocationTagScope(int tag)
	{
		previous = DAT_146a8c9c0;
		DAT_146a8c9c0 = tag;
	}
	~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

template<class T> struct BSTSmartPointerIntrusiveRefCount
{
	static void Acquire(T* apData)
	{
		if (apData)
			_InterlockedIncrement(reinterpret_cast<long*>(&apData->uiRefCount));
	}
	static void Release(T* apData)
	{
		if (apData && _InterlockedDecrement(reinterpret_cast<long*>(&apData->uiRefCount)) == 0)
			delete apData;
	}
};

template<class T, template<class> class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
	BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCount<T>::Acquire(pPtr); }
	BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr)
	{
		if (arPtr.pPtr)
			RefCount<T>::Acquire(arPtr.pPtr);
	}
	template<class U> BSTSmartPointer(const BSTSmartPointer<U, RefCount>& arPtr) : pPtr(arPtr.pPtr) { RefCount<T>::Acquire(pPtr); }
	~BSTSmartPointer() { RefCount<T>::Release(pPtr); }
	T* operator->() const { return pPtr; }
	operator bool() const { return pPtr != 0; }

	T* pPtr;   // 0x0
};

// bspathfinding/bspathinglocation.h (0x30)
class BSPathingLocation
{
public:
	~BSPathingLocation();
	BSPathingLocation& operator=(const BSPathingLocation& arLocation);
	// inline in the game (listing: the client byte is read after the source is built and stored back after the copy)
	void SetLocation(const BSPathingLocation& arLocation)
	{
		unsigned char ucClientData = uiClientData;
		*this = arLocation;
		uiClientData = ucClientData;
	}

	NiPoint3 Location;              // 0x0
	const void* pNavMesh;           // 0x10
	const void* pNavMeshes;         // 0x18
	void* spCell;                   // 0x20
	unsigned short usTriangle;      // 0x28
	unsigned char uiFlags;          // 0x2a
	unsigned char uiClientData;     // 0x2b
};

// bspathfinding/bspathingrequest.h: BSPathingFaceTarget (0x1c)
struct BSPathingFaceTarget
{
	enum FACE_TARGET_TYPE { FACE_TARGET_NONE, FACE_TARGET_ANGLE, FACE_TARGET_POINT, FACE_TARGET_POINT_HEADING };
	FACE_TARGET_TYPE eType;         // 0x0
	NiPoint3 Point;                 // 0x4
	float fAngle;                   // 0x10
	float fAngleToleranceCCW;       // 0x14
	float fAngleToleranceCW;        // 0x18
};

// bspathfinding/bspathingstart.h (0x38)
class BSPathingStart
{
public:
	void SetLocation(const BSPathingLocation& arLocation)
	{
		unsigned char ucClientData = Location.uiClientData;
		Location = arLocation;
		Location.uiClientData = ucClientData;
	}
	BSPathingLocation Location;     // 0x0
	float Tangent;                  // 0x30
};

// bspathfinding/bspathinggoal.h (0x50)
class BSPathingGoal
{
public:
	void SetTargetLocation(const BSPathingLocation& arLocation)
	{
		unsigned char ucClientData = Location.uiClientData;
		Location = arLocation;
		Location.uiClientData = ucClientData;
	}
	void SetFaceTarget(const BSPathingFaceTarget& arTarget);
	NiPoint3 TargetPoint;           // 0x0
	float fTargetAngleTolerance;    // 0xc
	BSPathingLocation Location;     // 0x10
	float fZDelta;                  // 0x40
	float fGoalRadius;              // 0x44
	float fNormalizedSpeedAtGoal;   // 0x48
};

// bspathfinding/bspathingrequest.h (0x140)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
	virtual ~BSPathingRequest();
	BSPathingStart Start;                    // 0x10
	BSPathingGoal Goal;                      // 0x48
	unsigned char Restrictions[0x18];        // 0x98
	unsigned char SearchParameters[0xc];     // 0xb0
	unsigned char pad_0bc[0x4];
	float fRadius;                           // 0xc0 ActorAttributes
	float fHeight;                           // 0xc4
	float fFloatHeight;                      // 0xc8
	void* spLockData;                        // 0xd0
	unsigned int uiData;                     // 0xd8
	unsigned char ucTraversalFlags;          // 0xdc
	unsigned char pad_0dd[0x140 - 0xdd];

	static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
	static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, false); }
};

class PathingRequest : public BSPathingRequest
{
};

class PathingRequestRotate : public PathingRequest
{
public:
	PathingRequestRotate();
};

class IMovementSetGoal : public IMovementInterface
{
public:
	virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest>& arspRequest) = 0;
	static const BSFixedString TypeString;
};

class MovementControllerAI : public BSIntrusiveRefCounted
{
public:
	virtual ~MovementControllerAI();
	virtual void Unk01();
	virtual void Unk02();
	virtual IMovementInterface* QueryMovementInterface(const BSFixedString& arName);
};

class MovementControllerNPC : public MovementControllerAI
{
};

class Pathing
{
public:
	BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// game/forms/tesrace.h (RACE_DATA at 0x180)
class TESRace
{
public:
	unsigned char pad_000[0x1d4];
	float fAngleTolerance;   // 0x1d4 (Data.fAngleTolerance)
};

class Actor
{
public:
	virtual void vf_000(); virtual void vf_001(); virtual void vf_002(); virtual void vf_003();
	virtual void vf_004(); virtual void vf_005(); virtual void vf_006(); virtual void vf_007();
	virtual void vf_008(); virtual void vf_009(); virtual void vf_00A(); virtual void vf_00B();
	virtual void vf_00C(); virtual void vf_00D(); virtual void vf_00E(); virtual void vf_00F();
	virtual void vf_010(); virtual void vf_011(); virtual void vf_012(); virtual void vf_013();
	virtual void vf_014(); virtual void vf_015(); virtual void vf_016(); virtual void vf_017();
	virtual void vf_018(); virtual void vf_019(); virtual void vf_01A(); virtual void vf_01B();
	virtual void vf_01C(); virtual void vf_01D(); virtual void vf_01E(); virtual void vf_01F();
	virtual void vf_020(); virtual void vf_021(); virtual void vf_022(); virtual void vf_023();
	virtual void vf_024(); virtual void vf_025(); virtual void vf_026(); virtual void vf_027();
	virtual void vf_028(); virtual void vf_029(); virtual void vf_02A(); virtual void vf_02B();
	virtual void vf_02C(); virtual void vf_02D(); virtual void vf_02E(); virtual void vf_02F();
	virtual void vf_030(); virtual void vf_031(); virtual void vf_032(); virtual void vf_033();
	virtual void vf_034(); virtual void vf_035(); virtual void vf_036(); virtual void vf_037();
	virtual void vf_038(); virtual void vf_039(); virtual void vf_03A(); virtual void vf_03B();
	virtual void vf_03C(); virtual void vf_03D(); virtual void vf_03E(); virtual void vf_03F();
	virtual void vf_040(); virtual void vf_041(); virtual void vf_042(); virtual void vf_043();
	virtual void vf_044(); virtual void vf_045(); virtual void vf_046(); virtual void vf_047();
	virtual void vf_048(); virtual void vf_049(); virtual void vf_04A(); virtual void vf_04B();
	virtual void vf_04C(); virtual void vf_04D(); virtual void vf_04E(); virtual void vf_04F();
	virtual void vf_050(); virtual void vf_051(); virtual void vf_052(); virtual void vf_053();
	virtual void vf_054(); virtual void vf_055(); virtual void vf_056(); virtual void vf_057();
	virtual void vf_058(); virtual void vf_059(); virtual void vf_05A(); virtual void vf_05B();
	virtual void vf_05C(); virtual void vf_05D(); virtual void vf_05E(); virtual void vf_05F();
	virtual void vf_060(); virtual void vf_061(); virtual void vf_062(); virtual void vf_063();
	virtual void vf_064(); virtual void vf_065(); virtual void vf_066(); virtual void vf_067();
	virtual void vf_068(); virtual void vf_069(); virtual void vf_06A(); virtual void vf_06B();
	virtual void vf_06C(); virtual void vf_06D(); virtual void vf_06E(); virtual void vf_06F();
	virtual void vf_070(); virtual void vf_071(); virtual void vf_072(); virtual void vf_073();
	virtual void vf_074(); virtual void vf_075(); virtual void vf_076(); virtual void vf_077();
	virtual void vf_078(); virtual void vf_079(); virtual void vf_07A(); virtual void vf_07B();
	virtual void vf_07C(); virtual void vf_07D(); virtual void vf_07E(); virtual void vf_07F();
	virtual void vf_080(); virtual void vf_081(); virtual void vf_082(); virtual void vf_083();
	virtual void vf_084(); virtual void vf_085(); virtual void vf_086(); virtual void vf_087();
	virtual void vf_088(); virtual void vf_089(); virtual void vf_08A(); virtual void vf_08B();
	virtual void vf_08C(); virtual void vf_08D(); virtual void vf_08E(); virtual void vf_08F();
	virtual void vf_090();
	virtual TESRace* GetVisualsRace();   // slot 145 (+0x488)
	virtual void vf_092(); virtual void vf_093(); virtual void vf_094(); virtual void vf_095();
	virtual void vf_096(); virtual void vf_097(); virtual void vf_098(); virtual void vf_099();
	virtual void vf_09A(); virtual void vf_09B(); virtual void vf_09C(); virtual void vf_09D();
	virtual void vf_09E(); virtual void vf_09F(); virtual void vf_0A0(); virtual void vf_0A1();
	virtual void vf_0A2(); virtual void vf_0A3(); virtual void vf_0A4(); virtual void vf_0A5();
	virtual void vf_0A6(); virtual void vf_0A7(); virtual void vf_0A8(); virtual void vf_0A9();
	virtual void vf_0AA(); virtual void vf_0AB(); virtual void vf_0AC(); virtual void vf_0AD();
	virtual void vf_0AE(); virtual void vf_0AF(); virtual void vf_0B0(); virtual void vf_0B1();
	virtual void vf_0B2(); virtual void vf_0B3(); virtual void vf_0B4(); virtual void vf_0B5();
	virtual void vf_0B6(); virtual void vf_0B7(); virtual void vf_0B8(); virtual void vf_0B9();
	virtual void vf_0BA(); virtual void vf_0BB(); virtual void vf_0BC(); virtual void vf_0BD();
	virtual void vf_0BE(); virtual void vf_0BF(); virtual void vf_0C0(); virtual void vf_0C1();
	virtual void vf_0C2(); virtual void vf_0C3(); virtual void vf_0C4(); virtual void vf_0C5();
	virtual void vf_0C6();
	virtual float GetHeading() const;   // slot 199 (+0x638)
	unsigned char pad_008[0xc8];
	NiPoint3 Pos;                       // 0xd0
	unsigned char pad_0dc[0x130 - 0xdc];
	unsigned int nMoveMode : 14;        // 0x130 (ActorState)
	unsigned int nFlyState : 3;
	bool IsFlying() const
	{
		unsigned int uiFlyState = nFlyState;
		return uiFlyState != 0 && uiFlyState != 5;
	}
	unsigned char GetTraversalFlags() const;
	const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

class ActorMover
{
public:
	virtual ~ActorMover();
	bool RequestRotateActor(NiPoint3 aTargetPoint, float afAngleTolerance);
	Actor* pActor;   // 0x8
};

extern "C" const float DAT_143797eac;          // DEG_TO_RAD (PC_PDB_2019, ActorMover.obj)
extern "C" float DAT_14371c308;                // default rotate tolerance (5.0)
extern "C" Pathing* DAT_1458cd038;             // Pathing::pinstanceS (PC_PDB_2019)

bool ActorMover::RequestRotateActor(NiPoint3 aTargetPoint, float afAngleTolerance)
{
	bool bRetVal = false;
	if (afAngleTolerance == FLT_MIN)
		afAngleTolerance = pActor->GetVisualsRace() ? DAT_143797eac * pActor->GetVisualsRace()->fAngleTolerance : DAT_14371c308;

	NiPoint3 deltaToTarget;
	deltaToTarget = aTargetPoint - pActor->Pos;
	if (deltaToTarget.x != 0.0f || deltaToTarget.y != 0.0f)
	{
		float fDelta = pActor->GetHeading() - deltaToTarget.GetZAngleFromVector();
		if (fDelta > 3.14159274f)
			fDelta = fmodf(fDelta - -3.14159274f, 6.28318548f) - 3.14159274f;
		else if (fDelta < -3.14159274f)
			fDelta = fmodf(fDelta - -3.14159274f, 6.28318548f) + 3.14159274f;

		if (fabsf(fDelta) > afAngleTolerance)
		{
			AllocationTagScope tagScope(0x4a);
			BSTSmartPointer<PathingRequestRotate> spRequest(new PathingRequestRotate);
			spRequest->ucTraversalFlags = pActor->GetTraversalFlags();
			BSPathingLocation actorPathingLocation = DAT_1458cd038->MakePathingLocation(pActor);
			spRequest->Start.SetLocation(actorPathingLocation);
			spRequest->Goal.SetTargetLocation(actorPathingLocation);

			BSPathingFaceTarget faceTarget = { pActor->IsFlying() ? BSPathingFaceTarget::FACE_TARGET_POINT_HEADING : BSPathingFaceTarget::FACE_TARGET_POINT, aTargetPoint, 0.0f, afAngleTolerance, afAngleTolerance };
			spRequest->Goal.SetFaceTarget(faceTarget);

			BSTSmartPointer<MovementControllerNPC> spController(pActor->QMovementControllerNPC());
			if (spController)
			{
				IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(spController->QueryMovementInterface(IMovementSetGoal::TypeString));
				if (pSetGoal)
					pSetGoal->SetGoal(spRequest);
			}
			bRetVal = true;
		}
	}
	return bRetVal;
}
}   // namespace f4m_140f1ff70
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
