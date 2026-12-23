// src/f4staging/f4blk_1424c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <string.h>

// @f4 0x1424cb020
namespace f4m_1424cb020 {
struct Counted_1424cb020 {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Assigns a reference-counted pointer to the member at +0x30: takes a reference on the new object and releases the
// old one (the last reference destroys it).
void FUN_1424cb020(char* object, Counted_1424cb020* const* source)
{
    Counted_1424cb020* incoming = *source;
    Counted_1424cb020* old = *reinterpret_cast<Counted_1424cb020**>(object + 0x30);
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *reinterpret_cast<Counted_1424cb020**>(object + 0x30) = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeletingDestructor(1);
        }
    }
}
}   // namespace f4m_1424cb020

// @f4 0x1424cb060
namespace f4m_1424cb060 {
struct Source_1424cb060 {
    virtual void Unused0();
    virtual void Unused1();
    virtual uint32_t GetId();
};

uint32_t FUN_142534e90();

// Answers whether the object's source (+0x30) reports the id FUN_142534e90 returns.
bool FUN_1424cb060(char* object)
{
    Source_1424cb060* source = *reinterpret_cast<Source_1424cb060**>(object + 0x30);
    if (source) {
        uint32_t id = source->GetId();
        if (id == FUN_142534e90()) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1424cb060

// @f4 0x1424cb0a0
namespace f4m_1424cb0a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual unsigned char vf10(void*);
};

struct Object3
{
    uint8_t pad0[0x30];
    Object5* m30; // +0x30
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);
void* FUN_142488da0(void*, void*);
void* FUN_1424891c0(void*);
void* FUN_1424892e0(void*, void*);
Object4* FUN_142534da0(void*, void*);

void FUN_1424cb0a0(Object3* apArg1, Object* apArg2)
{
    unsigned char tmp[48];
    FUN_142488da0(tmp, apArg2);
    if (apArg2->m0 != 0)
    {
        unsigned char result2 = apArg2->m0->vf10(tmp);
        if (result2 != 0)
        {
            FUN_1424892e0(apArg1, tmp);
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* result5 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x20, 0, 0);
        Object4* value7 = (Object4*)result5;
        if (result5 != 0)
        {
            Object4* result6 = (Object4*)(FUN_142534da0(result5, apArg2));
            value7 = result6;
        }
        if ((void*)value7 != (void*)apArg1->m30)
        {
            Object5* value9 = apArg1->m30;
            if (value7 != 0)
            {
                void* value8 = apArg1->m30;
                _InterlockedIncrement((long*)&value7->m8);
                value9 = (Object5*)value8;
            }
            apArg1->m30 = (Object5*)value7;
            if (value9 != 0)
            {
                if (_InterlockedDecrement((long*)&value9->m8) == 0)
                {
                    value9->vf0(1);
                }
            }
        }
    }
    FUN_1424891c0(tmp);
}
}   // namespace f4m_1424cb0a0

// @f4 0x1424cb170
namespace f4m_1424cb170 {
struct Object_1424cb170
{
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Source_1424cb170
{
    char pad00[0x30];
    Object_1424cb170* object;       // 0x30

    bool FUN_1424cb170(Object_1424cb170** out);
};

bool Source_1424cb170::FUN_1424cb170(Object_1424cb170** out)
{
    Object_1424cb170* newObj = object;
    if (newObj)
    {
        Object_1424cb170* old = *out;
        if (newObj != old)
        {
            _InterlockedIncrement(&newObj->refCount);
            *out = newObj;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1424cb170

// @f4 0x1424cb200
namespace f4m_1424cb200 {
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;
extern "C" void FUN_1424ea800(void* a, void* b, void* c, uint8_t d);

struct Cls_1424cb200 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20(void* out);
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48(void* out);
};

extern "C" void FUN_1424cb200(Cls_1424cb200* self, void* arg, uint8_t flag)
{
    float a = DAT_145c08da0;
    float b = DAT_145c08da4;
    float c = DAT_145c08da8;
    float out1[3];
    out1[0] = a;
    out1[1] = b;
    out1[2] = c;
    self->vf20(out1);

    float a2 = DAT_145c08da0;
    float b2 = DAT_145c08da4;
    float c2 = DAT_145c08da8;
    float out2[3];
    out2[0] = a2;
    out2[1] = b2;
    out2[2] = c2;
    self->vf48(out2);

    FUN_1424ea800(out1, out2, arg, flag);
}
}   // namespace f4m_1424cb200

// @f4 0x1424cb2c0
namespace f4m_1424cb2c0 {
struct PackedRow {
  __m128 lanes;
  PackedRow() {}
  PackedRow(__m128 v) : lanes(v) {}
  PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
  template <int N> PackedRow splat() const {
    return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
  }
};

struct PackedBasis {
  PackedRow x, y, z;
};
struct MatrixRow {
  float x, y, z, w;
};
struct __declspec(align(16)) NiMatrix3 {
  MatrixRow rows[3];
  bool FUN_141b926f0(float &, float &, float &) const;
  void FUN_141b92840(float z, float x, float y);
  PackedBasis multiply(const NiMatrix3 &base) const {
    PackedBasis result;
    PackedRow baseX = _mm_load_ps(&base.rows[0].x);
    PackedRow baseY = _mm_load_ps(&base.rows[1].x);
    PackedRow baseZ = _mm_load_ps(&base.rows[2].x);
    PackedRow rowX = _mm_load_ps(&rows[0].x);
    PackedRow rowY = _mm_load_ps(&rows[1].x);
    PackedRow splatxx = rowX.splat<0>();
    PackedRow splatxy = rowX.splat<1>();
    PackedRow splatxz = rowX.splat<2>();
    PackedRow xx = baseX * splatxx;
    PackedRow xy = baseY * splatxy;
    PackedRow xz = baseZ * splatxz;
    result.x = _mm_add_ps(_mm_add_ps(xx.lanes, xy.lanes), xz.lanes);
    PackedRow yx = baseX * rowY.splat<0>();
    PackedRow yy = baseY * rowY.splat<1>();
    PackedRow yz = baseZ * rowY.splat<2>();
    result.y = _mm_add_ps(_mm_add_ps(yx.lanes, yy.lanes), yz.lanes);
    PackedRow rowZ = _mm_load_ps(&rows[2].x);
    PackedRow zx = baseX * rowZ.splat<0>();
    PackedRow zy = baseY * rowZ.splat<1>();
    PackedRow zz = baseZ * rowZ.splat<2>();
    result.z = _mm_add_ps(_mm_add_ps(zx.lanes, zy.lanes), zz.lanes);
    return result;
  }
  void set(const PackedBasis &basis) {
    rows[0].x = basis.x.lanes.m128_f32[0];
    rows[0].y = basis.x.lanes.m128_f32[1];
    rows[0].z = basis.x.lanes.m128_f32[2];
    rows[0].w = basis.x.lanes.m128_f32[3];
    rows[1].x = basis.y.lanes.m128_f32[0];
    rows[1].y = basis.y.lanes.m128_f32[1];
    rows[1].z = basis.y.lanes.m128_f32[2];
    rows[1].w = basis.y.lanes.m128_f32[3];
    rows[2].x = basis.z.lanes.m128_f32[0];
    rows[2].y = basis.z.lanes.m128_f32[1];
    rows[2].z = basis.z.lanes.m128_f32[2];
    rows[2].w = basis.z.lanes.m128_f32[3];
  }
};

struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
extern const NiPoint3 DAT_145c08da0;
struct BSPathingLocation;
struct IMovementState {
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const = 0;
  virtual void DoGetPathingLocation(BSPathingLocation &) const = 0;
  virtual void DoGetLocation(NiPoint3 &) const = 0;
  virtual void DoGetEulerAngles(NiPoint3 &) const = 0;
  virtual float DoGetMovementSpeed() const = 0;
  virtual float DoGetAnimationSpeed() const = 0;
  virtual float DoGetCurrentSpeed() const = 0;
  virtual void DoGetRotationSpeed(NiPoint3 &) const = 0;
  virtual void DoGetMovementRotation(NiPoint3 &) const = 0;
};
void FUN_1424cb2c0(const IMovementState *state, NiPoint3 &angles,
                   bool yawOnly) {
  angles = DAT_145c08da0;
  NiPoint3 orientation = DAT_145c08da0;
  state->DoGetEulerAngles(orientation);
  NiPoint3 movement = DAT_145c08da0;
  if (!yawOnly || state->DoGetMovementSpeed() >= 5.0f)
    state->DoGetMovementRotation(movement);
  if (yawOnly) {
    angles.z = orientation.z + movement.z;
  } else {
    NiMatrix3 basis, offset, combined;
    basis.FUN_141b92840(orientation.z, orientation.x, orientation.y);
    offset.FUN_141b92840(movement.z, movement.x, movement.y);
    combined.set(offset.multiply(basis));
    combined.FUN_141b926f0(angles.z, angles.x, angles.y);
  }
}
}   // namespace f4m_1424cb2c0

// @f4 0x1424cb530
namespace f4m_1424cb530 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Vec3_1424cb530 {
    float x;
    float y;
    float z;
};

struct Obj_1424cb530 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(Vec3_1424cb530*);
    virtual float v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(Vec3_1424cb530*);
};

float FUN_1424cb530(Obj_1424cb530* pThis) {
    Vec3_1424cb530 a;
    a.x = DAT_145c08da0;
    a.y = DAT_145c08da4;
    a.z = DAT_145c08da8;
    if (pThis->v5() >= 5.0f) {
        pThis->v9(&a);
    }
    Vec3_1424cb530 b;
    pThis->v4(&b);
    return b.z + a.z;
}
}   // namespace f4m_1424cb530

// @f4 0x1424cb5b0
namespace f4m_1424cb5b0 {
struct Point_1424cb5b0 {
    float x;
    float y;
    float z;
};

struct Self_1424cb5b0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void GetPoint(Point_1424cb5b0* point);
};

void FUN_1424e9d80(float z, float x, float y, void* target);

// Reads the object's point (its fifth virtual function) and hands z, x and y with the target to FUN_1424e9d80.
void FUN_1424cb5b0(Self_1424cb5b0* object, void* target)
{
    Point_1424cb5b0 point;
    object->GetPoint(&point);
    FUN_1424e9d80(point.z, point.x, point.y, target);
}
}   // namespace f4m_1424cb5b0

// @f4 0x1424cb5f0
namespace f4m_1424cb5f0 {
// Interface whose first three virtual slots are not used by this function.
class VectorSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void FillPosition(float* vector);
    virtual void FillDirection(float* vector);
};

struct VectorTarget {
    unsigned char prefix[0x30];
    float position[3];
    float field_3c;
};

void FUN_1424e9d80(float first, float second, float third, VectorTarget* target);

// Reads the position into the target, takes the direction from the source, passes both on, and sets the target's scale to one.
void FUN_1424cb5f0(VectorSource* source, VectorTarget* target)
{
    float direction[3];
    source->FillPosition(target->position);
    source->FillDirection(direction);
    FUN_1424e9d80(direction[2], direction[0], direction[1], target);
    target->field_3c = 1.0f;
}
}   // namespace f4m_1424cb5f0

// @f4 0x1424cb650
namespace f4m_1424cb650 {
extern const __m128 DAT_142c49190;   // -0.0f in every lane
extern const __m128 DAT_142c5aed0;   // (0.0f, 0.0f, 1.0f, 0.0f)
extern const __m128 DAT_142c5af30;   // (-1.0f, 1.0f, 1.0f, 1.0f)

namespace DirectX
{
    void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

// src: PDB 1.10.155
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155
struct NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

// The movement state's vtable as this function dispatches it; slot 4 (+0x20) is DoGetEulerAngles.
// src: PDB 1.10.155
struct IMovementStateVtbl
{
    virtual ~IMovementStateVtbl();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void DoGetEulerAngles(NiPoint3& arEulerAngles) const;
};


// src: PC_PDB_2019 0x1424cb650
void FUN_1424cb650(const IMovementStateVtbl* thisPtr, NiMatrix3& arRetRotation)
{
    NiPoint3 euler;
    thisPtr->DoGetEulerAngles(euler);

    float fSinZ;
    float fCosZ;
    DirectX::XMScalarSinCos(&fSinZ, &fCosZ, -euler.z);

    __m128 kRow0 = _mm_unpacklo_ps(_mm_set_ss(fCosZ), _mm_set_ss(fSinZ));
    __m128 kRow1 = _mm_mul_ps(_mm_shuffle_ps(kRow0, kRow0, 0xE1), DAT_142c5af30);
    __m128 kRow2 = DAT_142c5aed0;

    _mm_store_ps(&arRetRotation.m_pEntry[0].x, kRow0);
    _mm_store_ps(&arRetRotation.m_pEntry[1].x, kRow1);
    _mm_store_ps(&arRetRotation.m_pEntry[2].x, kRow2);
}
}   // namespace f4m_1424cb650

// @f4 0x1424cb6d0
namespace f4m_1424cb6d0 {
struct Self_1424cb6d0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Fill(void* target);
};

void FUN_1424cb650(Self_1424cb6d0* object, void* record);

// Lets the object fill the record's part at +0x30, completes the record with FUN_1424cb650 and sets its float at
// +0x3C to 1.
void FUN_1424cb6d0(Self_1424cb6d0* object, char* record)
{
    object->Fill(record + 0x30);
    FUN_1424cb650(object, record);
    *reinterpret_cast<float*>(record + 0x3C) = 1.0f;
}
}   // namespace f4m_1424cb6d0

// @f4 0x1424cb710
namespace f4m_1424cb710 {
struct MovementSpeedData {
    float speeds[28];

