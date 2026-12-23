// src/f4staging/f4blk_1424f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1424f58f0
namespace f4m_1424f58f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMovementPlayIdleResult, vtable slot 0 is its scalar deleting destructor)
class IMovementPlayIdleResult
{
public:
	virtual ~IMovementPlayIdleResult() {}

	void* FUN_1424f58f0(unsigned int flags);
};

void* IMovementPlayIdleResult::FUN_1424f58f0(unsigned int flags)
{
	this->IMovementPlayIdleResult::~IMovementPlayIdleResult();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f58f0

// @f4 0x1424f5940
namespace f4m_1424f5940 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISelectIdleFilter, vtable slot 0 is its scalar deleting destructor)
class ISelectIdleFilter
{
public:
	virtual ~ISelectIdleFilter() {}

	void* FUN_1424f5940(unsigned int flags);
};

void* ISelectIdleFilter::FUN_1424f5940(unsigned int flags)
{
	this->ISelectIdleFilter::~ISelectIdleFilter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f5940

// @f4 0x1424f5990
namespace f4m_1424f5990 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISelectIdleFilter, vtable slot 0 is its scalar deleting destructor)
class ISelectIdleFilter
{
public:
	virtual ~ISelectIdleFilter() {}

	void* FUN_1424f5990(unsigned int flags);
};

void* ISelectIdleFilter::FUN_1424f5990(unsigned int flags)
{
	this->ISelectIdleFilter::~ISelectIdleFilter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f5990

// @f4 0x1424f59e0
namespace f4m_1424f59e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ISelectIdleFilter, vtable slot 0 is its scalar deleting destructor)
class ISelectIdleFilter
{
public:
	virtual ~ISelectIdleFilter() {}

	void* FUN_1424f59e0(unsigned int flags);
};

void* ISelectIdleFilter::FUN_1424f59e0(unsigned int flags)
{
	this->ISelectIdleFilter::~ISelectIdleFilter();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f59e0

// @f4 0x1424f5a30
namespace f4m_1424f5a30 {
struct Page
{
    unsigned char data[0x1c00];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}
    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1c00 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_1424f5a30() const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_1424f5a30() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1424f5a30

// @f4 0x1424f5aa0
namespace f4m_1424f5aa0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float nx, float ny, float nz) : x(nx), y(ny), z(nz) {}
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  __m128 vector() const { return _mm_load_ps(&x); }
  void set(__m128 value) { _mm_store_ps(&x, value); }
};
extern const NiPoint3 DAT_145c08da0;
extern const float DAT_142c8951c;
extern __declspec(align(16)) const float DAT_142c4a520[4];
extern const __m128 DAT_142c5af30, DAT_142c5aed0;

struct IdleMovementData {
  NiPoint3A Translation, Rotation;
};
struct IdleResultMovementData {
  IdleMovementData MovementData;
};
class MovementCorrection;

extern void FUN_14018a1b0(float *pSin, float *pCos, float Value);
extern float FUN_1424e9fa0(const NiPoint3 &aVector);
extern void FUN_142536f60(MovementCorrection *self,
                          const IdleResultMovementData &arAnimData,
                          const NiPoint3 &arTranslation,
                          const NiPoint3 &arRotation);

struct RotationZ {
  __m128 r[3];
  RotationZ(float Angle) {
    float fSinAngle, fCosAngle;
    FUN_14018a1b0(&fSinAngle, &fCosAngle, Angle);
    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, 0xe1);
    r[1] = _mm_mul_ps(vCos, DAT_142c5af30);
    r[2] = DAT_142c5aed0;
  }
  __m128 TransformNormal(__m128 V) const {
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(V, V, 0), r[0]),
                                 _mm_mul_ps(_mm_shuffle_ps(V, V, 0x55), r[1])),
                      _mm_mul_ps(_mm_shuffle_ps(V, V, 0xaa), r[2]));
  }
};

static inline __m128 Length3(__m128 v) {
  __m128 sq = _mm_mul_ps(v, v);
  __m128 rest = _mm_shuffle_ps(sq, sq, 0x66);
  sq = _mm_add_ss(sq, rest);
  rest = _mm_shuffle_ps(rest, rest, 0x55);
  sq = _mm_add_ss(sq, rest);
  sq = _mm_shuffle_ps(sq, sq, 0);
  __m128 len = _mm_sqrt_ps(sq);
  return _mm_and_ps(_mm_cmpneq_ps(_mm_load_ps(DAT_142c4a520), len), len);
}

