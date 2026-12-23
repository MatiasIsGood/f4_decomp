// src/f4staging/f4blk_1424f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "BSFixedString.h"

// @f4 0x1424f4290
namespace f4m_1424f4290 {
extern const float DAT_142c48d68;
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);
extern const __m128 DAT_142c4a520;
template <unsigned i> static inline __m128 sum3(__m128 p) {
  __m128 rest = _mm_shuffle_ps(p, p, i);
  p = _mm_add_ss(p, rest);
  rest = _mm_shuffle_ps(rest, rest, 85);
  __m128 sum = _mm_add_ss(p, rest);
  return _mm_shuffle_ps(sum, sum, 0);
}
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  __forceinline void Normalize() {
    __m128 v = vector();
    __m128 len = _mm_sqrt_ps(sum3<0x99>(_mm_mul_ps(v, v)));
    set(_mm_and_ps(
        _mm_and_ps(_mm_div_ps(v, len), _mm_cmpneq_ps(len, _mm_setzero_ps())),
        _mm_cmpneq_ps(len, DAT_142c4a520)));
  }
  __m128 vector() const { return _mm_load_ps(&x); }
  void set(__m128 value) { _mm_store_ps(&x, value); }
};

struct CurrentMovementData {
  NiPoint3A MovementSpeed, RotationSpeed;
};
struct DesiredMovementData {
  NiPoint3A Position, Orientation, MovementSpeed, RotationSpeed;
};
struct IdleSelectionMovementData {
  int eType;
  CurrentMovementData CurrentMovement;
  DesiredMovementData DesiredMovement;
  float Speeds[28];
  bool bRequestQuickTurn;
};
struct IdleMovementData {
  NiPoint3A Translation, Rotation, StartVelocity, EndVelocity, StartRotSpeed,
      EndRotSpeed, AverageRotSpeed;
  NiPoint3A TranslationUntilAllowRotation, VelocityAtAllowRotation,
      RotSpeedAtAllowRotation;
  float fDuration, fTweenStart, fTweenEnd, fRotationTweenStart,
      fRotationTweenEnd, SyncAnimTimes[4];
  bool bUsesAllowRotation;
  IdleMovementData() throw();
};
struct IdleResultMovementData {
  IdleMovementData MovementData;
  BSFixedString DynamicAnimationFilename;
  unsigned IdleFormID;
  IdleResultMovementData() throw() {
    FUN_141b41ca0(&DynamicAnimationFilename);
    IdleFormID = 0;
  }
  ~IdleResultMovementData() throw() {
    FUN_141b41e60(&DynamicAnimationFilename);
  }
};
class NiMatrix3 {
public:
  __m128 columns[3];
  __m128 rotate(__m128 a) const {
    return _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(a, a, 0), columns[0]),
                   _mm_mul_ps(_mm_shuffle_ps(a, a, 85), columns[1])),
        _mm_mul_ps(_mm_shuffle_ps(a, a, 170), columns[2]));
  }
};
struct IMovementState {
  void GetCCRotation(NiMatrix3 &) const;
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const = 0;
  virtual void DoGetPathingLocation(void *) const = 0;
  virtual void DoGetLocation(NiPoint3 &) const = 0;
};

class IMovementQueryPathFollowing {};
class MovementCorrection {
public:
  int eCorrectionType;
  NiPoint3 Parameters[10];
  float fCorrectionStartTime, fCorrectionEndTime, fStartRotateTime,
      fEndRotateTime, fTotalTime;
  void SetupCorrectionFixedDelta(const IdleResultMovementData &,
                                 const NiPoint3 &, const NiPoint3 &);
  MovementCorrection();
  ~MovementCorrection();
};
extern const __m128 DAT_142c4a520;
class IMovementPlayIdleResult;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
  T *ptr;
};
typedef BSTSmartPointer<IMovementPlayIdleResult,
                        BSTSmartPointerIntrusiveRefCount>
    IdleResultPtr;