    MovementSpeedData() {
        for (int i = 0; i < 28; ++i) {
            speeds[i] = 0.0f;
        }
    }
};

struct IMovementState {
    virtual void VFunc00();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual void VFunc20();
    virtual void VFunc28();
    virtual void VFunc30();
    virtual void VFunc38();
    virtual void VFunc40();
    virtual void VFunc48();
    virtual bool DoGetMovementSpeeds(MovementSpeedData& outData) const;

    float GetMinSpeed() const;
};

// src: PC_PDB_2019 0x1424cb710
float IMovementState::GetMinSpeed() const
{
    MovementSpeedData data;
    if (DoGetMovementSpeeds(data)) {
        return data.speeds[9];
    }
    return 0.0f;
}
}   // namespace f4m_1424cb710

// @f4 0x1424cb760
namespace f4m_1424cb760 {
struct MovementSpeeds
{
    float values[28];
    MovementSpeeds() { for (int i = 0; i < 28; i++) values[i] = 0.0f; }
};

class IMovementInterface
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual bool GetMaxSpeeds(MovementSpeeds& speeds) const;   // 0x50
};

struct IMovementState : IMovementInterface
{
    float GetMaxSpeed() const;
};

// src: PC_PDB_2019 0x1424cb760
float IMovementState::GetMaxSpeed() const
{
    MovementSpeeds maxSpeeds;
    if (GetMaxSpeeds(maxSpeeds))
        return maxSpeeds.values[10];
    return 0.0f;
}
}   // namespace f4m_1424cb760

