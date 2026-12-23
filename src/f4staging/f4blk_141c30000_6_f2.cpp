// src/f4staging/f4blk_141c30000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c36530
namespace f4m_141c36530 {
// src: modding community (NiColorA)
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (.?AVNiBSplineColorInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiBSplineColorInterpolator {
public:
    virtual ~NiBSplineColorInterpolator();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NiColorA color;          // 30
    uint32_t colorHandle;    // 40
};

bool FUN_141c55b80(NiBSplineColorInterpolator* interpolator, NiBSplineColorInterpolator* other);  // NiBSplineInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, overridden by NiBSplineColorInterpolator) and RTTI. Equal when the
// B-spline base is equal, the constant colour matches and both use the same control-point handle.
bool IsEqual(NiBSplineColorInterpolator* interpolator, NiBSplineColorInterpolator* other)
{
    if (!FUN_141c55b80(interpolator, other)) {
        return false;
    }
    if (interpolator->color.r != other->color.r || interpolator->color.g != other->color.g ||
        interpolator->color.b != other->color.b || interpolator->color.a != other->color.a) {
        return false;
    }
    if (other->colorHandle != interpolator->colorHandle) {
        return false;
    }
    return true;
}
}   // namespace f4m_141c36530

// @f4 0x141c36710
namespace f4m_141c36710 {
struct Color {float r,g,b,a;};
struct Spline {
    void FUN_141c357c0(float time,Color* output,int dimension,void* data,unsigned int start);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float lastTime;
    int field14;
    float startTime,endTime;
    Spline* spline;
    void* controlData;
    Color cached;
    unsigned int startIndex;
    
    
    bool FUN_141c36710(float time,void* object,Color* output);
};
bool Interpolator::FUN_141c36710(float time,void*,Color* output)
{
    if(lastTime==time){*output=cached;return true;}
    if(startIndex!=0xffff) {
        Color values;
        Color sampled;
        spline->FUN_141c357c0((time-startTime)/(endTime-startTime),&values,4,controlData,startIndex);
        sampled.r=values.r;
        sampled.g=values.g;
        sampled.b=values.b;
        sampled.a=values.a;
        cached=sampled;
    }
    *output=cached;
    lastTime=time;
    return true;
}
}   // namespace f4m_141c36710

// @f4 0x141c36cb0
namespace f4m_141c36cb0 {
// Compares a compressed color B-spline interpolator with another: equal when their base data are equal and both
// compression scalars match.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// src: RTTI (NiBSplineColorInterpolator)
class NiBSplineColorInterpolator : public NiObject
{
public:
    bool FUN_141c36530(NiObject* object);   // NiBSplineColorInterpolator::IsEqual, the base class's own
};

// src: RTTI (NiBSplineCompColorInterpolator); a private stand-in until include/ has the type.
class NiBSplineCompColorInterpolator : public NiBSplineColorInterpolator
{
public:
    bool FUN_141c36cb0(NiObject* object);

    unsigned char unknown010[0x38];
    float compressionScalars[2];
};

bool NiBSplineCompColorInterpolator::FUN_141c36cb0(NiObject* object)
{
    if (!NiBSplineColorInterpolator::FUN_141c36530(object))
        return false;
    NiBSplineCompColorInterpolator* other = static_cast<NiBSplineCompColorInterpolator*>(object);
    for (uint32_t i = 0; i < 2; ++i)
    {
        if (compressionScalars[i] != other->compressionScalars[i])
            return false;
    }
    return true;
}
}   // namespace f4m_141c36cb0

// @f4 0x141c36e50
namespace f4m_141c36e50 {
struct Color {float r,g,b,a;};
struct Spline {
    void FUN_141c359d0(float time,Color* output,int dimension,void* data,unsigned int start,float bias,float multiplier);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float lastTime;
    int field14;
    float startTime,endTime;
    Spline* spline;
    void* controlData;
    Color cached;
    unsigned int startIndex;
    int field44;
    float bias,multiplier;
    bool FUN_141c36e50(float time,void* object,Color* output);
};
bool Interpolator::FUN_141c36e50(float time,void*,Color* output)
{
    if(lastTime==time){*output=cached;return true;}
    if(startIndex!=0xffff) {
        Color values;
        Color sampled;
        spline->FUN_141c359d0((time-startTime)/(endTime-startTime),&values,4,controlData,startIndex,bias,multiplier);
        sampled.r=values.r;
        sampled.g=values.g;
        sampled.b=values.b;
        sampled.a=values.a;
        cached=sampled;
    }
    *output=cached;
    lastTime=time;
    return true;
}
}   // namespace f4m_141c36e50