struct MovementDefaults {
  void *arbitrators[5];
  IdleResultPtr idle;
};
extern MovementDefaults *DAT_146593dc0;

namespace MovementUtils {
void WrapEulerAngleVector(NiPoint3A &);
void ComputeRotationFromEulerAngles(float, float, float, NiMatrix3 &);
} // namespace MovementUtils

static inline __m128 magnitude(__m128 v) {
  __m128 len = _mm_sqrt_ps(sum3<0x66>(_mm_mul_ps(v, v)));
  return _mm_and_ps(len, _mm_cmpneq_ps(len, DAT_142c4a520));
}

template <unsigned int Align> struct BSTObjectArenaScrapAlignAlloc;
template <class T, class Allocator, unsigned Count> class BSTObjectArena;
typedef BSTObjectArena<IdleResultMovementData,
                       BSTObjectArenaScrapAlignAlloc<16>, 32>
    IdleResultArena;
struct ISelectIdleFilter {
public:
  virtual ~ISelectIdleFilter() {}
  virtual const IdleResultMovementData *operator()(const IdleResultArena &) = 0;
};
class IMovementSelectIdle {
public:
  virtual ~IMovementSelectIdle();
  virtual bool SelectIdle(const IdleSelectionMovementData &,
                          ISelectIdleFilter &, IdleResultMovementData &);
  enum MOVEMENT_IDLE_TYPE;
  virtual bool RetrieveIdleData(unsigned, const BSFixedString &,
                                const MOVEMENT_IDLE_TYPE &,
                                IdleMovementData &) const;
  virtual void PlayIdle(unsigned, const BSFixedString &,
                        const MovementCorrection &, const IdleResultPtr &);
};
namespace MovementSelectIdleUtils {
class SelectClosestIdleToMovementSelectionData : public ISelectIdleFilter {
public:
  const IdleSelectionMovementData &rIdleSelectionMovementDataC;
  const IMovementState &rStateC;
  const IMovementQueryPathFollowing *pPathFollowingInterfaceC;
  const float fDistanceToGoalC;
  const bool bCheckFinalHeadingC, bCheckFinalMovementRotationC;
  SelectClosestIdleToMovementSelectionData(
      const IdleSelectionMovementData &data, const IMovementState &state)
      : rIdleSelectionMovementDataC(data), rStateC(state),
        pPathFollowingInterfaceC(0), fDistanceToGoalC(DAT_142c48d68),
        bCheckFinalHeadingC(false), bCheckFinalMovementRotationC(false) {}
  virtual const IdleResultMovementData *operator()(const IdleResultArena &);
};
// src: PC_PDB_2019 0x1424f4290
bool PickAndPlayLargeDeltaWithoutPathIdle(
    const IMovementState &arState, IMovementSelectIdle &arSelectIdleInterface,
    const IdleSelectionMovementData &arMovementData) throw() {
  IdleResultMovementData resultData;
  SelectClosestIdleToMovementSelectionData filter(arMovementData, arState);
  bool picked = false;
  if (arSelectIdleInterface.SelectIdle(arMovementData, filter, resultData)) {
    NiMatrix3 actorCCRot;
    arState.GetCCRotation(actorCCRot);
    NiPoint3A idleEndLoc;
    arState.DoGetLocation(idleEndLoc);
    const IdleMovementData &motion = resultData.MovementData;
    idleEndLoc.set(_mm_add_ps(actorCCRot.rotate(motion.Translation.vector()),
                              idleEndLoc.vector()));
    NiPoint3A orientationAngleCorrection;
    orientationAngleCorrection.set(
        _mm_sub_ps(arMovementData.DesiredMovement.Orientation.vector(),
                   motion.Rotation.vector()));
    MovementUtils::WrapEulerAngleVector(orientationAngleCorrection);
    orientationAngleCorrection.y = 0;
    NiMatrix3 desiredOrientationChange;
    MovementUtils::ComputeRotationFromEulerAngles(
        motion.Rotation.z, motion.Rotation.x, motion.Rotation.y,
        desiredOrientationChange);
    NiPoint3A desiredDirection;
    desiredDirection.set(desiredOrientationChange.rotate(
        arMovementData.DesiredMovement.MovementSpeed.vector()));
    desiredDirection.Normalize();
    float distance = _mm_cvtss_f32(magnitude(motion.Translation.vector()));
    desiredDirection.set(
        _mm_mul_ps(desiredDirection.vector(), _mm_set1_ps(distance)));
    MovementCorrection correction;
    NiPoint3A translation;
    translation.set(actorCCRot.rotate(
        _mm_sub_ps(desiredDirection.vector(), motion.Translation.vector())));
    correction.SetupCorrectionFixedDelta(resultData, translation,
                                         orientationAngleCorrection);
    arSelectIdleInterface.PlayIdle(resultData.IdleFormID,
                                   resultData.DynamicAnimationFilename,
                                   correction, DAT_146593dc0->idle);
    picked = true;
  }
  return picked;
}
} // namespace MovementSelectIdleUtils
}   // namespace f4m_1424f4290