// @f4 0x1424cb7b0
namespace f4m_1424cb7b0 {
struct Color
{
    float red;
    float green;
    float blue;
};

struct ColorChannel
{
    float samples[4];
};

struct ColorRamp
{
    static const size_t channelsOffset = 0x40;

    const ColorChannel* Channels() const
    {
        return reinterpret_cast<const ColorChannel*>(reinterpret_cast<const char*>(this) + channelsOffset);
    }

    void Sample(uint32_t index, Color& color) const
    {
        const ColorChannel* channels = Channels();
        memcpy(&color.red, &channels[0].samples[index], sizeof(float));
        memcpy(&color.green, &channels[1].samples[index], sizeof(float));
        memcpy(&color.blue, &channels[2].samples[index], sizeof(float));
    }
};

struct ColorSource
{
    typedef bool (*EndpointQuery)(const ColorSource*);
    typedef float (*ValueQuery)(const ColorSource*);
    static const size_t endpointSlot = 31;
    static const size_t valueSlot = 5;

    const void* const* dispatch;

    float Value() const
    {
        return reinterpret_cast<ValueQuery>(dispatch[valueSlot])(this);
    }

    void FUN_1424cb7b0(const ColorRamp& ramp, Color& output) const;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void FUN_1424eb210(float value, const ColorRamp& ramp, Color& output);

void ColorSource::FUN_1424cb7b0(const ColorRamp& ramp, Color& output) const
{
    const void* const* operations = dispatch;
    output.red = DAT_145c08da0;
    output.green = DAT_145c08da4;
    output.blue = DAT_145c08da8;
    if (reinterpret_cast<EndpointQuery>(operations[endpointSlot])(this))
        ramp.Sample(3, output);
    else if (Value() >= 5.0f)
        return FUN_1424eb210(Value(), ramp, output);
    else
        ramp.Sample(0, output);
}
}   // namespace f4m_1424cb7b0

// @f4 0x1424cba60
namespace f4m_1424cba60 {
// src: reasoned name (Havok behavior predicate wrapper); lets the object fill
// a value buffer, then validates that value against a reference.

extern "C" bool FUN_1424ea5a0(const void* value);

struct ValueOwner
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual bool Check(void* value) const;  // 0x50
};

bool FUN_1424cba60(ValueOwner* self)
{
    unsigned long buffer[0x1c];
    __stosd(buffer, 0, 0x1c);
    if (self->Check(buffer) && FUN_1424ea5a0(buffer))
        return true;
    return false;
}
}   // namespace f4m_1424cba60

