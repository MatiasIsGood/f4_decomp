// src/f4staging/f4blk_1410b0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"

// @f4 0x1410b2450
namespace f4m_1410b2450 {
extern __m128 DAT_142c4a520;
extern __m128 DAT_142c49380;
extern const __m128 DAT_142c48f60;

struct PackedFloat4 {
  __m128 value;
  PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
  operator __m128() const { return value; }
};

template <int order> static __m128 permute(PackedFloat4 v) {
  return _mm_shuffle_ps(v, v, order);
}

struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A() {}
  NiPoint3A &operator=(const NiPoint3A &p) {
    put(p.get());
    return *this;
  }
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
  NiPoint3A(__m128 p) { put(p); }
  NiPoint3 point() const { return *this; }
  __m128 get() const { return _mm_load_ps(&x); }
  void put(__m128 v) { _mm_store_ps(&x, v); }
  float squaredLength() const {
    PackedFloat4 squares = _mm_mul_ps(get(), get());
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    return _mm_cvtss_f32(sum);
  }
  NiPoint3A operator*(float f) const {
    return _mm_mul_ps(get(), _mm_set1_ps(f));
  }
  NiPoint3A operator/(float f) const {
    return _mm_mul_ps(get(), _mm_div_ps(DAT_142c48f60, _mm_set1_ps(f)));
  }
  NiPoint3A operator-(const NiPoint3A &p) const {
    return _mm_sub_ps(get(), p.get());
  }
  NiPoint3A &normalize() {
    __m128 direction = get();
    PackedFloat4 squares = _mm_mul_ps(direction, direction);
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    __m128 length = _mm_sqrt_ps(permute<0>(sum));
    __m128 unit = _mm_div_ps(direction, length);
    __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DAT_142c4a520);
    unit = _mm_and_ps(unit, nonzero);
    put(_mm_and_ps(unit, finite));
    return *this;
  }
  NiPoint3A crossFrom(const NiPoint3A &other) const {
    PackedFloat4 azxy = permute<0xd2>(get());
    PackedFloat4 byzx = permute<0xc9>(other.get());
    __m128 ayzx = permute<0xd2>(azxy);
    __m128 bzxy = permute<0xc9>(byzx);
    __m128 positive = _mm_mul_ps(azxy, byzx);
    __m128 negative = _mm_mul_ps(ayzx, bzxy);
    NiPoint3A result;
    result.put(_mm_and_ps(_mm_sub_ps(positive, negative), DAT_142c49380));
    return result;
  }
};

extern const NiPoint3 DAT_145c08da0, DAT_1438487c0;
extern float DAT_14371cec8, DAT_145ad87c8, DAT_1437cd13c, DAT_14371cee0;
struct ActorProcess {
  float FUN_140e73ad0() const;
};
struct TESObjectREFR;
struct ReferenceMethods {
  void *preceding[172];
  void (*GetLinearVelocity)(const TESObjectREFR *, NiPoint3 &);
};
struct TESObjectREFR {
  const ReferenceMethods *methods;
  char formData[0x1a - 8];
  unsigned char formType;
  char refData[0xd0 - 0x1b];
  NiPoint3 position;
};
struct Actor : TESObjectREFR {
  char actorData[0x300 - sizeof(TESObjectREFR)];
  ActorProcess *process;
};
void FUN_141c945f0(const NiPoint3 &, float, NiPoint3 &, int);
bool FUN_1410b5890(const TESObjectREFR *, const NiPoint3 &, NiPoint3 &, float);
void FUN_1410b2450(const TESObjectREFR *ref, float time, NiPoint3 &predicted) {
  predicted = ref->position;
  if (time > DAT_14371cec8) {
    NiPoint3A displacement(DAT_145c08da0);
    NiPoint3A velocity;
    ref->methods->GetLinearVelocity(ref, velocity);
    const Actor *actor =
        ref->formType == 0x41 ? static_cast<const Actor *>(ref) : 0;
    float turnRate =
        actor && actor->process ? -actor->process->FUN_140e73ad0() : 0.0f;
    float speedSquared = velocity.squaredLength();
    if (fabsf(turnRate) >= DAT_145ad87c8 && speedSquared >= DAT_1437cd13c) {
      NiPoint3A normal = NiPoint3A(DAT_1438487c0).crossFrom(velocity);
      normal.normalize();
      NiPoint3 radial = ((normal * sqrtf(speedSquared)) / turnRate).point();
      FUN_141c945f0(radial, turnRate * time, displacement, 2);
      displacement = displacement - NiPoint3A(radial);
    } else {
      displacement = velocity * time;
    }
    predicted += displacement.point();
    if (displacement.squaredLength() > DAT_14371cee0 * DAT_14371cee0 &&
        !FUN_1410b5890(ref, ref->position, predicted, 0.0f))
      predicted = ref->position;
  }
}
}   // namespace f4m_1410b2450

