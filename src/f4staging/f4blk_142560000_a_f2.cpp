// src/f4staging/f4blk_142560000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14256a320
namespace f4m_14256a320 {
// src: PDB 1.10.155
struct __declspec(align(16)) NiPoint3A
{
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155
struct __declspec(align(16)) MovementVector
{
    NiPoint3A EulerAngles;
    float fSpeed;
};

// src: PDB 1.10.155
struct WeightedModifier
{
    float fWeight;
    MovementVector Value;
};

// src: PDB 1.10.155
struct WeightedModifierVisitorVtbl
{
    void* Destructor;
    bool (*GetFirst)(void* aVisitor, WeightedModifier* aModifier);
    bool (*GetNext)(void* aVisitor, WeightedModifier* aModifier);
};

// src: PDB 1.10.155
struct WeightedModifierVisitor
{
    WeightedModifierVisitorVtbl* vtable;
};

// src: PDB 1.10.155
struct MovementArbitrationVectorAdd
{
    bool Arbitrate(WeightedModifierVisitor* aVisitor, MovementVector* aRetValue);
};

extern "C"
{
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern const float DAT_142c49190;
float FUN_142936e22(float aY, float aX);
void FUN_1424e9b50(const NiPoint3A* aEulerAngles, NiPoint3A* aDirection);
bool FUN_14256a5c0(WeightedModifierVisitor* aVisitor, MovementVector* aRetValue);
}

bool MovementArbitrationVectorAdd::Arbitrate(WeightedModifierVisitor* aVisitor, MovementVector* aRetValue)
{
    NiPoint3A direction;
    WeightedModifier modifier;

    float z = DAT_145c08da8;
    modifier.fWeight = 0.0f;
    modifier.Value.fSpeed = 0.0f;
    modifier.Value.EulerAngles.z = z;
    float x = DAT_145c08da0;
    float y = DAT_145c08da4;
    modifier.Value.EulerAngles.y = y;
    modifier.Value.EulerAngles.x = x;

    if (aVisitor->vtable->GetFirst(aVisitor, &modifier))
    {
        do
        {
            if (modifier.fWeight != 0.0f)
            {
                float dx, dy, dz;
                if (modifier.Value.fSpeed > 0.0f)
                {
                    FUN_1424e9b50(&modifier.Value.EulerAngles, &direction);
                    dx = direction.x * modifier.Value.fSpeed;
                    dy = direction.y * modifier.Value.fSpeed;
                    dz = direction.z * modifier.Value.fSpeed;
                }
                else
                {
                    dx = DAT_145c08da0;
                    dy = DAT_145c08da4;
                    dz = DAT_145c08da8;
                }
                direction.z = dz;
                direction.y = dy;
                direction.x = dx;
                x += dx;
                y += dy;
                z += dz;
            }
        } while (aVisitor->vtable->GetNext(aVisitor, &modifier));
    }

    if (x == DAT_145c08da0 && y == DAT_145c08da4 && z == DAT_145c08da8)
        return FUN_14256a5c0(aVisitor, aRetValue);

    float horizontal = x * x;
    horizontal += y * y;
    float pitch = FUN_142936e22(z, sqrtf(horizontal));
    aRetValue->EulerAngles.y = 0.0f;
    aRetValue->EulerAngles.x = -pitch;
    aRetValue->EulerAngles.z = FUN_142936e22(x, y);
    aRetValue->fSpeed = sqrtf(z * z + horizontal);
    return true;
}
}   // namespace f4m_14256a320

// @f4 0x14256acb0
namespace f4m_14256acb0 {
struct MovementErrorFrame {
    NiPoint3 PredictedLocation;
    NiPoint3 ActualLocation;
    NiPoint3 PredictedDisplacement;
    NiPoint3 ActualDisplacement;
    float fFrameDelta;
};

class MovementErrorTracker {
public:
    MovementErrorFrame* Frames;
    uint8_t pad[0x10];
    float fTimeWindow;
    float fTotalTime;
    float fTotalError;
    float fTotalErrorXY;
    float fTotalPredictedDisplacement;
    float fTotalActualDisplacement;
    uint16_t ErrorBufferSize;
    uint16_t ErrorFrameCurrentIndex;
    bool Buffering;

private:
    void AddNewFrameInternal(MovementErrorFrame& aNewFrame);
};

uint32_t FUN_14256b760(MovementErrorTracker* array, const MovementErrorFrame& frame);

// src: PC_PDB_2019 0x14256acb0
void MovementErrorTracker::AddNewFrameInternal(MovementErrorFrame& aNewFrame)
{
    ++ErrorFrameCurrentIndex;
    if (ErrorFrameCurrentIndex >= ErrorBufferSize) {
        Buffering = true;
        ErrorFrameCurrentIndex = 0;
    }
    if (Buffering)
    {
        MovementErrorFrame& removed = Frames[ErrorFrameCurrentIndex];

        fTotalTime -= removed.fFrameDelta;

        float dx = removed.PredictedLocation.x - removed.ActualLocation.x;
        float dy = removed.PredictedLocation.y - removed.ActualLocation.y;
        float dz = removed.PredictedLocation.z - removed.ActualLocation.z;
        float dist2 = dx * dx;
        dist2 += dy * dy;
        dist2 += dz * dz;
        fTotalError -= sqrtf(dist2);

        float ex = removed.PredictedLocation.x - removed.ActualLocation.x;
        float ey = removed.PredictedLocation.y - removed.ActualLocation.y;
        fTotalErrorXY -= sqrtf(ex * ex + ey * ey);

        float px = removed.PredictedDisplacement.x;
        float py = removed.PredictedDisplacement.y;
        float pz = removed.PredictedDisplacement.z;
        float pred2 = px * px;
        pred2 += py * py;
        pred2 += pz * pz;
        fTotalPredictedDisplacement -= sqrtf(pred2);

        float ay2 = removed.ActualDisplacement.y * removed.ActualDisplacement.y;
        float act2 = removed.ActualDisplacement.x * removed.ActualDisplacement.x;
        act2 += ay2;
        act2 += removed.ActualDisplacement.z * removed.ActualDisplacement.z;
        fTotalActualDisplacement -= sqrtf(act2);

        removed = aNewFrame;
    }
    else
    {
        FUN_14256b760(this, aNewFrame);
    }
}
}   // namespace f4m_14256acb0