// @f4 0x1424cbac0
namespace f4m_1424cbac0 {
extern const float DAT_142c4b1b8;  // a float threshold

struct Self_1424cbac0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual float GetValue();
};

// Answers whether the value the object reports (its virtual function at +0x28) reaches the threshold DAT_142c4b1b8.
bool FUN_1424cbac0(Self_1424cbac0* object)
{
    return object->GetValue() >= DAT_142c4b1b8;
}
}   // namespace f4m_1424cbac0

// @f4 0x1424cbae0
namespace f4m_1424cbae0 {
extern const float DAT_142c4b1b8;  // a float threshold

struct Self_1424cbae0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual float GetValue();
};

// Answers whether the value the object reports (its virtual function at +0x38) reaches the threshold DAT_142c4b1b8.
bool FUN_1424cbae0(Self_1424cbae0* object)
{
    return object->GetValue() >= DAT_142c4b1b8;
}
}   // namespace f4m_1424cbae0

// @f4 0x1424cbb00
namespace f4m_1424cbb00 {
namespace Movement {
    // LoadMaxSpeeds reads seven groups of four floats. ModifyRunTranslationSpeeds
    // uses columns 1 and 2 for walk and run in the four translation directions.
    struct MaxSpeeds {
        enum { backwards = 3, walk = 1, run = 2 };
        MaxSpeeds() {
            for (unsigned direction = 0; direction < 7; ++direction)
                for (unsigned gait = 0; gait < 4; ++gait)
                    speed[direction][gait] = 0.0f;
        }
        float speed[7][4];
    };
}

class NiPoint3;
class BSPathingLocation;

struct IMovementInterface {
    virtual ~IMovementInterface();
};

// The Actor and MovementStateTweener interface tables establish the order.
// The two scalar query names below give their slot rather than guessing units.
struct IMovementState : IMovementInterface {
    virtual uint32_t QueryFormID() const = 0;
    virtual void QueryPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual float QueryScalar06() const = 0;
    virtual float QueryScalar07() const = 0;
    virtual void DoGetRotationSpeed(NiPoint3&) const = 0;
    virtual void DoGetMovementRotation(NiPoint3&) const = 0;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds&) const = 0;

