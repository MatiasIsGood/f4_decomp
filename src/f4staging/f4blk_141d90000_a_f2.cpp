// src/f4staging/f4blk_141d90000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "hkPlanarPrelude.h"

// @f4 0x141d9a7a0
namespace f4m_141d9a7a0 {
// Keeps the strongest impulse: when the new magnitude beats the stored one (+0x30C), stores it with its time (+0x310).
void FUN_141d9a7a0(char* object, float impulse, float time)
{
    if (fabsf(impulse) > fabsf(*reinterpret_cast<float*>(object + 0x30C))) {
        *reinterpret_cast<float*>(object + 0x30C) = impulse;
        *reinterpret_cast<float*>(object + 0x310) = time;
    }
}
}   // namespace f4m_141d9a7a0

// @f4 0x141d9a7e0
namespace f4m_141d9a7e0 {
extern float DAT_142c54428;

struct Object
{
    uint8_t unknown000[0x30c];
    float unknown30c;
    float unknown310;
};

float FUN_141d9a7e0(Object* object, float value, float delta)
{
    float remaining = object->unknown310;
    if (remaining > 0.0f)
    {
        float step;
        if (delta < remaining)
            step = delta;
        else
            step = remaining;
        float position = object->unknown30c;
        remaining -= delta;
        float result = position * step + value;
        position -= DAT_142c54428;
        object->unknown310 = remaining;
        object->unknown30c = position;
        return result;
    }
    else
    {
        object->unknown30c = 0.0f;
        return value;
    }
}
}   // namespace f4m_141d9a7e0

// @f4 0x141d9a940
namespace f4m_141d9a940 {
// Movement update step of a Havok-side controller object (bhk code area; class and name unknown, so the class here is
// a descriptive stand-in and the function keeps its placeholder name). Clamps the speed and notifies the listener.

extern const float DAT_142c48d60;

struct CharacterControllerListener;

struct CharacterController
{
    bool FUN_141d9a940();
    bool IsForced() const { return (flags >> 1) & 1; }

    char unk000[0x268];
    CharacterControllerListener* listener;      // 268
    char unk270[0x300 - 0x270];
    uint32_t flags;                             // 300
    char unk304[0x314 - 0x304];
    float timer;                                // 314
    char unk318[0x334 - 0x318];
    float velocityX;                            // 334
    float velocityY;                            // 338
    float speed;                                // 33c
    char unk340[0x43f - 0x340];
    bool active;                                // 43f
};

struct CharacterControllerListener
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void OnUpdate(CharacterController* controller);
};

bool CharacterController::FUN_141d9a940()
{
    if ((timer > 0.0f && active) || IsForced()) {
        if ((flags & 0x6000000) || velocityX != 0.0f || velocityY != 0.0f) {
            speed = speed < DAT_142c48d60 ? speed : DAT_142c48d60;
            listener->OnUpdate(this);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141d9a940

// @f4 0x141d9a9d0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141d9a9d0 {
// The unit's copies of Havok's SSE Newton-step constants (3.0f and 0.5f in each lane).
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

extern const __m128 DAT_142d59040;   // (-1, 0, 0, 0): the pitch axis
extern const __m128 DAT_142dbf980;   // (0, -1, 0, 0): the roll axis

// src: PC_PDB_2019 0x141d9a9d0
// bhkCharacterController::ApplyRotation(arRotZ, abForceWarp) (BSHavok/bhkCharacterController.cpp): with any of the
// orientation flags set, replaces the rotation of the controller's transform by the normalized quaternion, adds the
// pitch and roll angles when their flags are set, and writes the transform back.

// hkRotationf::setAxisAngle(axis, angle) (not bound in the symbol map)
void FUN_1416a38f0(hkRotationf* apThis, const hkVector4f& arAxis, hkFloat32 afAngle);

// src: PC_PDB_2019 (bhkCharacterController, reduced; virtual slots 55 and 73 read and write the transform)
class bhkCharacterController
{
public:
    // Reasoned names for the flag groups tested here.
    enum
    {
        kOrientationFlags = 0x46020001,
        kPitchFlags = 0x02020000,
        kRollFlags = 0x04020000
    };

    virtual ~bhkCharacterController();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void GetTransformImpl(hkTransformf& arTransform) const;
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void SetTransformImpl(const hkTransformf& arTransform, bool abForceWarp);

    void ApplyRotation(const hkQuaternionf& arRotZ, bool abForceWarp);

    char unk008[0x300 - 0x8];
    unsigned int iFlags;        // 300
    char unk304[0x334 - 0x304];
    float fPitchAngle;          // 334
    float fRollAngle;           // 338
};

void bhkCharacterController::ApplyRotation(const hkQuaternionf& arRotZ, bool abForceWarp)
{
    if (iFlags & kOrientationFlags)
    {
        hkQuaternionf kRotZ = arRotZ;
        kRotZ.normalize();
        hkTransformf kTransform;
        GetTransformImpl(kTransform);
        kTransform.getRotation().set(kRotZ);
        if ((iFlags & kPitchFlags) && fPitchAngle != 0.0f)
        {
            hkVector4f kAxis;
            kAxis.m_quad = DAT_142d59040;
            hkRotationf kPitch;
            FUN_1416a38f0(&kPitch, kAxis, fPitchAngle);
            kTransform.getRotation().mul(kPitch);
        }
        if ((iFlags & kRollFlags) && fRollAngle != 0.0f)
        {
            hkVector4f kAxis;
            kAxis.m_quad = DAT_142dbf980;
            hkRotationf kRoll;
            FUN_1416a38f0(&kRoll, kAxis, fRollAngle);
            kTransform.getRotation().mul(kRoll);
        }
        SetTransformImpl(kTransform, abForceWarp);
    }
}
}   // namespace f4m_141d9a9d0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
