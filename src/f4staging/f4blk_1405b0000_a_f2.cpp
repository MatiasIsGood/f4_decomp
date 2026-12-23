// src/f4staging/f4blk_1405b0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <float.h>

// @f4 0x1405ba6f0
namespace f4m_1405ba6f0 {
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
};

class TESForm
{
public:
    char m_pad[0x14];
    uint32_t formID;  // +0x14
};

class TESObjectREFR : public TESForm
{
};

class TESRace : public TESForm
{
public:
    char m_pad2[0x180 - 0x18];
    float height[2];  // +0x180, by sex
};

float FUN_141b12f10(uint32_t seed);
extern const float DAT_142c48d60;

class TESNPC : public TESForm
{
public:
    SEX GetSex();
    float GetHeight(const TESObjectREFR* ref, TESRace* useRace);

    char m_pad2[0x1b8 - 0x18];
    TESRace* race;      // +0x1b8
    char m_pad3[0x284 - 0x1c0];
    float minHeight;    // +0x284
    float maxHeight;    // +0x288
};

// src: reasoned name. The NPC's height for a reference: a per-reference pick between the NPC's min and max height,
// scaled by the race's height for the NPC's sex (the player's base NPC, form 7, keeps the default scale).
float TESNPC::GetHeight(const TESObjectREFR* ref, TESRace* useRace)
{
    float height = minHeight;
    float range = maxHeight - minHeight;
    if (range != 0.0f)
        height += FUN_141b12f10(ref->formID) * range;

    float scale = DAT_142c48d60;
    if (formID != 7)
    {
        if (!useRace)
            useRace = race;
        if (useRace)
        {
            SEX sex = GetSex();
            if ((uint32_t)sex <= SEX_FEMALE)
                scale = useRace->height[sex];
            else
                scale = 0.0f;
        }
    }
    return scale * height;
}
}   // namespace f4m_1405ba6f0

// @f4 0x1405ba7a0
namespace f4m_1405ba7a0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders. Here nine statics share one guard word, and none needs
// a registration (none has a destructor).

// src: PC_PDB_2019 0x1405ba7a0 (function name, parameter names, the function-local statics' and pt's names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint2's operators as the game's own kept
//      copies of them have them)
// Private stand-ins until include/ has these types.

// src: PDB 1.10.155 (members, the constructor from coordinates, operator= and their parameters)
class NiPoint3
{
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (members, the constructor, operator+=, operator*, Dot and their parameters)
class NiPoint2
{
public:
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}

    NiPoint2& operator+=(const NiPoint2& pt)
    {
        x += pt.x;
        y += pt.y;
        return *this;
    }
    NiPoint2 operator*(float fScalar) const
    {
        NiPoint2 kResult = *this;
        kResult.x *= fScalar;
        kResult.y *= fScalar;
        return kResult;
    }
    float Dot(const NiPoint2& pt) const { return x * pt.x + y * pt.y; }

    float x;
    float y;
};

// The function-local statics of GetWeight (src: PC_PDB_2019 0x1405ba7a0, their names), written out as globals: the
// corners of the weight triangle, its edges from p2, their dot products and the inverse denominator, built on first
// use under one word of guard bits
extern unsigned int DAT_1459daf68;
extern NiPoint2 DAT_1459daf60;  // p0
extern NiPoint2 DAT_1459daf70;  // p1
extern NiPoint2 DAT_1459daf78;  // p2
extern NiPoint2 DAT_1459daf80;  // v0
extern NiPoint2 DAT_1459daf88;  // v1
extern float DAT_1459daf90;     // dot00
extern float DAT_1459daf94;     // dot01
extern float DAT_1459daf98;     // dot11
extern float DAT_1459daf9c;     // invDenom

// src: f4decomp symbol map (?Float0To1Seed@BSRandom@@YAMI@Z); parameter name from PDB 1.10.155
namespace BSRandom
{
    float Float0To1Seed(unsigned int aSeed);
}

// src: PDB 1.10.155 (member; the ranges this function does not touch are gaps)
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0xC];
    unsigned int iFormID;
};

// src: PDB 1.10.155 (member, GetWeight and its parameters; the range this function does not touch is a gap)
class TESNPC
{
public:
    virtual ~TESNPC();

    const NiPoint3& GetWeight(const TESObjectREFR& arRef, NiPoint3& arkWeight) const;

    uint8_t unknown008[0x270];
    NiPoint3 MorphWeight;
};