    bool CanMoveBackwards() const;
};

// src: PC_PDB_2019 0x1424cbb00
bool IMovementState::CanMoveBackwards() const
{
    Movement::MaxSpeeds speeds;
    return DoGetCurrentMaxSpeeds(speeds) &&
        (speeds.speed[Movement::MaxSpeeds::backwards][Movement::MaxSpeeds::walk] >= 5.0f ||
         speeds.speed[Movement::MaxSpeeds::backwards][Movement::MaxSpeeds::run] >= 5.0f);
}
}   // namespace f4m_1424cbb00

// @f4 0x1424cbb70
namespace f4m_1424cbb70 {
struct Self_1424cbb70 {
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
    virtual uint32_t GetState();
};

// Answers whether the state the object reports (its virtual function at +0xA8) is at most 2.
bool FUN_1424cbb70(Self_1424cbb70* object)
{
    return object->GetState() <= 2;
}
}   // namespace f4m_1424cbb70

// @f4 0x1424cbb90
namespace f4m_1424cbb90 {
struct Self_1424cbb90 {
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
    virtual int32_t GetState();
};

// Answers whether the state the object reports (its virtual function at +0xA8) is between 3 and 6.
bool FUN_1424cbb90(Self_1424cbb90* object)
{
    int32_t state = object->GetState();
    return state >= 3 && state <= 6;
}
}   // namespace f4m_1424cbb90

// @f4 0x1424cbbc0
namespace f4m_1424cbbc0 {
struct ProbeResult_1424cbbc0 {
    uint32_t unk00[0x1c];
};

struct ProbeSource_1424cbbc0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool unk50(ProbeResult_1424cbbc0* result);
};

