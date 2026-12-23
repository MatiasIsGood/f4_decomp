// src/f4staging/f4blk_1408c0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>
#include <cfloat>
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1408c82c0
namespace f4m_1408c82c0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
    float SqrLength() const { return x * x + y * y + z * z; }
    float Dot2D(const NiPoint3& o) const { return x * o.x + y * o.y; }
    float SqrLength2D() const { return x * x + y * y; }
};
namespace CombatMathUtilities {
class LineSegment { public: NiPoint3 Start; NiPoint3 Vector; float fSquaredLength; };
template <typename T> class ShapeT { public: uint32_t eShapeType; };
class Sphere : public ShapeT<Sphere> { public: NiPoint3 Center; float fRadius; };
float CalculateXYDistanceSquared(LineSegment const& arSegment, NiPoint3 const& arPoint);
// src: PC_PDB_2019 0x1408c82c0
bool Calculate2DIntersection(LineSegment const& arSegment, Sphere const& arSphere, float& arfIntersection1, float& arfIntersection2) {
    arfIntersection1 = -1.0f;
    arfIntersection2 = -1.0f;
    float fRadiusSq = arSphere.fRadius * arSphere.fRadius;
    const NiPoint3& rCenter = arSphere.Center;
    if (CalculateXYDistanceSquared(arSegment, rCenter) <= fRadiusSq) {
        NiPoint3 kDiff = rCenter - arSegment.Start;
        float fB = arSegment.Vector.Dot2D(kDiff);
        float fA = arSegment.Vector.SqrLength2D();
        float fInvA = (fA > 0.0f) ? (1.0f / fA) : FLT_MAX;
        float fDisc = (fB * fB * fInvA - kDiff.SqrLength2D() + fRadiusSq) * fInvA;
        float fRoot = std::sqrt(fDisc);
        float fMid = fB * fInvA;
        float fT1 = fMid - fRoot;
        if (fT1 <= 0.0f) fT1 = 0.0f;
        arfIntersection1 = fT1;
        float fT2 = fMid + fRoot;
        if (fT2 >= 1.0f) fT2 = 1.0f;
        arfIntersection2 = fT2;
        return true;
    }
    return false;
}
}
}   // namespace f4m_1408c82c0

// @f4 0x1408c8400
namespace f4m_1408c8400 {
namespace CombatMathUtilities
{
class LineSegment
{
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

// src: PC_PDB_2019 0x1408c8400
bool Calculate2DIntersection(const LineSegment& arSegment1, const LineSegment& arSegment2, float& arfIntersection)
{
    arfIntersection = -1.0f;
    float cross = arSegment2.Vector.y * arSegment1.Vector.x - arSegment2.Vector.x * arSegment1.Vector.y;
    if (fabsf(cross) > 0.0001f)
    {
        float dx = arSegment2.Start.x - arSegment1.Start.x;
        float dy = arSegment2.Start.y - arSegment1.Start.y;
        float invCross = 1.0f / cross;
        float t1 = (arSegment2.Vector.y * dx - arSegment2.Vector.x * dy) * invCross;
        float t2 = (arSegment1.Vector.y * dx - arSegment1.Vector.x * dy) * invCross;
        if (t1 >= 0.0f && t2 >= 0.0f && t1 <= 1.0f && t2 <= 1.0f)
        {
            arfIntersection = t1;
            return true;
        }
    }
    return false;
}
}
}   // namespace f4m_1408c8400

// @f4 0x1408c8b50
namespace f4m_1408c8b50 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    float x;
    float y;
    float z;
};

enum ACTOR_LOS_LOCATION {
    LOS_LOCATION_EYE = 0,
    LOS_LOCATION_TORSO = 1,
    LOS_LOCATION_HEAD = 2
};

class ActorState {
public:
    virtual ~ActorState();
    uint32_t uiFlags1;            // +0x8
    uint32_t unk0c_0 : 11;        // +0xc
    uint32_t eWeaponState : 3;
    uint32_t eSitSleepState : 4;
    uint32_t unk0c_18 : 14;
};

struct OBJ_REFR {
    NiPoint3 angle;     // +0x0
    float unk0c;
    NiPoint3 location;  // +0x10
    float unk1c;
};

