// src/f4staging/f4blk_1410b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1410b91a0
namespace f4m_1410b91a0 {
// src: PC_PDB_2019 0x1410b91a0
// GetControllingActor (Game/AI/Combat/CombatUtilities.cpp): the mount an actor rides controls it,
// otherwise the actor controls itself.

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class Actor : public TESObjectREFR
{
public:
    bool GetMount(NiPointer<Actor>& arMount) const throw();
};

Actor* GetControllingActor(Actor* apActor)
{
    NiPointer<Actor> spmount;
    return (apActor && apActor->GetMount(spmount)) ? (Actor*)spmount : apActor;
}
}   // namespace f4m_1410b91a0

// @f4 0x1410b9590
namespace f4m_1410b9590 {
uint64_t FUN_1410bc910();

extern float DAT_142c48d68;

float FUN_1410b9590(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = FUN_1410bc910();
    if (!(static_cast<uint8_t>(callResult1) != 0)) {
        const float value2 = *reinterpret_cast<const float*>(arg1);
        const float value3 = *reinterpret_cast<const float*>(arg1 + 0x4);
        const float value4 = *reinterpret_cast<const float*>(arg3 + 0x4);
        const float value5 = *reinterpret_cast<const float*>(arg3);
        return (((value3 - value4) * (value3 - value4)) + ((value2 - value5) * (value2 - value5)));
    }
    const float value2 = DAT_142c48d68;
    return value2;
}
}   // namespace f4m_1410b9590

// @f4 0x1410b9710
namespace f4m_1410b9710 {
extern float DAT_142c4b1f0;
extern unsigned char DAT_145a5cfb4;
extern unsigned char DAT_145a5cfbc;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct AvoidNode {
    float x, y, z, radius;
    unsigned char flags;
};

namespace CombatMathUtilities {
class Sphere {
public:
    float x, y, z, radius;
    Sphere(float px, float py, float pz, float pr) : x(px), y(py), z(pz), radius(pr) {}
};
struct ShapeFlags {
    unsigned short a;
    unsigned char b;
    unsigned char c;
};
struct ShapeSetup {
    ShapeFlags flags;
    float bounds[3];
};
template <class T> class SweptShape {
public:
    unsigned short kind;
    unsigned char flagB;
    unsigned char mode;
    ShapeFlags flags;
    T shape;
    float dirX, dirY, dirZ;
    SweptShape(unsigned char mb, const ShapeFlags& fl, const T& sh, float dx, float dy, float dz)
        : kind(0), flagB(mb), mode(2), flags(fl), shape(sh), dirX(dx), dirY(dy), dirZ(dz) {}
};
template <class T> struct ShapeHolder {
    unsigned id;
    SweptShape<T> shape;
    ShapeHolder(unsigned char mb, const ShapeFlags& fl, const T& sh, float dx, float dy, float dz)
        : shape(mb, fl, sh, dx, dy, dz) {}
};
bool CalculateIntersection(const SweptShape<Sphere>& a, const SweptShape<Sphere>& b, float& t);
} // namespace CombatMathUtilities

using CombatMathUtilities::SweptShape;
using CombatMathUtilities::Sphere;
using CombatMathUtilities::ShapeFlags;
using CombatMathUtilities::ShapeSetup;

// src: PC_PDB_2019 0x1410b9710
struct AvoidLambda {
    const SweptShape<Sphere>* self;
    float* nearest;
    unsigned char* result;
    float* minDist;
    float* mult;

    int FUN_1410b9710(const AvoidNode& arAvoidNode) const;
};

int AvoidLambda::FUN_1410b9710(const AvoidNode& arAvoidNode) const
    {
        float fintersectionMult = DAT_142c4b1f0;
        if (arAvoidNode.flags & 1) {
            ShapeSetup f;
            f.flags.a = 0;
            f.flags.b = DAT_145a5cfb4;
            f.flags.c = 0;
            CombatMathUtilities::ShapeHolder<Sphere> s(DAT_145a5cfbc, f.flags, Sphere(arAvoidNode.x, arAvoidNode.y, arAvoidNode.z, arAvoidNode.radius),
                                 DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
            if (CombatMathUtilities::CalculateIntersection(*self, s.shape, fintersectionMult)) {
                
float cur = *nearest; if (fintersectionMult <= cur) cur = fintersectionMult; *nearest = cur;
                *result = (*minDist >= 0.0f && fintersectionMult * *mult >= *minDist) ? 1 : 0;
            }
        }
        return *result != 0;
    }
}   // namespace f4m_1410b9710

// @f4 0x1410b9880
namespace f4m_1410b9880 {
// A typed value read back by FUN_1410b7a30: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void FUN_1410b7a30(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder_1410b9880
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		FUN_1410b7a30(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float FUN_1410b9880(ValueHolder_1410b9880** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace f4m_1410b9880

// @f4 0x1410b9db0
namespace f4m_1410b9db0 {
// A typed value read back by FUN_1410b7a30: a type word and a float.
union TypedValue
{
	uint64_t m_raw;
	struct
	{
		uint32_t m_type;   // 00
		float m_value;     // 04
	};
};

struct ValueOwner;

void FUN_1410b7a30(ValueOwner* a_owner, void* a_key, TypedValue* a_value, int a_flags);

// What the caller holds: the owner first.
struct ValueHolder_1410b9db0
{
	ValueOwner* m_owner;

	float GetFloat(void* a_key)
	{
		TypedValue value;
		value.m_raw = 0;
		FUN_1410b7a30(m_owner, a_key, &value, 0);
		return value.m_value;
	}
};

// Reads the float named by a_key from the owner the handle points at.
float FUN_1410b9db0(ValueHolder_1410b9db0** a_holder, void* a_key)
{
	return (*a_holder)->GetFloat(a_key);
}
}   // namespace f4m_1410b9db0