float FUN_1424eb0e0(float value, ProbeResult_1424cbbc0* result);

float FUN_1424cbbc0(ProbeSource_1424cbbc0* source, float value)
{
    ProbeResult_1424cbbc0 result;
    for (uint32_t i = 0; i < 0x1c; ++i)
        result.unk00[i] = 0;

    if (source->unk50(&result))
        return FUN_1424eb0e0(value, &result);
    return 0.0f;
}
}   // namespace f4m_1424cbbc0

// @f4 0x1424cbc30
namespace f4m_1424cbc30 {
// FUN_1424cbc30: evaluates a value at a_time from the object's curve: fills a zeroed curve
// description (slot 10) and, when that succeeds, samples it with the object's mode flag
// (slot 31); returns 0 otherwise.

struct CurveInfo
{
    unsigned int data[0x1c];
};

float FUN_1424eb130(float a_time, CurveInfo* a_info, bool a_mode);

class CurveSource
{
public:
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
    virtual bool GetCurveInfo(CurveInfo* a_info);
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
    virtual bool GetMode();

    float FUN_1424cbc30(float a_time);
};

float CurveSource::FUN_1424cbc30(float a_time)
{
    CurveInfo info;
    __stosd(reinterpret_cast<unsigned long*>(info.data), 0, 0x1c);
    float value;
    if (GetCurveInfo(&info)) {
        value = FUN_1424eb130(a_time, &info, GetMode());
    } else {
        value = 0.0f;
    }
    return value;
}
}   // namespace f4m_1424cbc30

// @f4 0x1424cbcb0
namespace f4m_1424cbcb0 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Obj {
    void** vtable;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Scratch {
    uint32_t data[28];
};

void FUN_1424eb280(float value, Scratch* scratch, Vec3* out);

void FUN_1424cbcb0(Obj* self, float value, Vec3* out)
{
    Scratch scratch;
    for (int i = 0; i < 28; i++) {
        scratch.data[i] = 0;
    }
    out->x = DAT_145c08da0;
    out->y = DAT_145c08da4;
    out->z = DAT_145c08da8;
    bool ok = ((bool (*)(Obj*, Scratch*))self->vtable[10])(self, &scratch);
    if (ok) {
        FUN_1424eb280(value, &scratch, out);
    }
}
}   // namespace f4m_1424cbcb0

// @f4 0x1424cbd50
namespace f4m_1424cbd50 {
struct ProbeResult_1424cbd50 {
    uint32_t unk00[0x1c];
};

struct ProbeSource_1424cbd50 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool unk50(ProbeResult_1424cbd50* result);
};

float FUN_1424eb320(float value, ProbeResult_1424cbd50* result);

float FUN_1424cbd50(ProbeSource_1424cbd50* source, float value)
{
    ProbeResult_1424cbd50 result;
    for (uint32_t i = 0; i < 0x1c; ++i)
        result.unk00[i] = 0;

    if (source->unk50(&result))
        return FUN_1424eb320(value, &result);
    return 0.0f;
}
}   // namespace f4m_1424cbd50

// @f4 0x1424cbdc0
namespace f4m_1424cbdc0 {
struct Data_1424cbdc0
{
    uint32_t words[28];
};

struct Target_1424cbdc0;

float FUN_1424eb330(float first, float value, Data_1424cbdc0* data);

class Owner_1424cbdc0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual float GetTarget();      // slot 5 (+0x28)
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual bool Fill(Data_1424cbdc0* data);    // slot 10 (+0x50)

    float FUN_1424cbdc0(float value);
};

float Owner_1424cbdc0::FUN_1424cbdc0(float value)
{
    Data_1424cbdc0 data;
    for (int i = 0; i < 28; ++i) data.words[i] = 0;
    if (Fill(&data))
        return FUN_1424eb330(GetTarget(), value, &data);
    return 0.0f;
}
}   // namespace f4m_1424cbdc0

// @f4 0x1424cbe40
namespace f4m_1424cbe40 {
namespace Movement
{
struct MaxSpeeds
{
    float values[28];
    MaxSpeeds() { for (int i = 0; i < 28; i++) values[i] = 0.0f; }
};
}

namespace MovementUtils
{
float DenormalizeAngleAcceleration(float afValue, float afAcceleration, const Movement::MaxSpeeds& maxSpeeds);
}

class IMovementInterface
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual float GetAngleValue() const;   // 0x28
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds& speeds) const;   // 0x50
};