// @f4 0x1410b2710
namespace f4m_1410b2710 {
extern "C" bool FUN_1410b9200(void* self, float a);
extern "C" void FUN_1410b2450(void* self, float a, void* out);
extern "C" float DAT_14371cec8;

struct Cls_1410b2710 {
    uint8_t unk00[0xd0];
    float unk_d0;
    float unk_d4;
    float unk_d8;
};

extern "C" void FUN_1410b2710(Cls_1410b2710* self, float a, float* out)
{
    if (a < DAT_14371cec8) {
        out[0] = self->unk_d0;
        out[1] = self->unk_d4;
        out[2] = self->unk_d8;
        return;
    }
    void* rcx = nullptr;
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x1a) == 0x41) {
        rcx = self;
    }
    if (!FUN_1410b9200(rcx, a)) {
        FUN_1410b2450(self, a, out);
    }
}
}   // namespace f4m_1410b2710

// @f4 0x1410b27a0
namespace f4m_1410b27a0 {
// src: PC_PDB_2019 0x1410b27a0

extern float DAT_14371cec8;
extern float DAT_142c48d60;
extern float DAT_142c4b1f0;
extern float DAT_142c49ddc;
extern float DAT_142c49dd8;
extern float DAT_1437cd118;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& rhs) const {
        NiPoint3 out;
        out.x = x - rhs.x;
        out.y = y - rhs.y;
        out.z = z - rhs.z;
        return out;
    }
    float GetZAngleFromVector() const;
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A operator-(const NiPoint3A& rhs) const {
        NiPoint3A res;
        _mm_store_ps(&res.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
        return res;
    }
    float pad;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void Unk_8C();
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9A();
    virtual void Unk_9B();
    virtual void Unk_9C();
    virtual void Unk_9D();
    virtual void Unk_9E();
    virtual void Unk_9F();
    virtual void Unk_A0();
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void Unk_A7();
    virtual void Unk_A8();
    virtual void Unk_A9();
    virtual void Unk_AA();
    virtual void Unk_AB();
    virtual void Unk_AC();
    virtual void Unk_AD();
    virtual void Unk_AE();
    virtual void Unk_AF();
    virtual void Unk_B0();
    virtual void Unk_B1();
    virtual void Unk_B2();
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void Unk_B6();
    virtual void Unk_B7();
    virtual void Unk_B8();
    virtual void Unk_B9();
    virtual void Unk_BA();
    virtual void Unk_BB();
    virtual void Unk_BC();
    virtual void Unk_BD();
    virtual void Unk_BE();
    virtual void Unk_BF();
    virtual void Unk_C0();
    virtual void Unk_C1();
    virtual void Unk_C2();
    virtual void Unk_C3();
    virtual void Unk_C4();
    virtual void Unk_C5();
    virtual float Unk_C7();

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
    uint64_t unkc0;
    uint64_t unkc8;
    NiPoint3 location; // +0xd0
};

class Actor : public TESObjectREFR {
public:
    bool GetLookAtTarget(NiPoint3& arTarget) const;
    bool CanLookAtTarget() const;
    float GetTurningSpeed() const;
};

bool FUN_1410b9320(Actor* apActor, float afTime, NiPoint3& arLocation, NiPoint3* apOut);