// The NPC's three morph weights, which sum to 1. A weight the NPC leaves unset (FLT_MAX) is chosen with the reference's
// form ID as the random seed: with none set, a random point of the weight triangle gives all three as its barycentric
// coordinates (a point outside the triangle is folded back in); otherwise the unset ones share what the set ones leave.
const NiPoint3& TESNPC::GetWeight(const TESObjectREFR& arRef, NiPoint3& arkWeight) const
{
    if (MorphWeight.x != FLT_MAX && MorphWeight.y != FLT_MAX && MorphWeight.z != FLT_MAX)
    {
        arkWeight = MorphWeight;
    }
    else
    {
        unsigned int uiSeed = arRef.iFormID;
        float fTotal = 0.0f;
        if (MorphWeight.x == MorphWeight.y && MorphWeight.x == MorphWeight.z)
        {
            if ((DAT_1459daf68 & 1) == 0)
            {
                DAT_1459daf68 |= 1;
                DAT_1459daf60.x = 0.0f;
                DAT_1459daf60.y = 0.0f;
            }
            if ((DAT_1459daf68 & 2) == 0)
            {
                DAT_1459daf68 |= 2;
                DAT_1459daf70.x = -0.5f;
                DAT_1459daf70.y = 0.8660254f;
            }
            if ((DAT_1459daf68 & 4) == 0)
            {
                DAT_1459daf68 |= 4;
                DAT_1459daf78.x = 0.5f;
                DAT_1459daf78.y = 0.8660254f;
            }
            NiPoint2 pt = DAT_1459daf70 * BSRandom::Float0To1Seed(uiSeed);
            pt += DAT_1459daf78 * BSRandom::Float0To1Seed(uiSeed + 1);

            if ((DAT_1459daf68 & 8) == 0)
            {
                DAT_1459daf68 |= 8;
                DAT_1459daf80.x = DAT_1459daf70.x - DAT_1459daf78.x;
                DAT_1459daf80.y = DAT_1459daf70.y - DAT_1459daf78.y;
            }
            if ((DAT_1459daf68 & 0x10) == 0)
            {
                DAT_1459daf68 |= 0x10;
                DAT_1459daf88.x = DAT_1459daf60.x - DAT_1459daf78.x;
                DAT_1459daf88.y = DAT_1459daf60.y - DAT_1459daf78.y;
            }
            NiPoint2 v2(pt.x - DAT_1459daf78.x, pt.y - DAT_1459daf78.y);
            if ((DAT_1459daf68 & 0x20) == 0)
            {
                DAT_1459daf68 |= 0x20;
                DAT_1459daf90 = DAT_1459daf80.Dot(DAT_1459daf80);
            }
            if ((DAT_1459daf68 & 0x40) == 0)
            {
                DAT_1459daf68 |= 0x40;
                DAT_1459daf94 = DAT_1459daf80.Dot(DAT_1459daf88);
            }
            float dot02 = DAT_1459daf80.Dot(v2);
            if ((DAT_1459daf68 & 0x80) == 0)
            {
                DAT_1459daf68 |= 0x80;
                DAT_1459daf98 = DAT_1459daf88.Dot(DAT_1459daf88);
            }
            float dot12 = DAT_1459daf88.Dot(v2);
            if ((DAT_1459daf68 & 0x100) == 0)
            {
                DAT_1459daf68 |= 0x100;
                DAT_1459daf9c = 1.0f / (DAT_1459daf90 * DAT_1459daf98 - DAT_1459daf94 * DAT_1459daf94);
            }
            float u = (DAT_1459daf98 * dot02 - DAT_1459daf94 * dot12) * DAT_1459daf9c;
            float v = (DAT_1459daf90 * dot12 - DAT_1459daf94 * dot02) * DAT_1459daf9c;

            arkWeight = NiPoint3(u, v, 1.0f - u - v);
            // a point outside the triangle is folded back into it
            if (u <= -0.001 || v <= -0.001)
            {
                arkWeight = NiPoint3(1.0f - arkWeight.x, -arkWeight.y, 1.0f - arkWeight.z);
            }
        }
        else
        {
            if (MorphWeight.x < FLT_MAX)
            {
                arkWeight.x = MorphWeight.x;
                fTotal += MorphWeight.x;
            }
            if (MorphWeight.y < FLT_MAX)
            {
                arkWeight.y = MorphWeight.y;
                fTotal += MorphWeight.y;
            }
            if (MorphWeight.z < FLT_MAX)
            {
                arkWeight.z = MorphWeight.z;
                fTotal += MorphWeight.z;
            }

            if (MorphWeight.x == FLT_MAX)
            {
                if (MorphWeight.y != FLT_MAX && MorphWeight.z != FLT_MAX)
                    arkWeight.x = 1.0f - fTotal;
                else
                    arkWeight.x = BSRandom::Float0To1Seed(uiSeed++) * (1.0f - fTotal);
                fTotal += arkWeight.x;
            }
            if (MorphWeight.y == FLT_MAX)
            {
                if (MorphWeight.z == FLT_MAX)
                    arkWeight.y = BSRandom::Float0To1Seed(uiSeed) * (1.0f - fTotal);
                else
                    arkWeight.y = 1.0f - fTotal;
                fTotal += arkWeight.y;
            }
            if (MorphWeight.z == FLT_MAX)
                arkWeight.z = 1.0f - fTotal;
        }
    }
    return arkWeight;
}
}   // namespace f4m_1405ba7a0
