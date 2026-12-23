// src/f4staging/f4blk_1407a0000_1_f4_mbstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x1407a1d90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1407a1d90 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3& a, const NiPoint3& b) { NiPoint3 r; r.z = a.z - b.z; r.y = a.y - b.y; r.x = a.x - b.x; return r; }
class TESObjectREFR;
class Actor;
class HandleManager;
class BSNavmeshInfo;
class BSPathingAvoidNode;

// A position on the navmesh.
class BSPathingLocation
{
public:
	NiPoint3 Location;                 // 00
	const BSNavmeshInfo* pNavMesh;     // 10
	const void* pNavMeshes;            // 18
	void* spCell;                      // 20
	unsigned short usTriangle;         // 28
	unsigned char uiFlags;             // 2A
	unsigned char uiClientData;        // 2B

	NiPoint3 GetPosition() const { return Location; }
	const NiPoint3& QPosition() const { return Location; }
};

class BSPathingGoal
{
public:
	float fTargetAngle;                // 00
	char pad04[0x8];
	float fTargetAngleTolerance;       // 0C
	BSPathingLocation Location;        // 10
};

class PathingRequestFlyLand
{
public:
	char pad000[0x48];
	BSPathingGoal Goal;                // 048
	char pad088[0xEC];
	float fSearchRadius;               // 174
	float fSphereRadius;               // 178
	unsigned short usMaxSearchAttempts;   // 17C
	bool bSetGoalAngle;                // 17E
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pPtr; }

	T* pPtr;   // 00
};

template <class T, class Manager>
class BSPointerHandleManagerInterface;

template <class Interface>
class BSPointerHandleSmartPointer
{
public:
	void* pPtr;   // 00
};

// A handle to a reference.
template <class T>
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

	unsigned int uiHandle;   // 00
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	~BSTArray() { Clear(); }

	void Clear()
	{
		if (data)
		{
			Deallocate();
			size = 0;
		}
	}
	T* begin()
	{
		if (!size)
			return 0;
		return static_cast<T*>(data);
	}
	T* end()
	{
		if (!size)
			return 0;
		return static_cast<T*>(data) + size;
	}
};

// The navmesh nodes a search keeps away from, shared by reference count.
class BSPathingAvoidNodeArray : public BSTArray<BSPathingAvoidNode>
{
public:
	BSPathingAvoidNodeArray() : uiRefCount(0) {}
	~BSPathingAvoidNodeArray() { Clear(); }

	unsigned int uiRefCount;   // 18
};

class NavMeshSearchFitSphere
{
public:
	NavMeshSearchFitSphere();
	virtual ~NavMeshSearchFitSphere();

	bool FindClosestLocationForSphere(BSPathingLocation& arStart, float afSearchRadius, float afSphereRadius,
	                                  BSPathingLocation& arResult, BSPathingAvoidNodeArray* apAvoidNodes, unsigned char aucCheckHeight,
	                                  bool abIgnoreDoors);

	char pad008[0x1A8];
};

class ProcessLists
{
public:
	char pad00[0x40];
	BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;   // 40
};

namespace MovementUtils
{
	float ComputeHeadingFromVector(const NiPoint3& arVector);
}

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefPointer;

// The captures of the lambda that adds each high actor near the landing to the nodes to avoid.
struct AvoidActorClosure
{
	const RefPointer* pRef;
	BSPathingAvoidNodeArray* pAvoidNodes;
};

// That lambda's body, which the game compiled as its own function.
int FUN_1407a1c40(const AvoidActorClosure* apClosure, BSPointerHandle<Actor> aHandle);

// Q14: the process lists, a global without a name in the symbol map
extern ProcessLists* DAT_1458cee98;

class PathBuilderFlight
{
public:
	static bool FindNavMeshLandingLocation(const BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount>& arspRequest,
	                                       const RefPointer& arspRef, float aActorRadius, BSPathingLocation& arLandingLoc);
};

// src: PC_PDB_2019 0x1407a1d90
// Searches the navmesh for room to land, shrinking the sphere on each attempt and keeping clear of the high actors;
// when it finds a spot and the request asks for it, turns the goal to face from the landing spot to the goal.
bool PathBuilderFlight::FindNavMeshLandingLocation(
	const BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount>& arspRequest, const RefPointer& arspRef,
	float aActorRadius, BSPathingLocation& arLandingLoc)
{
	bool bFound = false;
	BSPathingAvoidNodeArray avoidNodeA;
	const float fSphereRadius = arspRequest->fSphereRadius;

	{
		AvoidActorClosure kAvoid = {&arspRef, &avoidNodeA};
		BSTArray<BSPointerHandle<Actor> >& rActors = DAT_1458cee98->HighActorHandleArray;
		for (BSPointerHandle<Actor>* pIter = rActors.begin(), *pEnd = rActors.end(); pIter != pEnd; ++pIter)
			if (FUN_1407a1c40(&kAvoid, *pIter) != 1)
				break;
	}

	for (unsigned short i = 0; i < arspRequest->usMaxSearchAttempts; ++i)
	{
		if (bFound)
			break;
		const unsigned short usAttempts = arspRequest->usMaxSearchAttempts;
		NavMeshSearchFitSphere searchFitSphere;
		bFound = searchFitSphere.FindClosestLocationForSphere(
			arspRequest->Goal.Location, arspRequest->fSearchRadius,
			(1.0f - (float)i / (float)(usAttempts - 1)) * fSphereRadius, arLandingLoc, &avoidNodeA,
			true, false);
	}

	if (bFound)
	{
		PathingRequestFlyLand* pRequest = arspRequest.pPtr;
		if (pRequest->bSetGoalAngle)
		{
			NiPoint3 kDir;
			kDir = pRequest->Goal.Location.Location - arLandingLoc.Location;
			float fHeading = MovementUtils::ComputeHeadingFromVector(kDir);
			pRequest->Goal.Location.uiClientData &= ~8;
			pRequest->Goal.Location.uiClientData |= 4;
			pRequest->Goal.fTargetAngle = fHeading;
			pRequest->Goal.fTargetAngleTolerance = 0.0f;
		}
	}
	return bFound;
}
}   // namespace f4m_1407a1d90
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