class IMovementQueryPathFollowing {
public:
  virtual void vf00();
  virtual void vf08();
  virtual void vf10();
  virtual void vf18();
  virtual void vf20();
  virtual void vf28();
  virtual void vf30();
  virtual void vf38();
  virtual void vf40();
  virtual void vf48();
  virtual void vf50();
  virtual void vf58();
  virtual void vf60();
  virtual void vf68();
  virtual bool GetPathPointAtDistance(float afDistance, NiPoint3 &arPoint,
                                      NiPoint3 &arTangent,
                                      const float &afStartHeading) const;
};

namespace MovementSelectIdleUtils {
class PathEventIdleSelector {
public:
  void *vtable;
  IMovementQueryPathFollowing *pPathFollowing;
  NiPoint3A StartLocation;
  float pad20[2];
  float fStartHeading;
  float pad2c[1];
};
class PathStartIdleSelector : public PathEventIdleSelector {
public:
  float fTargetSpeed;
  float fDistanceToGoal;
  float pad38[2];
  bool BuildCorrectionData(const IdleResultMovementData &arResultData,
                           MovementCorrection &arOutCorrection);
};

// src: PC_PDB_2019 0x1424f5aa0
bool PathStartIdleSelector::BuildCorrectionData(
    const IdleResultMovementData &arResultData,
    MovementCorrection &arOutCorrection) {
  __m128 translation = arResultData.MovementData.Translation.vector();
  float fLength = _mm_cvtss_f32(Length3(translation));
  bool bResult = false;
  if (!(fLength > fDistanceToGoal)) {
    RotationZ rot(-fStartHeading);
    NiPoint3A tangentAtPoint;
    NiPoint3A closestPointOnPath;
    tangentAtPoint.set(
        _mm_add_ps(rot.TransformNormal(translation), StartLocation.vector()));
    bResult = pPathFollowing->GetPathPointAtDistance(
        fLength, closestPointOnPath, tangentAtPoint, -1.0f);
    if (bResult) {
      float fHeading = fStartHeading;
      if (tangentAtPoint.y * tangentAtPoint.y +
              tangentAtPoint.x * tangentAtPoint.x >
          DAT_142c8951c)
        fHeading = FUN_1424e9fa0(tangentAtPoint);
      FUN_142536f60(&arOutCorrection, arResultData, DAT_145c08da0,
                    NiPoint3(0, 0,
                             fHeading - fStartHeading -
                                 arResultData.MovementData.Rotation.z));
    }
  }
  return bResult;
}
} // namespace MovementSelectIdleUtils
}   // namespace f4m_1424f5aa0

// @f4 0x1424f5c60
namespace f4m_1424f5c60 {
// src: RTTI and the aligned movement vectors
class NiPoint3A
{
public:
    union
    {
        NiPoint3 point;
        __m128 vector;
    };
};

// src: PC_PDB_2019 and movement data usage
struct CurrentMovementData
{
    NiPoint3A velocity;
    NiPoint3A angularVelocity;
};

struct DesiredMovementData
{
    NiPoint3A worldVelocity;
    NiPoint3A rotationDelta;
    NiPoint3A localVelocity;
    NiPoint3A angularVelocity;
};

class IMovementSelectIdle
{
public:
    // src: PC_PDB_2019 type and path-start selection
    enum MOVEMENT_IDLE_TYPE
    {
        kPathStart
    };
};

// src: PC_PDB_2019, fields used by path-start selection
struct IdleSelectionMovementData
{
    IMovementSelectIdle::MOVEMENT_IDLE_TYPE eType;
    CurrentMovementData CurrentMovement;
    DesiredMovementData DesiredMovement;
};

// src: PC_PDB_2019 overrides and movement state queries
struct IMovementState
{
    virtual ~IMovementState();
    virtual void UnidentifiedQuery1() const = 0;
    virtual void UnidentifiedQuery2() const = 0;
    virtual void UnidentifiedQuery3() const = 0;
    virtual void UnidentifiedQuery4() const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual void UnidentifiedQuery6() const = 0;
    virtual void UnidentifiedQuery7() const = 0;
    virtual void DoGetRotationSpeed(NiPoint3& rotationSpeed) const = 0;
    virtual void DoGetMovementRotation(NiPoint3& rotation) const = 0;
};

// src: PC_PDB_2019 override for the closest-point query
class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual void UnidentifiedQuery1() const = 0;
    virtual void UnidentifiedQuery2() const = 0;
    virtual void UnidentifiedQuery3() const = 0;
    virtual void UnidentifiedQuery4() const = 0;
    virtual void UnidentifiedQuery5() const = 0;
    virtual void UnidentifiedQuery6() const = 0;
    virtual void UnidentifiedQuery7() const = 0;
    virtual void UnidentifiedQuery8() const = 0;
    virtual void UnidentifiedQuery9() const = 0;
    virtual void UnidentifiedQuery10() const = 0;
    virtual void UnidentifiedQuery11() const = 0;
    virtual void UnidentifiedQuery12() const = 0;
    virtual void UnidentifiedQuery13() const = 0;
    virtual void UnidentifiedQuery14() const = 0;
    virtual void UnidentifiedQuery15() const = 0;
    virtual bool FindClosestPointOnPath(const NiPoint3A& location, float& pathParameter,
        NiPoint3A& closestPoint, NiPoint3A& tangent) const = 0;
};