// Stand-in for the TESObjectREFR/Actor parts this function reads.
class Actor {
public:
    virtual void Unk_000(); virtual void Unk_001(); virtual void Unk_002(); virtual void Unk_003(); virtual void Unk_004(); virtual void Unk_005();
    virtual void Unk_006(); virtual void Unk_007(); virtual void Unk_008(); virtual void Unk_009(); virtual void Unk_00A(); virtual void Unk_00B();
    virtual void Unk_00C(); virtual void Unk_00D(); virtual void Unk_00E(); virtual void Unk_00F(); virtual void Unk_010(); virtual void Unk_011();
    virtual void Unk_012(); virtual void Unk_013(); virtual void Unk_014(); virtual void Unk_015(); virtual void Unk_016(); virtual void Unk_017();
    virtual void Unk_018(); virtual void Unk_019(); virtual void Unk_01A(); virtual void Unk_01B(); virtual void Unk_01C(); virtual void Unk_01D();
    virtual void Unk_01E(); virtual void Unk_01F(); virtual void Unk_020(); virtual void Unk_021(); virtual void Unk_022(); virtual void Unk_023();
    virtual void Unk_024(); virtual void Unk_025(); virtual void Unk_026(); virtual void Unk_027(); virtual void Unk_028(); virtual void Unk_029();
    virtual void Unk_02A(); virtual void Unk_02B(); virtual void Unk_02C(); virtual void Unk_02D(); virtual void Unk_02E(); virtual void Unk_02F();
    virtual void Unk_030(); virtual void Unk_031(); virtual void Unk_032(); virtual void Unk_033(); virtual void Unk_034(); virtual void Unk_035();
    virtual void Unk_036(); virtual void Unk_037(); virtual void Unk_038(); virtual void Unk_039(); virtual void Unk_03A(); virtual void Unk_03B();
    virtual void Unk_03C(); virtual void Unk_03D(); virtual void Unk_03E(); virtual void Unk_03F(); virtual void Unk_040(); virtual void Unk_041();
    virtual void Unk_042(); virtual void Unk_043(); virtual void Unk_044(); virtual void Unk_045(); virtual void Unk_046(); virtual void Unk_047();
    virtual void Unk_048(); virtual void Unk_049(); virtual void Unk_04A(); virtual void Unk_04B(); virtual void Unk_04C(); virtual void Unk_04D();
    virtual void Unk_04E(); virtual void Unk_04F(); virtual void Unk_050(); virtual void Unk_051(); virtual void Unk_052(); virtual void Unk_053();
    virtual void Unk_054(); virtual void Unk_055(); virtual void Unk_056(); virtual void Unk_057(); virtual void Unk_058(); virtual void Unk_059();
    virtual void Unk_05A(); virtual void Unk_05B(); virtual void Unk_05C(); virtual void Unk_05D(); virtual void Unk_05E(); virtual void Unk_05F();
    virtual void Unk_060(); virtual void Unk_061(); virtual void Unk_062(); virtual void Unk_063(); virtual void Unk_064(); virtual void Unk_065();
    virtual void Unk_066(); virtual void Unk_067(); virtual void Unk_068(); virtual void Unk_069(); virtual void Unk_06A(); virtual void Unk_06B();
    virtual void Unk_06C(); virtual void Unk_06D(); virtual void Unk_06E(); virtual void Unk_06F(); virtual void Unk_070(); virtual void Unk_071();
    virtual void Unk_072(); virtual void Unk_073(); virtual void Unk_074(); virtual void Unk_075(); virtual void Unk_076(); virtual void Unk_077();
    virtual void Unk_078(); virtual void Unk_079(); virtual void Unk_07A(); virtual void Unk_07B(); virtual void Unk_07C(); virtual void Unk_07D();
    virtual void Unk_07E(); virtual void Unk_07F(); virtual void Unk_080(); virtual void Unk_081(); virtual void Unk_082(); virtual void Unk_083();
    virtual void Unk_084(); virtual void Unk_085(); virtual void Unk_086(); virtual void Unk_087(); virtual void Unk_088(); virtual void Unk_089();
    virtual void Unk_08A(); virtual void Unk_08B(); virtual void Unk_08C(); virtual void Unk_08D(); virtual void Unk_08E(); virtual void Unk_08F();
    virtual void Unk_090(); virtual void Unk_091(); virtual void Unk_092(); virtual void Unk_093(); virtual void Unk_094(); virtual void Unk_095();
    virtual void Unk_096(); virtual void Unk_097(); virtual void Unk_098(); virtual void Unk_099(); virtual void Unk_09A(); virtual void Unk_09B();
    virtual void Unk_09C(); virtual void Unk_09D(); virtual void Unk_09E(); virtual void Unk_09F(); virtual void Unk_0A0(); virtual void Unk_0A1();
    virtual void Unk_0A2(); virtual void Unk_0A3(); virtual void Unk_0A4(); virtual void Unk_0A5(); virtual void Unk_0A6(); virtual void Unk_0A7();
    virtual void Unk_0A8(); virtual void Unk_0A9(); virtual void Unk_0AA(); virtual void Unk_0AB(); virtual void Unk_0AC(); virtual void Unk_0AD();
    virtual void Unk_0AE(); virtual void Unk_0AF(); virtual void Unk_0B0(); virtual void Unk_0B1(); virtual void Unk_0B2(); virtual void Unk_0B3();
    virtual void Unk_0B4(); virtual void Unk_0B5(); virtual void Unk_0B6(); virtual void Unk_0B7(); virtual void Unk_0B8(); virtual void Unk_0B9();
    virtual void Unk_0BA(); virtual void Unk_0BB(); virtual void Unk_0BC(); virtual void Unk_0BD(); virtual void Unk_0BE(); virtual void Unk_0BF();
    virtual void Unk_0C0(); virtual void Unk_0C1(); virtual void Unk_0C2(); virtual void Unk_0C3(); virtual void Unk_0C4(); virtual void Unk_0C5();
    virtual void Unk_0C6(); virtual void Unk_0C7(); virtual void Unk_0C8(); virtual void Unk_0C9(); virtual void Unk_0CA(); virtual void Unk_0CB();
    virtual void Unk_0CC(); virtual void Unk_0CD(); virtual void Unk_0CE(); virtual void Unk_0CF(); virtual void Unk_0D0(); virtual void Unk_0D1();
    virtual void Unk_0D2(); virtual void Unk_0D3(); virtual void Unk_0D4(); virtual void Unk_0D5(); virtual void Unk_0D6(); virtual void Unk_0D7();
    virtual void Unk_0D8(); virtual void Unk_0D9(); virtual void Unk_0DA(); virtual void Unk_0DB(); virtual void Unk_0DC(); virtual void Unk_0DD();
    virtual void Unk_0DE(); virtual void Unk_0DF(); virtual void Unk_0E0(); virtual void Unk_0E1(); virtual void Unk_0E2(); virtual void Unk_0E3();
    virtual void Unk_0E4(); virtual void Unk_0E5(); virtual void Unk_0E6(); virtual void Unk_0E7(); virtual void Unk_0E8(); virtual void Unk_0E9();
    virtual void Unk_0EA(); virtual void Unk_0EB(); virtual void Unk_0EC(); virtual void Unk_0ED(); virtual void Unk_0EE(); virtual void Unk_0EF();
    virtual void Unk_0F0(); virtual void Unk_0F1(); virtual void Unk_0F2(); virtual void Unk_0F3(); virtual void Unk_0F4(); virtual void Unk_0F5();
    virtual void Unk_0F6(); virtual void Unk_0F7(); virtual void Unk_0F8(); virtual void Unk_0F9(); virtual void Unk_0FA(); virtual void Unk_0FB();
    virtual void Unk_0FC(); virtual void Unk_0FD(); virtual void Unk_0FE(); virtual void Unk_0FF(); virtual void Unk_100(); virtual void Unk_101();
    virtual void Unk_102(); virtual void Unk_103(); virtual void Unk_104(); virtual void Unk_105(); virtual void Unk_106(); virtual void Unk_107();
    virtual void Unk_108(); virtual void Unk_109(); virtual void Unk_10A(); virtual void Unk_10B(); virtual void Unk_10C(); virtual void Unk_10D();
    virtual void Unk_10E(); virtual void Unk_10F(); virtual void Unk_110(); virtual void Unk_111(); virtual void Unk_112();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    OBJ_REFR data;              // +0xc0
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    ActorState actorState;      // +0x128
};

