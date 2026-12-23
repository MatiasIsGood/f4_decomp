// src/f4staging/f4blk_141c30000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141c372d0
namespace f4m_141c372d0 {
// Compares a compressed float B-spline interpolator with another: equal when their base data are equal and both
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

// src: RTTI (NiBSplineFloatInterpolator)
class NiBSplineFloatInterpolator : public NiObject
{
public:
    bool FUN_141c38790(NiObject* object);   // NiBSplineFloatInterpolator::IsEqual, the base class's own
};

// src: RTTI (NiBSplineCompFloatInterpolator); a private stand-in until include/ has the type.
class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator
{
public:
    bool FUN_141c372d0(NiObject* object);

    unsigned char unknown010[0x28];
    float compressionScalars[2];
};

bool NiBSplineCompFloatInterpolator::FUN_141c372d0(NiObject* object)
{
    if (!NiBSplineFloatInterpolator::FUN_141c38790(object))
        return false;
    NiBSplineCompFloatInterpolator* other = static_cast<NiBSplineCompFloatInterpolator*>(object);
    for (uint32_t i = 0; i < 2; ++i)
    {
        if (compressionScalars[i] != other->compressionScalars[i])
            return false;
    }
    return true;
}
}   // namespace f4m_141c372d0

// @f4 0x141c37470
namespace f4m_141c37470 {
struct Spline {
    void FUN_141c359d0(float time,float* output,int dimension,void* data,unsigned int start,float bias,float multiplier);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float lastTime;
    int field14;
    float startTime,endTime;
    Spline* spline;
    void* controlData;
    float cached;
    unsigned int startIndex;
    
    float bias,multiplier;
    bool FUN_141c37470(float time,void* object,float* output);
};
bool Interpolator::FUN_141c37470(float time,void*,float* output)
{
    if(lastTime==time){*output=cached;return true;}
    if(startIndex!=0xffff) {
        spline->FUN_141c359d0((time-startTime)/(endTime-startTime),&cached,1,controlData,startIndex,bias,multiplier);
    }
    *output=cached;
    lastTime=time;
    return true;
}
}   // namespace f4m_141c37470

// @f4 0x141c378a0
namespace f4m_141c378a0 {
// Compares a compressed point B-spline interpolator with another: equal when their base data are equal and both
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

// src: RTTI (NiBSplinePoint3Interpolator)
class NiBSplinePoint3Interpolator : public NiObject
{
public:
    bool FUN_141c38dd0(NiObject* object);   // NiBSplinePoint3Interpolator::IsEqual, the base class's own
};

// src: RTTI (NiBSplineCompPoint3Interpolator); a private stand-in until include/ has the type.
class NiBSplineCompPoint3Interpolator : public NiBSplinePoint3Interpolator
{
public:
    bool FUN_141c378a0(NiObject* object);

    unsigned char unknown010[0x30];
    float compressionScalars[2];
};

bool NiBSplineCompPoint3Interpolator::FUN_141c378a0(NiObject* object)
{
    if (!NiBSplinePoint3Interpolator::FUN_141c38dd0(object))
        return false;
    NiBSplineCompPoint3Interpolator* other = static_cast<NiBSplineCompPoint3Interpolator*>(object);
    for (uint32_t i = 0; i < 2; ++i)
    {
        if (compressionScalars[i] != other->compressionScalars[i])
            return false;
    }
    return true;
}
}   // namespace f4m_141c378a0

// @f4 0x141c37a40
namespace f4m_141c37a40 {
struct Vec3
{
    float x, y, z;
    Vec3()
    {}
    Vec3(float inX, float inY, float inZ) : x(inX), y(inY), z(inZ)
    {}
};
struct SplinePath
{
    void __thiscall FUN_141c359d0(float time, float* output, unsigned int count, void* offset, unsigned int index,
                                 float scale, float bias);
};
struct SplineEvaluationState
{
    unsigned char prefix[0x10];
    float lastTime;
    float reserved;
    float startTime;
    float endTime;
    SplinePath* spline;
    void* componentOffset;
    Vec3 lastValue;
    unsigned int controlPointIndex;
    float scale;
    float bias;

    bool __thiscall FUN_141c37a40(float time, unsigned int unused, Vec3* out);
};
bool SplineEvaluationState::FUN_141c37a40(float time, unsigned int unused, Vec3* out)

{

    if (lastTime == time)

    {

        *out = lastValue;

        return true;

    }

    if (controlPointIndex != 0xffff)

    {

        float samples[4];

        float normalized = (time - startTime) / (endTime - startTime);

        spline->FUN_141c359d0(normalized, samples, 3, componentOffset, controlPointIndex, scale, bias);

        Vec3 updatedValue(samples[0], samples[1], samples[2]);

        lastValue.x=updatedValue.x; lastValue.y=updatedValue.y;lastValue.z=updatedValue.z;

    }

    *out = lastValue;

    lastTime = time;

    return true;

}
}   // namespace f4m_141c37a40

// @f4 0x141c37ef0
namespace f4m_141c37ef0 {
// Compares a compressed transform B-spline interpolator with another: equal when their base data are equal and
// all six compression scalars match.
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

// src: RTTI (NiBSplineTransformInterpolator)
class NiBSplineTransformInterpolator : public NiObject
{
public:
    bool FUN_141c39580(NiObject* object);   // NiBSplineTransformInterpolator::IsEqual, the base class's own
};

// src: RTTI (NiBSplineCompTransformInterpolator); a private stand-in until include/ has the type.
class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator
{
public:
    bool FUN_141c37ef0(NiObject* object);

    unsigned char unknown010[0x50];
    float compressionScalars[6];
};

bool NiBSplineCompTransformInterpolator::FUN_141c37ef0(NiObject* object)
{
    if (!NiBSplineTransformInterpolator::FUN_141c39580(object))
        return false;
    NiBSplineCompTransformInterpolator* other = static_cast<NiBSplineCompTransformInterpolator*>(object);
    for (uint32_t i = 0; i < 6; ++i)
    {
        if (compressionScalars[i] != other->compressionScalars[i])
            return false;
    }
    return true;
}
}   // namespace f4m_141c37ef0