namespace MovementUtils
{
    // src: PC_PDB_2019
    void ComputeDirectionFromEulerAngles(const NiPoint3& angles, NiPoint3& direction);
    float ComputeHeadingFromVector(const NiPoint3& direction);
}

namespace MovementSelectIdleUtils
{
    // src: PC_PDB_2019 base type, fields inferred from the path queries
    struct PathEventIdleSelector
    {
        const IMovementState* pMovementState;
        const IMovementQueryPathFollowing* pPath;
        NiPoint3A pathStart;
        float fStartSpeed;
        float fCurrentSpeed;
        float fCurrentHeading;
        float fMinimumSpeed;
    };

    // src: PC_PDB_2019
    struct PathStartIdleSelector : PathEventIdleSelector
    {
        float fTargetSpeed;
        float fDistanceToGoal;

        bool BuildSelectionData(IdleSelectionMovementData& arRetData);
    };
}

// src: components of the default movement vector
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

// src: PC_PDB_2019 0x1424f5c60
bool MovementSelectIdleUtils::PathStartIdleSelector::BuildSelectionData(IdleSelectionMovementData& arRetData)
{
    arRetData.eType = IMovementSelectIdle::kPathStart;

    NiPoint3A movRot;
    pMovementState->DoGetMovementRotation(movRot.point);
    MovementUtils::ComputeDirectionFromEulerAngles(movRot.point, arRetData.CurrentMovement.velocity.point);
    const float speed = pMovementState->DoGetMovementSpeed();
    float* const velocity = arRetData.CurrentMovement.velocity.vector.m128_f32;
    _mm_store_ps(velocity, _mm_mul_ps(_mm_load_ps(velocity), _mm_set1_ps(speed)));
    pMovementState->DoGetRotationSpeed(arRetData.CurrentMovement.angularVelocity.point);

    arRetData.DesiredMovement.localVelocity.point.x = 0.0f;
    arRetData.DesiredMovement.localVelocity.point.y = fTargetSpeed;
    arRetData.DesiredMovement.localVelocity.point.z = 0.0f;
    arRetData.DesiredMovement.angularVelocity.point.x = DAT_145c08da0;
    arRetData.DesiredMovement.angularVelocity.point.y = DAT_145c08da4;
    arRetData.DesiredMovement.angularVelocity.point.z = DAT_145c08da8;
    arRetData.DesiredMovement.worldVelocity.point.x = DAT_145c08da0;
    arRetData.DesiredMovement.worldVelocity.point.y = DAT_145c08da4;
    arRetData.DesiredMovement.worldVelocity.point.z = DAT_145c08da8;

    NiPoint3A tangent;
    NiPoint3A ignorePoint3;
    float pathParameter = 0.0f;
    if (pPath->FindClosestPointOnPath(pathStart, pathParameter, ignorePoint3, tangent))
    {
        float heading = MovementUtils::ComputeHeadingFromVector(tangent.point);
        arRetData.DesiredMovement.rotationDelta.point.x = 0.0f;
        arRetData.DesiredMovement.rotationDelta.point.y = 0.0f;
        arRetData.DesiredMovement.rotationDelta.point.z = heading;
        arRetData.DesiredMovement.rotationDelta.point.z -= fCurrentHeading;
    }
    else
    {
        arRetData.DesiredMovement.rotationDelta.point.x = DAT_145c08da0;
        arRetData.DesiredMovement.rotationDelta.point.y = DAT_145c08da4;
        arRetData.DesiredMovement.rotationDelta.point.z = DAT_145c08da8;
    }
    return true;
}
}   // namespace f4m_1424f5c60