class CombatUtilities {
public:
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static void CalculateAnticipatedLocationSimple(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static float CalculateAnticipatedLocationAndHeading(Actor* apActor, float afTime, NiPoint3& arLocation);
};

// src: PC_PDB_2019 0x1410b27a0
float CombatUtilities::CalculateAnticipatedLocationAndHeading(Actor* apActor, float afTime, NiPoint3& arLocation)
{
    if (afTime < DAT_14371cec8) {
        arLocation = apActor->location;
        return apActor->Unk_C7();
    }

    NiPoint3A lookAtTarget;
    if (apActor->GetLookAtTarget(lookAtTarget) && apActor->CanLookAtTarget()) {
        CalculateAnticipatedLocation(apActor, afTime, arLocation);
        NiPoint3A direction = lookAtTarget - arLocation;
        float heading = apActor->Unk_C7();
        float target;
        if (direction.x == 0.0f && direction.y == 0.0f) {
            target = heading;
        } else {
            target = direction.GetZAngleFromVector();
        }
        float diff = target - heading;
        float sign = 0.0f;
        if (diff != 0.0f) {
            sign = DAT_142c48d60;
            if (diff < 0.0f) {
                if (diff > DAT_142c49ddc) {
                    diff = -diff;
                    sign = DAT_142c4b1f0;
                } else {
                    diff += DAT_1437cd118;
                }
            } else if (diff > DAT_142c49dd8) {
                diff = DAT_1437cd118 - diff;
                sign = DAT_142c4b1f0;
            }
        }
        float absDiff = diff < 0.0f ? -diff : diff;
        float maxTurn = apActor->GetTurningSpeed() * afTime;
        if (absDiff >= maxTurn) {
            absDiff = maxTurn;
        }
        return absDiff * sign + heading;
    }

    {
    NiPoint3 lookatVec;
    if (FUN_1410b9320(apActor, afTime, arLocation, &lookatVec)) {
        if (lookatVec.x != 0.0f || lookatVec.y != 0.0f) {
            return lookatVec.GetZAngleFromVector();
        }
    } else {
        CalculateAnticipatedLocationSimple(apActor, afTime, arLocation);
    }
    }
    return apActor->Unk_C7();
}
}   // namespace f4m_1410b27a0

