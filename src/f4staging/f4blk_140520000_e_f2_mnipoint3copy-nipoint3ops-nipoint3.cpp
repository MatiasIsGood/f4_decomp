// src/f4staging/f4blk_140520000_e_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x14052ee50
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14052ee50 {
// src: PC_PDB_2019 0x14052ee50 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, virtual slots)
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator+); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
};

// DEG_1 (src: PDB 1.10.155), a header constant of the unit (one degree in radians), which the shared map does not
// name
extern const float DAT_1459da140;
extern const float DAT_142c48d68;  // FLT_MAX

struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;

// src: PDB 1.10.155 (ParseParameters, TestAimFunction and their parameters)
class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals, ...);

    static bool TestAimFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PDB 1.10.155 (the form type of actors)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

class Actor;

// src: PDB 1.10.155 (member, IsActor; the size, 0x20); IsActor tests the form type, as the game's own copy of the
// const overload does (0x1400439a0)
class TESForm
{
public:
    virtual ~TESForm();

    Actor* IsActor();

private:
    uint8_t unknown008[0x12];
    unsigned char cFormType;  // 1A
    uint8_t unknown01b[0x5];
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};

// src: PDB 1.10.155 (member; the size, 0x110); the virtual slots by their offset
class TESObjectREFR : public TESForm
{
public:
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknownVirtual020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknownVirtual0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();

    uint8_t unknown020[0xA0];
    OBJ_REFR data;  // C0
    uint8_t unknown0F0[0x20];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (the destructor in slot 0, DoGetLookingHeight in slot 16, GetLookingHeight); the other slots by
// their offset
class IMovementState
{
public:
    virtual ~IMovementState();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknownVirtual020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual float DoGetLookingHeight() const = 0;

    float GetLookingHeight() const { return DoGetLookingHeight(); }
};

// src: PDB 1.10.155 (base)
class ActorState : public IMovementState
{
};

// src: PDB 1.10.155 (bases, GetHeading in slot 199, ClearLookAtTarget, GetMaximumAimHeadingAngles, SetLookAtTarget)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual float GetHeading() const;

    void ClearLookAtTarget();
    bool GetMaximumAimHeadingAngles(float&, float&) const;
    void SetLookAtTarget(const float, const float, const NiPoint3&, const float, const float);
};

inline Actor* TESForm::IsActor()
{
    return cFormType == ACHR_ID ? static_cast<Actor*>(this) : 0;
}

// src: PDB 1.10.155 (CalculateHeadingVector)
class CombatUtilities
{
public:
    static NiPoint3& CalculateHeadingVector(float, float, NiPoint3&);
};

// The console's TestAim: points an actor's head the given heading and looking angles (in degrees, from its own
// heading) away, at the given distance from its looking height (8192 when none is given), within its maximum aim
// heading angles; with neither angle given it clears the actor's look-at target.
bool Script::TestAimFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                             TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                             ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fheadingAngle = FLT_MAX;
    float flookingAngle = FLT_MAX;
    float fdistance = FLT_MAX;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &fheadingAngle, &flookingAngle, &fdistance))
        return false;

    if (Actor* pactor = apRefObject->IsActor())  // Q14: the actor pointer from IsActor, kept for the bytes (the PDB lists no such local); 512 B with it, 523 B without
    {
        if (fheadingAngle == DAT_142c48d68)
        {
            if (flookingAngle == DAT_142c48d68)
            {
                pactor->ClearLookAtTarget();
                return true;
            }
        }
        else if (flookingAngle == DAT_142c48d68)
        {
            flookingAngle = 0.0f;
        }
        NiPoint3 vec;
        CombatUtilities::CalculateHeadingVector(pactor->GetHeading() + DAT_1459da140 * fheadingAngle,
                                                -(DAT_1459da140 * flookingAngle), vec);
        NiPoint3 location = pactor->data.Location + NiPoint3(0.0f, 0.0f, pactor->GetLookingHeight()) + vec * (fdistance == DAT_142c48d68 ? 8192.0f : fdistance);
        float ftoleranceCCW = 0.0f;
        float ftoleranceCW = 0.0f;

        pactor->GetMaximumAimHeadingAngles(ftoleranceCCW, ftoleranceCW);
        pactor->SetLookAtTarget(ftoleranceCCW, ftoleranceCW, location, 1.0f, 1.0f);
    }
    return true;
}
}   // namespace f4m_14052ee50
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
