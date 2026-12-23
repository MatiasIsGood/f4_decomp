// src/f4staging/f4blk_140e70000_9_o2_mhkmasktocmpfdat142d42600.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142d42600
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int DAT_142d42600[64];

// @f4 0x140e79f30
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_140e79f30 {

#define HK_MASKTOCMP_F DAT_142d42600

class Actor;
class TESForm;
class BGSSaveLoadFile;

class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual BGSSaveLoadFile* GetSaveFile();
    virtual TESForm* GetForm();
    virtual Actor* GetActor();

    void SaveDataEndian(const void* data, unsigned size, unsigned componentSize, unsigned flags);

    template <class T>
    __forceinline void SaveData(const T* data, unsigned count = 1, unsigned flags = 0)
    {
        if (count != 1) {
            SaveDataEndian(data, count * sizeof(T), sizeof(T), flags);
            return;
        }

        const unsigned end = size + sizeof(T);
        const T value = *data;
        if (end > capacity) {
            ExpandBuffer(end);
        }
        *reinterpret_cast<T*>(buffer + size) = value;
        size = end;
    }

    __forceinline void SaveData(const NiPoint3* point, unsigned count = 1, unsigned flags = 0)
    {
        if (count != 1) {
            SaveDataEndian(point, count * sizeof(*point), sizeof(float), flags);
            return;
        }

        const unsigned end = size + sizeof(*point);
        const float x = point->x;
        const float y = point->y;
        const float z = point->z;
        if (end > capacity) {
            ExpandBuffer(end);
        }
        NiPoint3* destination = reinterpret_cast<NiPoint3*>(buffer + size);
        destination->x = x;
        destination->y = y;
        destination->z = z;
        size = end;
    }

protected:
    void ExpandBuffer(unsigned size);

    unsigned char* buffer;
    unsigned capacity;
    unsigned size;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{};

class hknpCharacterState
{
public:
    enum hknpCharacterStateType { kNoState = 11 };
};

class hknpCharacterContext
{
public:
    hknpCharacterState::hknpCharacterStateType getState() const;

private:
    unsigned char stateData[0x60];
};

extern "C" const float DAT_1437950ac;

class bhkCharacterController
{
    struct VirtualFunctions
    {
        void (*precedingMethods[57])();
        void (*GetLinearVelocityImpl)(const bhkCharacterController*, hkVector4f&);
    };

public:
    enum { kSavePosition = 0x800 };

    void GetPosition(NiPoint3& position) const;

    __forceinline void GetLinearVelocity(NiPoint3& velocity) const
    {
        hkVector4f physicsVelocity;
        virtualFunctions->GetLinearVelocityImpl(this, physicsVelocity);
        velocity.x = physicsVelocity.getComponent(0).getReal() * DAT_1437950ac;
        velocity.y = physicsVelocity.getComponent(1).getReal() * DAT_1437950ac;
        velocity.z = physicsVelocity.getComponent(2).getReal() * DAT_1437950ac;
    }

    const VirtualFunctions* virtualFunctions;
    unsigned char controlData[0x158];
    hkVector4f desiredVelocity;
    unsigned char movementData[0x10];
    hkVector4f velocityModifier;
    unsigned char collisionData[0xc0];
    NiPoint3 movementVelocity;
    unsigned char supportData[0x44];
    hknpCharacterContext context;
    unsigned flags;
    hknpCharacterState::hknpCharacterStateType pendingState;
    unsigned char stateModifiers[0x1c];
    float fallStartTime;
    float fallStartHeight;
    float fallTime;
    float gravity;
    float pitch;
    float roll;
    float pitchRollBlend;
    unsigned char physicsData[0x100];
    unsigned char movementState;
};

class MiddleHighProcessData
{
public:
    unsigned char processData[0x3e0];
    bhkCharacterController* charController;
};

class AIProcess
{
public:
    void SaveCharController(BGSSaveFormBuffer* saveBuffer);

private:
    unsigned char processData[8];
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e79f30
void AIProcess::SaveCharController(BGSSaveFormBuffer* saveBuffer)
{
    const Actor* actor = saveBuffer->GetActor();
    if (!middleHigh) {
        return;
    }
    const bhkCharacterController* controller = middleHigh->charController;
    if (!controller) {
        return;
    }

    const unsigned char state = static_cast<unsigned char>(controller->context.getState());
    saveBuffer->SaveData(&state);
    const unsigned char pendingState = static_cast<unsigned char>(controller->pendingState);
    saveBuffer->SaveData(&pendingState);
    const unsigned flags = controller->flags;
    saveBuffer->SaveData(&flags);

    if (flags & bhkCharacterController::kSavePosition) {
        NiPoint3 position;
        controller->GetPosition(position);
        saveBuffer->SaveData(&position);
    }
    saveBuffer->SaveDataEndian(&controller->desiredVelocity, sizeof(hkVector4f), sizeof(float), 0);
    saveBuffer->SaveDataEndian(&controller->velocityModifier, sizeof(hkVector4f), sizeof(float), 0);
    saveBuffer->SaveData(&controller->movementVelocity);

    NiPoint3 velocity;
    controller->GetLinearVelocity(velocity);
    saveBuffer->SaveData(&velocity);

    float value;
    if (actor) {
        value = controller->fallStartTime;
        saveBuffer->SaveData(&value);
        value = controller->fallStartHeight;
        saveBuffer->SaveData(&value);
    } else {
        value = controller->gravity;
        saveBuffer->SaveData(&value);
    }

    value = controller->fallTime;
    saveBuffer->SaveData(&value);
    value = controller->pitch;
    saveBuffer->SaveData(&value);
    value = controller->pitchRollBlend;
    saveBuffer->SaveData(&value);
    value = controller->roll;
    saveBuffer->SaveData(&value);
    const unsigned char movementState = controller->movementState;
    saveBuffer->SaveData(&movementState);
}
}   // namespace f4m_140e79f30
#pragma pop_macro("HK_MASKTOCMP_F")