// @f4 0x1410b29c0
namespace f4m_1410b29c0 {
class NiPoint2 { public: float x,y; };
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  void Set(const NiPoint3 &p) {x=p.x;y=p.y;z=p.z;}
};
struct ActorState {
  void **methods;
  float EyeHeight() { typedef float (*GetHeight)(ActorState *); return reinterpret_cast<GetHeight>(methods[16])(this); }
};
struct TESRace {char raceForm[0x1a0]; unsigned flags;bool HasFlag(unsigned bit) {return ((flags>>bit)&1)!=0;} };
class TESObjectREFR {
public:
  void **methods; char refState[0xd0-8]; NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  char actorBases[0x128-0xe0]; ActorState state;
  char actorData[0x418-0x130]; TESRace *pRace;
  float Heading() {typedef float (*GetHeading)(Actor*);return reinterpret_cast<GetHeading>(methods[199])(this);}
};
extern NiPoint3 DAT_145c08da0;
extern NiPoint2 DAT_145c08fd8;
extern float DAT_14371cec8,DAT_142c49ddc,DAT_142c49dd8,DAT_1437cd118;
extern class NiPoint3 & FUN_140d70650(Actor const *self, class NiPoint3 & arRotation);
extern bool FUN_140db6de0(Actor const *self, float & arfHeading, float & arfLooking);
extern bool FUN_140dafc50(Actor const *self, class NiPoint3 & arPoint);
extern bool FUN_140dafbe0(Actor const *self);
extern void FUN_1410b2710(class TESObjectREFR * apRef, float afTime, class NiPoint3 & arLocation);
extern void FUN_1410b8990(class NiPoint3 const & arVector, float & arfHorizontalAngle, float & arfVerticalAngle);
extern void FUN_1410b2450(class TESObjectREFR * apRef, float afTime, class NiPoint3 & arLocation);
extern bool FUN_140db7880(Actor const *self, float & arfHeadingMaxLeft, float & arfHeadingMaxRight, float & arfLookingMaxDown, float & arfLookingMaxUp);
extern float FUN_141b8f780(NiPoint3 const *self);
extern bool FUN_140daf800(Actor const *self);
extern float FUN_140d86fd0(Actor const *self);
extern void FUN_140ca6870(class NiPoint3 const & arActorRotation, class NiPoint3 & arVector);
extern bool FUN_1410b9320(Actor *,float,NiPoint3 &,NiPoint3 &);
class CombatUtilities {
public:
  static void CalculateAnticipatedLocationAndAim(Actor *,float,NiPoint3 &,NiPoint3 &,NiPoint2 &);
};
// src: PC_PDB_2019 0x1410b29c0
void CombatUtilities::CalculateAnticipatedLocationAndAim(Actor *apActor,float afTime,NiPoint3 &arLocation,NiPoint3 &arRotation,NiPoint2 &arAimAngles) {
  arRotation.x=DAT_145c08da0.x;arRotation.y=DAT_145c08da0.y;arRotation.z=DAT_145c08da0.z;
  arAimAngles=DAT_145c08fd8;
  if(afTime<DAT_14371cec8) {
    arLocation.x=apActor->location.x;arLocation.y=apActor->location.y;arLocation.z=apActor->location.z;
    FUN_140d70650(apActor,arRotation);
    FUN_140db6de0(apActor,arAimAngles.x,arAimAngles.y);
    return;
  }
  NiPoint3A lookAtTarget;
  bool hasTarget=FUN_140dafc50(apActor,lookAtTarget);
  bool canLook=hasTarget && FUN_140dafbe0(apActor);
  if(canLook) FUN_1410b2710(apActor,afTime,arLocation);
  else {
    NiPoint3 direction;
    if(FUN_1410b9320(apActor,afTime,arLocation,direction)) {
      float fignore;
      FUN_1410b8990(direction,arRotation.z,apActor->pRace->HasFlag(3)?arRotation.x:fignore);
    } else {
      FUN_1410b2450(apActor,afTime,arLocation);FUN_140d70650(apActor,arRotation);
    }
  }
  if(!hasTarget) return;
  NiPoint3A lookAtVec;
  lookAtVec.Set(arLocation);
  _mm_store_ps(&lookAtVec.x,_mm_sub_ps(_mm_load_ps(&lookAtTarget.x),_mm_load_ps(&lookAtVec.x)));
  lookAtVec.z-=apActor->state.EyeHeight();
  NiPoint2 maxAimHeadingAngles,maxAimLookingAngles;
  bool canAim=FUN_140db7880(apActor,maxAimHeadingAngles.x,maxAimHeadingAngles.y,maxAimLookingAngles.x,maxAimLookingAngles.y);
  if(canLook) {
    float heading=apActor->Heading();
    float target=(lookAtVec.x!=0 || lookAtVec.y!=0)?FUN_141b8f780(&lookAtVec):heading;
    float delta=target-heading,sign=0;
    if(delta!=0) {
      sign=1;
      if(delta<0) {
        if(delta>DAT_142c49ddc) {delta=-delta;sign=-1;}
        else delta+=DAT_1437cd118;
      } else if(delta>DAT_142c49dd8) {delta=DAT_1437cd118-delta;sign=-1;}
    }
    delta=fabsf(delta);
    if(!FUN_140daf800(apActor) && delta <= (sign<0?maxAimHeadingAngles.x:maxAimHeadingAngles.y))
      FUN_140d70650(apActor,arRotation);
    else {
      float maxTurn=FUN_140d86fd0(apActor)*afTime;
      arRotation.z=heading+sign*(delta<maxTurn?delta:maxTurn);
    }
  }
  if(canAim) {
    NiPoint3 direction;
    direction.x=lookAtVec.x;direction.y=lookAtVec.y;direction.z=lookAtVec.z;
    FUN_140ca6870(arRotation,direction);
    FUN_1410b8990(direction,arAimAngles.x,arAimAngles.y);
    {float low=-maxAimHeadingAngles.x, high=maxAimHeadingAngles.y;float &value=arAimAngles.x;if(value>high) value=high;else if(value<low) value=low;}
    {float low=-maxAimLookingAngles.x, high=maxAimLookingAngles.y;float &value=arAimAngles.y;if(value>high) value=high;else if(value<low) value=low;}
  }
}
}   // namespace f4m_1410b29c0
