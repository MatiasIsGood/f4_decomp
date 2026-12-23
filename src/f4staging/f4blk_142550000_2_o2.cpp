// src/f4staging/f4blk_142550000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1425526b0
namespace f4m_1425526b0 {
class MovementHandlerAgentStandard;

// src: RTTI (slot 3 of MovementHandlerAgentStandard's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_1425526b0(MovementHandlerAgentStandard* object)
{
}
}   // namespace f4m_1425526b0

// @f4 0x1425526c0
namespace f4m_1425526c0 {
class MovementHandlerAgentStandard;

extern const float DAT_145c08da0[3];  // the zero point

// src: RTTI (slot 2 of MovementHandlerAgentStandard's vtable); the function's name is not known. Writes the zero point
// and the handler's point at +0x20 into the output.
void FUN_1425526c0(MovementHandlerAgentStandard* object, void* unused, float* out)
{
    const uint32_t* point = reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(object) + 0x20);
    uint32_t* target = reinterpret_cast<uint32_t*>(out + 3);
    target[0] = point[0];
    target[1] = point[1];
    target[2] = point[2];
    out[0] = DAT_145c08da0[0];
    out[1] = DAT_145c08da0[1];
    out[2] = DAT_145c08da0[2];
}
}   // namespace f4m_1425526c0

// @f4 0x142552710
namespace f4m_142552710 {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, 4 a 32-bit value, 10 a
// bool)
class HandlerAgentSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void WriteBool(bool value);
};

// src: RTTI (.?AVMovementHandlerAgentStandard@@); fields from this function
struct MovementHandlerAgentStandardView {
    uint8_t unk00[0x30];
    uint8_t unk30[0x10];   // 30
    float unk40;           // 40
    float unk44;           // 44
    float unk48;           // 48
    uint8_t unk4C[4];
    float unk50;           // 50
    float unk54;           // 54
    float unk58;           // 58
    uint8_t unk5C[4];
    float unk60;           // 60
    float unk64;           // 64
    float unk68;           // 68
    uint8_t unk6C[4];
    uint32_t unk70;        // 70
    bool unk74;            // 74
};

void FUN_1424f33a0(void* value, HandlerAgentSaveStream* stream);   // saves the member at +0x30

// src: RTTI (slot 11 of MovementHandlerAgentStandard's vtable); the function's name is not known. Saves the member at
// +0x30, two points (+0x40 and +0x50), the value at +0x70, a third point (+0x60) and the flag at +0x74.
void FUN_142552710(MovementHandlerAgentStandardView* agent, HandlerAgentSaveStream* stream)
{
    FUN_1424f33a0(agent->unk30, stream);
    stream->WriteFloat(agent->unk40);
    stream->WriteFloat(agent->unk44);
    stream->WriteFloat(agent->unk48);
    stream->WriteFloat(agent->unk50);
    stream->WriteFloat(agent->unk54);
    stream->WriteFloat(agent->unk58);
    stream->WriteUInt32(agent->unk70);
    stream->WriteFloat(agent->unk60);
    stream->WriteFloat(agent->unk64);
    stream->WriteFloat(agent->unk68);
    stream->WriteBool(agent->unk74);
}
}   // namespace f4m_142552710

// @f4 0x1425527e0
namespace f4m_1425527e0 {
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float&);
    virtual bool ReadDouble(double&);
    virtual bool ReadInt(int&);
    virtual bool ReadUInt(unsigned int&);
    virtual bool ReadShort(short&);
    virtual bool ReadUShort(unsigned short&);
    virtual bool ReadChar(char&);
    virtual bool ReadByte(unsigned char&);
    virtual bool ReadString(char*&);
    virtual bool ReadBool(bool&);
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual unsigned int GetVersion() const;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

namespace MovementLargeDelta {
struct IdleSelectionData {
    void LoadGame(BSPathingStreamRead& stream);
    unsigned int selection[4];
};
}

static inline bool ReadPoint(BSPathingStreamRead& stream, NiPoint3& point)
{
    bool read = stream.ReadFloat(point.x);
    read &= stream.ReadFloat(point.y);
    read &= stream.ReadFloat(point.z);
    return read;
}

class MovementHandlerAgentStandard {
public:
    virtual void LoadGame(BSPathingStreamRead& stream);

private:
    enum State {
        kIdle = 0,
        kEnteringIdle = 1,
        kMoving = 6,
        kEnteringMovement = 7
    };

    unsigned char agentData[0x28];
    MovementLargeDelta::IdleSelectionData idleSelection;
    NiPoint3A lastPositionDelta;
    NiPoint3A lastRotationDelta;
    NiPoint3A lastRequestedVelocity;
    State currentState;
    bool useRequestedMovement;
};

// src: PC_PDB_2019 0x1425527e0
void MovementHandlerAgentStandard::LoadGame(BSPathingStreamRead& stream)
{
    idleSelection.LoadGame(stream);
    ReadPoint(stream, lastPositionDelta);
    ReadPoint(stream, lastRotationDelta);

    unsigned int state;
    stream.ReadUInt(state);
    currentState = static_cast<State>(state);

    ReadPoint(stream, lastRequestedVelocity);
    if (stream.GetVersion() >= 9)
        stream.ReadBool(useRequestedMovement);
    else
        useRequestedMovement = false;

    if (currentState == kEnteringIdle)
        currentState = kIdle;
    else if (currentState == kEnteringMovement)
        currentState = kMoving;
}
}   // namespace f4m_1425527e0

// @f4 0x142552ee0
namespace f4m_142552ee0 {
extern const NiPoint3 DAT_145c08da0; // NiPoint3::ZERO

class NiPoint3A : public NiPoint3
{
public:
    float w;
    NiPoint3A& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
};

class IMovementState
{
public:
    float DenormalizeSpeed(float afSpeed) const;
};

class MovementHandlerAgentStandard
{
public:
    char pad00[0x10];
    IMovementState* pMovementState; // +0x10
    char pad18[0x20];
    int iSpeedType;                 // +0x38
    unsigned int uiRotationType;    // +0x3c
private:
    void UpdateLastFrameMovementDataBasedOnRequestedAnimation(float& arLastFrameMovementSpeed, NiPoint3A& arLastFrameMovementAngle, NiPoint3A& arLastFrameAngularVelocity) const;
};

void MovementHandlerAgentStandard::UpdateLastFrameMovementDataBasedOnRequestedAnimation(float& arLastFrameMovementSpeed, NiPoint3A& arLastFrameMovementAngle, NiPoint3A& arLastFrameAngularVelocity) const
{
    int iType = iSpeedType;
    if (iType == 0)
    {
        arLastFrameMovementSpeed = 0.0f;
    }
    else if (5.0f > arLastFrameMovementSpeed)
    {
        arLastFrameMovementSpeed = pMovementState->DenormalizeSpeed(iType == 2 ? 2.0f : 1.0f);
    }
    unsigned int uiRot = uiRotationType;
    if ((uiRot & ~5u) == 0 && uiRot != 1)
        arLastFrameMovementAngle = DAT_145c08da0;
    arLastFrameAngularVelocity = DAT_145c08da0;
}
}   // namespace f4m_142552ee0