namespace CombatMathUtilities {
    class LineSegment {
    public:
        NiPoint3 Start;
        NiPoint3 End;
    };
    class Capsule {
    public:
        uint32_t unk00;
        LineSegment Segment;  // +0x4
        float fRadius;        // +0x20
    };
    void CreateCapsule(Actor* apActor, const NiPoint3& arLocation, Capsule& arCapsule, float afRadiusOffset);
    void CreateCapsule(Actor* apActor, Capsule& arCapsule, float afRadiusOffset);
}

// src: PC_PDB_2019 0x1408c8b50
void CombatMathUtilities::CreateCapsule(Actor* apActor, CombatMathUtilities::Capsule& arCapsule, float afRadiusOffset)
{
    if (apActor->actorState.eWeaponState - 2u <= 3u
        && (apActor->actorState.eSitSleepState == 6 || apActor->actorState.eSitSleepState == 8)
        && apActor->actorState.eWeaponState >= 4) {
        NiPoint3 headLocation = apActor->CalculateLOSLocation(LOS_LOCATION_HEAD);
        float fHeight = headLocation.z - apActor->data.location.z;
        CreateCapsule(apActor, headLocation - NiPoint3(0.0f, 0.0f, fHeight), arCapsule, afRadiusOffset);
    } else {
        CreateCapsule(apActor, apActor->data.location, arCapsule, afRadiusOffset);
    }
}
}   // namespace f4m_1408c8b50