// @f4 0x1424f5df0
namespace f4m_1424f5df0 {
class NiPoint3;
class NiPoint3A;

class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool IsFinished() const = 0;
    virtual void ReservedPathQuery2() const = 0;
    virtual void ReservedPathQuery3() const = 0;
    virtual void ReservedPathQuery4() const = 0;
    virtual bool IsMoving() const = 0;
    virtual void ReservedPathQuery6() const = 0;
    virtual void ReservedPathQuery7() const = 0;
    virtual bool GetCurrentGoalAndRadius(NiPoint3& point, float& radius) const = 0;
    virtual void ReservedPathQuery9() const = 0;
    virtual bool HasCurrentGoalAngle() const;
    virtual bool CalculateAnticipatedLocation(float distance, NiPoint3& point) const;
    virtual bool CalculateAnticipatedLocationAndDirection(float distance, NiPoint3& point, NiPoint3& direction) const;
    virtual void ReservedPathQuery13() const;
    virtual bool FindPointOnPath(float distance, NiPoint3A& point, NiPoint3A& tangent, float& distanceAlongPath) const;

    bool FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent) const;
};

// src: PC_PDB_2019 0x1424f5df0
bool IMovementQueryPathFollowing::FindPointOnPath(float afDistance, NiPoint3A& arRetPoint, NiPoint3A& arRetTangent) const
{
    float unusedParameter = -1.0f;
    return FindPointOnPath(afDistance, arRetPoint, arRetTangent, unusedParameter);
}
}   // namespace f4m_1424f5df0

// @f4 0x1424f5e30
namespace f4m_1424f5e30 {
class ISelectIdleFilter;

bool FUN_1424f5e30(const ISelectIdleFilter*)
{
    return true;
}
}   // namespace f4m_1424f5e30

// @f4 0x1424f5e40
namespace f4m_1424f5e40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
    uint8_t unk25;
};

unsigned int FUN_1424f5e40(UnkObject* self) {
    return self->unk25;
}
}   // namespace f4m_1424f5e40

// @f4 0x1424f5e50
namespace f4m_1424f5e50 {
struct Page
{
    unsigned char data[0x1c00];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}
    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1c00 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_1424f5e50() const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_1424f5e50() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1424f5e50

// @f4 0x1424f5f30
namespace f4m_1424f5f30 {
// src: RTTI (MovementMessageFreezeDirection derives from MovementMessage; the word at +08 is a reference count)
struct BSIntrusiveRefCounted
{
    uint32_t refCount;   // 08

    BSIntrusiveRefCounted() : refCount(0) {}
};

// src: RTTI
class MovementMessage : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementMessage();
};

// src: RTTI
class MovementMessageFreezeDirection : public MovementMessage
{
public:
    MovementMessageFreezeDirection(uint32_t direction, float duration);

    uint32_t direction;   // 10
    float duration;       // 14
};

MovementMessageFreezeDirection::MovementMessageFreezeDirection(uint32_t direction, float duration)
    : direction(direction), duration(duration)
{
}
}   // namespace f4m_1424f5f30

// @f4 0x1424f5f60
namespace f4m_1424f5f60 {
struct DispatchObject1424f5f60 { const void* dispatch; };
extern const char DAT_14302f468[];
void FUN_1425540c0(DispatchObject1424f5f60* self);

void FUN_1424f5f60(DispatchObject1424f5f60* self)
{
    self->dispatch = DAT_14302f468;
    FUN_1425540c0(self);
}
}   // namespace f4m_1424f5f60

// @f4 0x1424f5f80
namespace f4m_1424f5f80 {
extern int DAT_146594720;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1424f5f80()
{
    if (DAT_146594720 == 0)
    {
        FUN_141b10470(&DAT_146594720, "MovementMessageFreezeDirection", 0, 0);
    }
    return DAT_146594720;
}
}   // namespace f4m_1424f5f80

// @f4 0x1424f5fc0
namespace f4m_1424f5fc0 {
extern int DAT_146594720;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1424f5fc0()
{
    if (DAT_146594720 == 0)
    {
        FUN_141b10470(&DAT_146594720, "MovementMessageFreezeDirection", 0, 0);
    }
    return DAT_146594720;
}
}   // namespace f4m_1424f5fc0
