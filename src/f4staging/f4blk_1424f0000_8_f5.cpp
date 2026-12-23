// src/f4staging/f4blk_1424f0000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1424f83e0
namespace f4m_1424f83e0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3(const NiPoint3 &from) : x(from.x), y(from.y), z(from.z) {}
    NiPoint3 &operator=(const NiPoint3 &from) {
        x = from.x;
        y = from.y;
        z = from.z;
        return *this;
    }
    void Set(float x_, float y_, float z_) {
        z = z_;
        y = y_;
        x = x_;
    }
    NiPoint3 operator*(float time) const { return NiPoint3(x * time, y * time, z * time); }
};
extern const NiPoint3 DAT_145c08da0;
extern __declspec(align(16)) const float DAT_1438a5230[16];

void FUN_141b10fd0(BSTArrayHeapAllocator *);
void FUN_141b10d00(BSTArrayBase *);
void FUN_141b10fc0(BSTArrayBase *);
void FUN_141b11250(BSTArrayHeapAllocator *);
struct BSSpline {
    struct PointArray : BSTArrayHeapAllocator, BSTArrayBase {
    } ControlPoints;
    unsigned eSplineType;
    float fBasisMatrix[16];
    BSSpline() {
        FUN_141b10fd0(&ControlPoints);
        FUN_141b10d00(&ControlPoints);
        eSplineType = 1;
        memcpy(fBasisMatrix, DAT_1438a5230, sizeof(fBasisMatrix));
    }
    ~BSSpline() {
        if (ControlPoints.data) {
            ControlPoints.Deallocate();
            ControlPoints.size = 0;
        }
        FUN_141b10fc0(&ControlPoints);
        FUN_141b11250(&ControlPoints);
    }
    void FUN_1400cec00(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                       float, NiPoint3 &, NiPoint3 &) const;
};
struct MovementHandlerOutputDataSmallDelta {
    NiPoint3 translation, rotation, velocity, angularVelocity;
    float deltaTime;
};
struct MovementTweenerAgentOutputData {
    NiPoint3 translation, rotation;
};
class MovementAgent {
  public:
    virtual ~MovementAgent();
    void *controller;
    void *agentData;
};
struct IMovementTweenerAgent {
    virtual void Update(const MovementHandlerOutputDataSmallDelta &,
                        MovementTweenerAgentOutputData &) = 0;
};
struct MovementTweenerAgent : MovementAgent, IMovementTweenerAgent {};
struct IMovementSetCorrectionData {
    virtual ~IMovementSetCorrectionData();
};
struct IMovementQueryTweenerState {
    virtual ~IMovementQueryTweenerState();
};
class MovementTweenerAgentFixedDelta : public MovementTweenerAgent,
                                       public IMovementSetCorrectionData,
                                       public IMovementQueryTweenerState {
  public:
    struct {
        float time;
    } State;
    unsigned MyID;
    NiPoint3 NormalizedTranslation, StartVelocity, EndVelocity;
    NiPoint3 NormalizedRotation, StartRotSpeed, EndRotSpeed;
    float fStartTime, fEndTime, fStartRotateTime, fEndRotateTime, fClipTime;
    void *pRegisterInterface;
    virtual void Update(const MovementHandlerOutputDataSmallDelta &,
                        MovementTweenerAgentOutputData &);
};

// src: PC_PDB_2019 0x1424f83e0
void MovementTweenerAgentFixedDelta::Update(const MovementHandlerOutputDataSmallDelta &arUpdateData,
                                            MovementTweenerAgentOutputData &arRetData) {
    NiPoint3 worldOutVel = DAT_145c08da0, worldOutRotVel = DAT_145c08da0;
    NiPoint3 sampledVel = worldOutVel, sampledRot = worldOutRotVel;
    const float moveStart = fStartTime;
    const float turnStart = fStartRotateTime;
    if ((turnStart < moveStart ? turnStart : moveStart) <= State.time) {
        BSSpline spline;
        float time = State.time;
        if (time >= fStartTime) {
            if (time < fEndTime) {
                NiPoint3 ignorePos;
                spline.FUN_1400cec00(DAT_145c08da0, NormalizedTranslation, StartVelocity,
                                     EndVelocity, (time - fStartTime) / (fEndTime - fStartTime),
                                     ignorePos, sampledVel);
                worldOutVel.Set(sampledVel.x, sampledVel.y, sampledVel.z);
            } else {
                worldOutVel = EndVelocity;
            }
        }
        if (time >= fStartRotateTime) {
            if (time < fEndRotateTime) {
                NiPoint3 ignoreRot;
                spline.FUN_1400cec00(DAT_145c08da0, NormalizedRotation, StartRotSpeed, EndRotSpeed,
                                     (time - fStartRotateTime) /
                                         (fEndRotateTime - fStartRotateTime),
                                     ignoreRot, sampledRot);
                worldOutRotVel.Set(sampledRot.x, sampledRot.y, sampledRot.z);
            } else {
                worldOutRotVel = EndRotSpeed;
            }
        }
    }
    State.time += arUpdateData.deltaTime;
    arRetData.translation = worldOutVel * arUpdateData.deltaTime;
    arRetData.rotation = worldOutRotVel * arUpdateData.deltaTime;
}
}   // namespace f4m_1424f83e0