struct IMovementState : IMovementInterface
{
    float DenormalizeAngleAcceleration(float afAcceleration) const;
};

// src: PC_PDB_2019 0x1424cbe40
float IMovementState::DenormalizeAngleAcceleration(float afAcceleration) const
{
    Movement::MaxSpeeds maxSpeeds;
    if (GetMaxSpeeds(maxSpeeds))
        return MovementUtils::DenormalizeAngleAcceleration(GetAngleValue(), afAcceleration, maxSpeeds);
    return 0.0f;
}
}   // namespace f4m_1424cbe40

// @f4 0x1424cbec0
namespace f4m_1424cbec0 {
class NullMovementState;

int FUN_1424cbec0(const NullMovementState*)
{
    return 0;
}
}   // namespace f4m_1424cbec0

// @f4 0x1424cbed0
namespace f4m_1424cbed0 {
struct NullMovementState;

// src: RTTI (slot 2 of NullMovementState's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_1424cbed0(NullMovementState* object)
{
}
}   // namespace f4m_1424cbed0

// @f4 0x1424cbee0
namespace f4m_1424cbee0 {
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

void FUN_1424cbee0(void* unused_rcx, float* out_ptr)
{
    float val0 = DAT_145c08da0;
    out_ptr[0] = val0;
    float val1 = DAT_145c08da4;
    out_ptr[1] = val1;
    float val2 = DAT_145c08da8;
    out_ptr[2] = val2;
}
}   // namespace f4m_1424cbee0

// @f4 0x1424cbf10
namespace f4m_1424cbf10 {
// src: RTTI
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern NiPoint3 DAT_145c08da0; // the stored point

struct Object_1424cbf10
{
    void FUN_1424cbf10(NiPoint3& point) const;
};

// Copies the stored point out.
void Object_1424cbf10::FUN_1424cbf10(NiPoint3& point) const
{
    point = DAT_145c08da0;
}
}   // namespace f4m_1424cbf10

// @f4 0x1424cbf40
namespace f4m_1424cbf40 {
float FUN_1424cbf40()
{
    return 0.0f;
}
}   // namespace f4m_1424cbf40

// @f4 0x1424cbf50
namespace f4m_1424cbf50 {
// Always returns zero.
float FUN_1424cbf50()
{
    return 0.0f;
}
}   // namespace f4m_1424cbf50

// @f4 0x1424cbf60
namespace f4m_1424cbf60 {
float FUN_1424cbf60()
{
    return 0.0f;
}
}   // namespace f4m_1424cbf60

// @f4 0x1424cbf70
namespace f4m_1424cbf70 {
extern "C" float DAT_145c08da0;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

void FUN_1424cbf70(void* unused_rcx, float* out_ptr)
{
    float val0 = DAT_145c08da0;
    out_ptr[0] = val0;
    float val1 = DAT_145c08da4;
    out_ptr[1] = val1;
    float val2 = DAT_145c08da8;
    out_ptr[2] = val2;
}
}   // namespace f4m_1424cbf70

// @f4 0x1424cbfa0
namespace f4m_1424cbfa0 {
struct NullMovementState;

// src: RTTI (slot 9 of NullMovementState's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_1424cbfa0(NullMovementState* object)
{
}
}   // namespace f4m_1424cbfa0

// @f4 0x1424cbfb0
namespace f4m_1424cbfb0 {
class NullMovementState;

bool FUN_1424cbfb0(const NullMovementState*)
{
    return false;
}
}   // namespace f4m_1424cbfb0

// @f4 0x1424cbfc0
namespace f4m_1424cbfc0 {
float FUN_1424cbfc0()
{
    return 0.0f;
}
}   // namespace f4m_1424cbfc0

// @f4 0x1424cbfd0
namespace f4m_1424cbfd0 {
float FUN_1424cbfd0()
{
    return 0.0f;
}
}   // namespace f4m_1424cbfd0

// @f4 0x1424cbfe0
namespace f4m_1424cbfe0 {
// Always returns zero.
float FUN_1424cbfe0()
{
    return 0.0f;
}
}   // namespace f4m_1424cbfe0

// @f4 0x1424cbff0
namespace f4m_1424cbff0 {
float FUN_1424cbff0()
{
    return 0.0f;
}
}   // namespace f4m_1424cbff0
