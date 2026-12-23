// src/f4staging/f4blk_140da0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cfloat>

// @f4 0x140dafdc0
namespace f4m_140dafdc0 {
// src: PC_PDB_2019 0x140dafdc0

extern uint8_t DAT_146594890[];

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    float GetZAngleFromVector() const;
};

struct FaceTargetSourceData
{
    int32_t type;        // 0x00
    NiPoint3 position;   // 0x04
    float heading;       // 0x10
};

class FaceTargetSourceObject
{
public:
    virtual void Unused0();
    virtual FaceTargetSourceData* GetSourceData();
};

class MovementControllerNPC
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual FaceTargetSourceObject* GetFaceTargetSource(const void* type);
};

class ActorState
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void DoGetFaceTargetSource(NiPoint3& source, NiPoint3& orientation) const;
};

class Actor
{
public:
    uint8_t pad_0x000[0x128];
    ActorState state;                              // 0x128
    uint8_t pad_0x130[0x1e8];
    MovementControllerNPC* spMovementController;   // 0x318

    float GetAimHeading() const;
    float GetLookAtHeading() const;
};

float Actor::GetLookAtHeading() const
{
    MovementControllerNPC* controller = this->spMovementController;
    FaceTargetSourceObject* source = nullptr;

    if (!controller || (source = controller->GetFaceTargetSource(DAT_146594890)) == nullptr)
        return FLT_MAX;

    FaceTargetSourceData* data = source->GetSourceData();
    if (data->type == 1)
        return data->heading;

    if ((uint32_t)(data->type - 2) <= 1)
    {
        NiPoint3 faceTargetSource;
        NiPoint3 faceTargetOrientation;

        this->state.DoGetFaceTargetSource(faceTargetSource, faceTargetOrientation);

        NiPoint3 lookAtVector(data->position.x - faceTargetSource.x,
                              data->position.y - faceTargetSource.y,
                              data->position.z - faceTargetSource.z);

        if (lookAtVector.x == 0.0f && lookAtVector.y == 0.0f)
            return this->GetAimHeading();

        return lookAtVector.GetZAngleFromVector();
    }

    return FLT_MAX;
}
}   // namespace f4m_140dafdc0