// @f4 0x1408c8c20
namespace f4m_1408c8c20 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
class Actor;
struct ActorMethods {
  void *methods[199];
  float (*heading)(const Actor *);
};
class Actor {
public:
  ActorMethods *methods;
  float FUN_140d864d0() const;
  float FUN_140d86a10() const;
  float FUN_140d86820() const;
  float FUN_140d98240() const;
};
extern float DAT_143724320;
extern unsigned char DAT_145a5cfb8;
void FUN_1410b7880(float heading, float looking, NiPoint3 &out);
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
inline float ClampRadius(float r) { return r > 0.0001f ? r : 0.0001f; }
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment &operator=(const Segment &s) {
    start = s.start;
    direction = s.direction;
    lengthSquared = s.lengthSquared;
    return *this;
  }
  Segment(const NiPoint3 &from, const NiPoint3 &to) {
    start = from;
    direction = to - from;
    lengthSquared = direction.LengthSquared();
  }
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const NiPoint3 &from, const NiPoint3 &to, float r)
      : axis(from, to), radius(r) {}
};
// src: PC_PDB_2019 0x1408c8c20
void CreateCapsule(Actor *apActor, const NiPoint3 &arLocation,
                   Capsule &arCapsule, float afRadiusOffset) {
  float radius = apActor->FUN_140d864d0();
  float height = apActor->FUN_140d86a10();
  float lift = apActor->FUN_140d86820() > 0.0f ? DAT_143724320 : 0.0f;
  if (!(radius * 2.0f > height + lift)) {
    NiPoint3 from = arLocation + NiPoint3(0, 0, radius - lift);
    NiPoint3 to = arLocation + NiPoint3(0, 0, height - radius);
    arCapsule = Capsule(from, to, ClampRadius(radius + afRadiusOffset));
  } else {
    float half = (height + lift) * 0.5f;
    NiPoint3 center(arLocation.x, arLocation.y, arLocation.z + half);
    NiPoint3 headingVector;
    FUN_1410b7880(apActor->methods->heading(apActor), apActor->FUN_140d98240(),
                  headingVector);
    headingVector *= radius - half;
    arCapsule = Capsule(center - headingVector, center + headingVector,
                        ClampRadius(half + afRadiusOffset));
  }
}
} // namespace CombatMathUtilities
}   // namespace f4m_1408c8c20