// @f4 0x1424f4530
namespace f4m_1424f4530 {
struct Stream_1424f4530 {
    virtual void Write(void* value);
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void WriteValue(uint32_t value);
};

// Writes the object's member at +0xD0 (the stream's first virtual function) and its 32-bit value at +0xD8.
void FUN_1424f4530(char* object, Stream_1424f4530* stream)
{
    stream->Write(object + 0xD0);
    stream->WriteValue(*reinterpret_cast<uint32_t*>(object + 0xD8));
}
}   // namespace f4m_1424f4530

// @f4 0x1424f4570
namespace f4m_1424f4570 {
struct Stream_1424f4570 {
    virtual void Read(void* value);
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void ReadValue(void* value);
};

// Reads the object's member at +0xD0 (the stream's first virtual function) and its value at +0xD8 (the fifth).
void FUN_1424f4570(char* object, Stream_1424f4570* stream)
{
    stream->Read(object + 0xD0);
    stream->ReadValue(object + 0xD8);
}
}   // namespace f4m_1424f4570

// @f4 0x1424f4610
namespace f4m_1424f4610 {
struct Source_1424f4610 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void ReadFirst(void* target);
    virtual void ReadSecond(void* target);
};

// Binds the reader to its source and context, then fills the parts at +0x10 and +0x20 from the source; returns the
// reader.
void** FUN_1424f4610(void** reader, Source_1424f4610* source, void* context)
{
    reader[0] = source;
    reader[1] = context;
    source->ReadFirst(reader + 2);
    static_cast<Source_1424f4610*>(reader[0])->ReadSecond(reader + 4);
    return reader;
}
}   // namespace f4m_1424f4610

// @f4 0x1424f4650
namespace f4m_1424f4650 {
struct Cls_1424f4650 {
    void* ptr00;
    void* ptr08;
    uint8_t unk10[0x10];
    uint8_t unk20[0x10];
    float f30;
    float f34;
};

extern "C" Cls_1424f4650* FUN_1424f4650(Cls_1424f4650* self, void* a, void* b, float f, float g)
{
    self->ptr00 = a;
    self->ptr08 = b;
    void** vt = *reinterpret_cast<void***>(a);
    typedef void (*Fn18)(void*, void*);
    Fn18 fn18 = reinterpret_cast<Fn18>(vt[3]);
    fn18(a, &self->unk10);
    void** vt2 = *reinterpret_cast<void***>(self->ptr00);
    typedef void (*Fn20)(void*, void*);
    Fn20 fn20 = reinterpret_cast<Fn20>(vt2[4]);
    fn20(self->ptr00, &self->unk20);
    self->f30 = f;
    self->f34 = g;
    return self;
}
}   // namespace f4m_1424f4650
